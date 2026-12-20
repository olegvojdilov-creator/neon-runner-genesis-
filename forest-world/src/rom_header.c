#include <genesis.h>

/* FOREST WORLD — explicit Mega Drive cartridge header.
   This overrides SGDK's fallback SAMPLE PROGRAM header. */
__attribute__((externally_visible))
const ROMHeader rom_header = {
    "SEGA MEGA DRIVE ",
    "(C)2026 FOREST   ",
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
    "FOREST WORLD - FOREST TIGER ARCADE GAME         ",
    "JUE             "
};
