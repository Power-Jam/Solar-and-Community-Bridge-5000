#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>

#include <atomic>

#include "board_config.h"
#include "rfid.h"

namespace
{
    constexpr uint8_t RFID_RST_PIN = 0xFF;
    // A tag that doesn't answer this many polls in a row has been lifted; reading a tag misses now and then.
    constexpr uint8_t MissesToLift = 3;

    MFRC522 rfid1(RFID1_GPIO_SS, RFID_RST_PIN);
    MFRC522 rfid2(RFID2_GPIO_SS, RFID_RST_PIN);
    MFRC522 rfid3(RFID3_GPIO_SS, RFID_RST_PIN);

    struct Reader
    {
        MFRC522 &device;
        const char *name;
        std::atomic<RfidPiece> piece;  // written by rfid_poll() (loop task), read by the LVGL task
        uint8_t misses;
    };

    Reader readers[] = {
        {rfid1, "Reader 1", {RfidPiece::None}, 0},
        {rfid2, "Reader 2", {RfidPiece::None}, 0},
        {rfid3, "Reader 3", {RfidPiece::None}, 0},
    };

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
        MFRC522 &device = reader.device;
        if (tag_answers(device))
        {
            char uid[2 * sizeof(device.uid.uidByte) + 1] = "";
            for (byte i = 0; i < device.uid.size; ++i)
            {
                snprintf(uid + 2 * i, 3, "%02X", device.uid.uidByte[i]);
            }
            device.PICC_HaltA();
            device.PCD_StopCrypto1();
            reader.misses = 0;

            const KnownTag *tag = find_tag(uid);
            const RfidPiece piece = tag ? tag->piece : RfidPiece::Unknown;
            if (reader.piece.exchange(piece) != piece)
            {
                Serial.printf("[RFID] %s: %s placed (UID %s)\n", reader.name, tag ? tag->name : "Unknown tag", uid);
            }
            return;
        }
        if (reader.misses < MissesToLift && ++reader.misses == MissesToLift)
        {
            if (reader.piece.exchange(RfidPiece::None) != RfidPiece::None)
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
        reader.device.PCD_Init();
        Serial.printf("[RFID] %s version:\n", reader.name);
        reader.device.PCD_DumpVersionToSerial();
    }
    Serial.println("[RFID] RFID readers ready; scan a card or tag");
}

void rfid_poll()
{
    for (Reader &reader : readers)
    {
        scan_reader(reader);
    }
}

RfidPiece rfid_piece_on(uint8_t reader)
{
    if (reader < 1 || reader > sizeof(readers) / sizeof(readers[0]))
    {
        return RfidPiece::None;
    }
    return readers[reader - 1].piece.load();
}
