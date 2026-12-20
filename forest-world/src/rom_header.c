#include <genesis.h>

/* Explicit cartridge header for FOREST WORLD.
   This file intentionally overrides SGDK's fallback sample header. */
__attribute__((externally_visible))
const ROMHeader rom_header = {
    "SEGA MEGA DRIVE ",
    "(C)2026 FOREST  ",
    "FOREST WORLD                                    ",
    "FOREST WORLD                                    ",
    "GM 00000000-00",
    0x000,
    "JD              ",
    0x00000000,
    0x000FFFFF,
    0xE0FF0000,
    0xE0FFFFFF,
    "RA",
    0xF820,
    0x00200000,
    0x0020FFFF,
    "            ",
    "FOREST WORLD GAME                         ",
    "JUE             "
};
