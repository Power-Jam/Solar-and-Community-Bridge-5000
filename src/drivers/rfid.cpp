#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>

#include "board_config.h"
#include "rfid.h"

namespace
{
    constexpr uint8_t RFID_RST_PIN = 0xFF;
    // A tag that doesn't answer this many polls in a row has been lifted; reading a tag misses now and then.
    constexpr uint8_t MissesToLift = 3;
    // How often each reader is asked whether it is still there.
    constexpr uint32_t ConnectionCheckMs = 1000;

    MFRC522 rfid1(RFID1_GPIO_SS, RFID_RST_PIN);
    MFRC522 rfid2(RFID2_GPIO_SS, RFID_RST_PIN);
    MFRC522 rfid3(RFID3_GPIO_SS, RFID_RST_PIN);

    struct Reader
    {
        MFRC522 &device;
        const char *name;
        RfidReaderStatus status;  // written by rfid_poll() (loop task), read by the LVGL task: under `lock`
        uint8_t misses;
        uint32_t last_check_ms;
    };

    Reader readers[RFID_READER_COUNT] = {
        {rfid1, "Reader 1", {false, 0, RFID1_GPIO_SS, RfidPiece::None, ""}, 0, 0},
        {rfid2, "Reader 2", {false, 0, RFID2_GPIO_SS, RfidPiece::None, ""}, 0, 0},
        {rfid3, "Reader 3", {false, 0, RFID3_GPIO_SS, RfidPiece::None, ""}, 0, 0},
    };

    portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;

    struct KnownTag
    {
        const char *uid;
        RfidPiece piece;
        const char *name;
    };

    // The tags on the game pieces, by UID (as printed on the serial monitor).
    const KnownTag known_tags[] = {
        {"7AAF1F3E", RfidPiece::SolarPanel, "Solar panel"},
        {"62DF203E", RfidPiece::LightBulb, "Light bulb"},
        {"6BC7223E", RfidPiece::Sun, "Sun"},
        {"636D213E", RfidPiece::Battery, "Battery"},
        {"C41C213E", RfidPiece::House, "House"},
    };

    const KnownTag *find_tag(const char *uid)
    {
        for (const auto &tag : known_tags)
        {
            if (strcmp(tag.uid, uid) == 0)
            {
                return &tag;
            }
        }
        return nullptr;
    }

    /** Sets what lies on the reader; true when that changed. */
    bool set_piece(Reader &reader, RfidPiece piece, const char *uid)
    {
        taskENTER_CRITICAL(&lock);
        const bool changed = reader.status.piece != piece || strcmp(reader.status.uid, uid) != 0;
        reader.status.piece = piece;
        strlcpy(reader.status.uid, uid, sizeof(reader.status.uid));
        taskEXIT_CRITICAL(&lock);
        return changed;
    }

    void set_connection(Reader &reader, bool connected, uint8_t version)
    {
        taskENTER_CRITICAL(&lock);
        reader.status.connected = connected;
        reader.status.version = connected ? version : 0;
        taskEXIT_CRITICAL(&lock);
    }

    // A missing reader leaves MISO floating or pulled: it reads as all zeros or all ones.
    bool chip_answers(uint8_t version)
    {
        return version != 0x00 && version != 0xFF;
    }

    // Asks the chip for its version. A reader that comes back (plugged in again, or reset by a
    // power dip and so with its antenna off) is set up again.
    void check_connection(Reader &reader, bool force)
    {
        const uint32_t now = millis();
        if (!force && now - reader.last_check_ms < ConnectionCheckMs)
        {
            return;
        }
        reader.last_check_ms = now;

        MFRC522 &device = reader.device;
        uint8_t version = device.PCD_ReadRegister(MFRC522::VersionReg);
        const bool was_connected = reader.status.connected;
        if (!chip_answers(version))
        {
            if (was_connected || force)
            {
                Serial.printf("[RFID] %s: not found (SS GPIO%u, version 0x%02X)\n", reader.name,
                              reader.status.ss_gpio, version);
            }
            set_connection(reader, false, 0);
            reader.misses = MissesToLift;
            set_piece(reader, RfidPiece::None, "");
            return;
        }

        const bool antenna_on = (device.PCD_ReadRegister(MFRC522::TxControlReg) & 0x03) == 0x03;
        if (!was_connected || !antenna_on)
        {
            device.PCD_Init();
            version = device.PCD_ReadRegister(MFRC522::VersionReg);
            Serial.printf("[RFID] %s: %s on SS GPIO%u (version 0x%02X, %s)\n", reader.name,
                          was_connected ? "set up again" : "connected", reader.status.ss_gpio, version,
                          rfid_chip_name(version));
        }
        set_connection(reader, chip_answers(version), version);
    }

    // Wakes every tag in the field (WUPA, unlike REQA, also wakes a halted one), so a tag that
    // stays on the reader is seen on every poll and a lifted one stops answering.
    bool tag_answers(MFRC522 &device)
    {
        device.PCD_WriteRegister(MFRC522::TxModeReg, 0x00);
        device.PCD_WriteRegister(MFRC522::RxModeReg, 0x00);
        device.PCD_WriteRegister(MFRC522::ModWidthReg, 0x26);
        byte atqa[2];
        byte size = sizeof(atqa);
        const MFRC522::StatusCode status = device.PICC_WakeupA(atqa, &size);
        return (status == MFRC522::STATUS_OK || status == MFRC522::STATUS_COLLISION) && device.PICC_ReadCardSerial();
    }

    void scan_reader(Reader &reader)
    {
        if (!reader.status.connected)
        {
            return;
        }
        MFRC522 &device = reader.device;
        if (tag_answers(device))
        {
            char uid[sizeof(reader.status.uid)] = "";
            for (byte i = 0; i < device.uid.size && 2 * i + 2 < sizeof(uid); ++i)
            {
                snprintf(uid + 2 * i, 3, "%02X", device.uid.uidByte[i]);
            }
            device.PICC_HaltA();
            device.PCD_StopCrypto1();
            reader.misses = 0;

            const KnownTag *tag = find_tag(uid);
            const RfidPiece piece = tag ? tag->piece : RfidPiece::Unknown;
            if (set_piece(reader, piece, uid))
            {
                Serial.printf("[RFID] %s: %s placed (UID %s)\n", reader.name, tag ? tag->name : "Unknown tag", uid);
            }
            return;
        }
        if (reader.misses < MissesToLift && ++reader.misses == MissesToLift)
        {
            if (set_piece(reader, RfidPiece::None, ""))
            {
                Serial.printf("[RFID] %s: lifted\n", reader.name);
            }
        }
    }
}

void rfid_init()
{
    SPI.begin(RFID_GPIO_SCK, RFID_GPIO_MISO, RFID_GPIO_MOSI, RFID1_GPIO_SS);
    for (Reader &reader : readers)
    {
        check_connection(reader, true);
    }
    Serial.println("[RFID] RFID readers ready; scan a card or tag");
}

void rfid_poll()
{
    for (Reader &reader : readers)
    {
        check_connection(reader, false);
        scan_reader(reader);
    }
}

RfidPiece rfid_piece_on(uint8_t reader)
{
    RfidReaderStatus status;
    return rfid_reader_status(reader, &status) ? status.piece : RfidPiece::None;
}

bool rfid_reader_status(uint8_t reader, RfidReaderStatus *status)
{
    if (reader < 1 || reader > RFID_READER_COUNT || !status)
    {
        return false;
    }
    taskENTER_CRITICAL(&lock);
    *status = readers[reader - 1].status;
    taskEXIT_CRITICAL(&lock);
    return true;
}

const char *rfid_piece_name(RfidPiece piece)
{
    if (piece == RfidPiece::None)
    {
        return "No tag";
    }
    for (const auto &tag : known_tags)
    {
        if (tag.piece == piece)
        {
            return tag.name;
        }
    }
    return "Unknown tag";
}

const char *rfid_chip_name(uint8_t version)
{
    switch (version)
    {
    case 0x91:
        return "MFRC522 v1";
    case 0x92:
        return "MFRC522 v2";
    case 0x88:
    case 0x89:
    case 0xB2:
        return "FM17522";
    case 0x12:
        return "RC522 clone";
    default:
        return "unknown chip";
    }
}
