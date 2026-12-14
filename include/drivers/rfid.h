#pragma once

#include <stdint.h>

/** The game pieces, by the tag inside them. */
enum class RfidPiece : uint8_t {
    None,     // nothing on the reader
    Unknown,  // a tag that isn't one of the pieces
    SolarPanel,
    LightBulb,
    Sun,
    Battery,
    House,
};

constexpr uint8_t RFID_READER_COUNT = 3;

/** What one reader looks like now, for the dashboard. */
struct RfidReaderStatus {
    bool connected;   // the chip answers on the SPI bus
    uint8_t version;  // its VersionReg (0x92 = MFRC522 v2); 0 when it doesn't answer
    uint8_t ss_gpio;  // its chip-select pin; SCK, MOSI and MISO are shared
    RfidPiece piece;  // what lies on it
    char uid[21];     // the UID of that tag in hex, "" when there is none
};

void rfid_init();
void rfid_poll();
/** The piece lying on reader 1, 2 or 3 now. Safe to call from another task than rfid_poll(). */
RfidPiece rfid_piece_on(uint8_t reader);
/** Reader 1, 2 or 3 now; false for another number. Safe to call from another task than rfid_poll(). */
bool rfid_reader_status(uint8_t reader, RfidReaderStatus *status);
/** "Solar panel", "Unknown tag", "No tag", ... */
const char *rfid_piece_name(RfidPiece piece);
/** "MFRC522 v2", "FM17522", ... for a VersionReg value. */
const char *rfid_chip_name(uint8_t version);
