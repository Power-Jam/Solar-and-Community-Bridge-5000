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

void rfid_init();
void rfid_poll();
/** The piece lying on reader 1, 2 or 3 now. Safe to call from another task than rfid_poll(). */
RfidPiece rfid_piece_on(uint8_t reader);
