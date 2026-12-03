#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>

#include "board_config.h"
#include "rfid.h"

namespace
{
    constexpr uint8_t RFID_RST_PIN = 0xFF;

    MFRC522 rfid1(RFID1_GPIO_SS, RFID_RST_PIN);
    MFRC522 rfid2(RFID2_GPIO_SS, RFID_RST_PIN);
    MFRC522 rfid3(RFID3_GPIO_SS, RFID_RST_PIN);

    struct KnownTag
    {
        const char *uid;
        const char *name;
    };

    // The tags on the game pieces, by UID (as printed on the serial monitor).
    const KnownTag known_tags[] = {
        {"7AAF1F3E", "Solar panel"},
        {"62DF203E", "Light bulb"},
        {"6BC7223E", "Sun"},
        {"636D213E", "Battery"},
        {"C41C213E", "House"},
    };

    const char *tag_name(const char *uid)
    {
        for (const auto &tag : known_tags)
        {
            if (strcmp(tag.uid, uid) == 0)
            {
                return tag.name;
            }
        }
        return "Unknown tag";
    }

    void scan_reader(MFRC522 &reader, const char *name)
    {
        if (reader.PICC_IsNewCardPresent() && reader.PICC_ReadCardSerial())
        {
            char uid[2 * sizeof(reader.uid.uidByte) + 1] = "";
            for (byte i = 0; i < reader.uid.size; ++i)
            {
                snprintf(uid + 2 * i, 3, "%02X", reader.uid.uidByte[i]);
            }
            Serial.printf("[RFID] %s: %s (UID %s)\n", name, tag_name(uid), uid);

            reader.PICC_HaltA();
            reader.PCD_StopCrypto1();
        }
    }
}

void rfid_init()
{
    SPI.begin(RFID_GPIO_SCK, RFID_GPIO_MISO, RFID_GPIO_MOSI, RFID1_GPIO_SS);
    rfid1.PCD_Init();
    rfid2.PCD_Init();
    rfid3.PCD_Init();

    Serial.println("[RFID] Reader 1 version:");
    rfid1.PCD_DumpVersionToSerial();
    Serial.println("[RFID] Reader 2 version:");
    rfid2.PCD_DumpVersionToSerial();
    Serial.println("[RFID] Reader 3 version:");
    rfid3.PCD_DumpVersionToSerial();
    Serial.println("[RFID] RFID readers ready; scan a card or tag");
}

void rfid_poll()
{
    scan_reader(rfid1, "Reader 1");
    scan_reader(rfid2, "Reader 2");
    scan_reader(rfid3, "Reader 3");
}
