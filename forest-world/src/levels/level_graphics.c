#include "forest_world.h"
#include "tiger_gfx.h"

/* Level and presentation graphics. Source tiles are temporary prototype art;
   these arrays will be replaced by indexed PNG resources via SGDK ResComp. */

/* 16x16 beetle: clear silhouette, visible head, shell, antennae and legs.
   Four 8x8 tiles in row-major order; palette 1. */
static const u32 forestEnemyTiles[4 * 8] = {
    /* upper-left */
    0x00000000,0x00002000,0x00023000,0x00234400,
    0x02344440,0x23444440,0x23444440,0x02333300,
    /* upper-right */
    0x00000000,0x00000200,0x00002300,0x00023440,
    0x00234444,0x02344444,0x02344444,0x00233330,
    /* lower-left */
    0x02000020,0x02000020,0x00200020,0x00020020,
    0x00022000,0x00200000,0x02000000,0x00000000,
    /* lower-right */
    0x02000020,0x02000020,0x02000020,0x02000200,
    0x00022000,0x00000200,0x00000020,0x00000000
};

/* Each 8x8 pattern is hand-authored 4bpp pixel art. */
static const u32 worldTiles[T_COUNT][8] = {
 {0x11111111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111},
 {0x00000000,0x00111000,0x01122110,0x11222211,0x12222221,0x01111110,0x00000000,0x00000000},
 {0x00222200,0x02233220,0x22333322,0x23322332,0x22222222,0x22332222,0x23333222,0x22222222},
 {0x44444444,0x44454444,0x44554444,0x44444444,0x54444444,0x44455444,0x44454444,0x44444444},
 {0x33333333,0x23232323,0x33323333,0x33333333,0x32333323,0x33333333,0x33323333,0x33333333},
 {0x55555555,0x55545555,0x55555555,0x54555555,0x55555555,0x55555545,0x55555555,0x55555555},
 {0x66000066,0x66000066,0x66666666,0x66000066,0x66000066,0x66666666,0x66000066,0x66000066},
 {0x000DD000,0x00DDDDD0,0x0DD0DD00,0x0DDDDDD0,0x00DDDD00,0x000DD000,0x00D00D00,0x00000000},
 {0x000AA000,0x00AAAA00,0x0AAAAAA0,0x0AAAAAA0,0x0AAAAAA0,0x00AAAA00,0x000AA000,0x00000000},
 {0x0000A000,0x000A0000,0x00A00000,0x0A000000,0x00000000,0x00000000,0x00000000,0x00000000},
 {0xBBBBBBBB,0xBCCCCCCB,0xBCBBBBBC,0xBCBBBBBC,0xBCCCCCCB,0xBBBBBBBB,0xBBBBBBBB,0xBBBBBBBB},
 {0x00001000,0x00111100,0x00010000,0x00001000,0x00111100,0x00001000,0x00000000,0x00000000},
 {0x11111111,0x11111111,0x11121111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111},
 {0x22222222,0x22332222,0x23333222,0x33322332,0x22333322,0x22233222,0x23333322,0x22222222},
 {0x44444444,0x55444444,0x44444444,0x44454444,0x44444444,0x44444455,0x44444444,0x45444444},
 {0x33333333,0x33323333,0x23333332,0x33333333,0x33323333,0x33333333,0x32333323,0x33333333},
 {0x55555555,0x55555555,0x55545555,0x55555555,0x55555555,0x55555545,0x55555555,0x55545555}
};

static void setPalette(void)
{
    PAL_setColor(1, RGB24_TO_VDPCOLOR(0x70C8F8));
    PAL_setColor(2, RGB24_TO_VDPCOLOR(0x168840));
    PAL_setColor(3, RGB24_TO_VDPCOLOR(0x38B858));
    PAL_setColor(4, RGB24_TO_VDPCOLOR(0x986038));
    PAL_setColor(5, RGB24_TO_VDPCOLOR(0x684028));
    PAL_setColor(6, RGB24_TO_VDPCOLOR(0xF87820));
    PAL_setColor(7, RGB24_TO_VDPCOLOR(0x202028));
    PAL_setColor(8, RGB24_TO_VDPCOLOR(0xF8E8D0));
    PAL_setColor(9, RGB24_TO_VDPCOLOR(0xD84030));
    PAL_setColor(10, RGB24_TO_VDPCOLOR(0xF8D830));
    PAL_setColor(11, RGB24_TO_VDPCOLOR(0x405878));
    PAL_setColor(12, RGB24_TO_VDPCOLOR(0x60D8F0));
    PAL_setColor(13, RGB24_TO_VDPCOLOR(0xA8E858));
    PAL_setColor(14, RGB24_TO_VDPCOLOR(0xD8D0B8));
    PAL_setColor(15, RGB24_TO_VDPCOLOR(0xC84038));

    /* Beetle palette: dark shell, lime highlights, amber eyes. */
    PAL_setColor(16, RGB24_TO_VDPCOLOR(0x080C18));
    PAL_setColor(17, RGB24_TO_VDPCOLOR(0x284828));
    PAL_setColor(18, RGB24_TO_VDPCOLOR(0x58A838));
    PAL_setColor(19, RGB24_TO_VDPCOLOR(0xB8E858));
    PAL_setColor(20, RGB24_TO_VDPCOLOR(0xF8D830));
    PAL_setColor(21, RGB24_TO_VDPCOLOR(0xF8F0D8));
    PAL_setColor(22, RGB24_TO_VDPCOLOR(0xA84828));
}

void initGraphics(void)
{
    u16 i;
    setPalette();
    for (i = 0; i < T_COUNT; i++) VDP_loadTileData(worldTiles[i], GFX_BASE + i, 1, DMA);
    VDP_loadTileData(forestTigerAnimTiles, TIGER_GFX_BASE, TIGER_FRAME_COUNT * 16, DMA);
    VDP_loadTileData(forestEnemyTiles, ENEMY_GFX_BASE, 4, DMA);
}

static void tileAt(u16 x, u16 y, u16 tile)
{
    if (x < SCREEN_COLS && y < SCREEN_ROWS)
        VDP_setTileMapXY(BG_A, TILE_ATTR_FULL(PAL0, TRUE, FALSE, FALSE, GFX_BASE + tile), x, y);
}

static void drawPlatform(s16 row)
{
    u16 x;
    for (x = 0; x < SCREEN_COLS; x++)
    {
        tileAt(x, row, (x & 1) ? T_GRASS : T_GRASS_ALT);
        tileAt(x, row + 1, (x & 1) ? T_SOIL : T_SOIL_ALT);
    }
}

void drawWorld(void)
{
    u16 x, y;

    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);

    /* Bright sky, layered canopy and distant trunks. */
    for (y = 0; y < SCREEN_ROWS; y++)
        for (x = 0; x < SCREEN_COLS; x++) tileAt(x, y, T_SKY);

    for (x = 0; x < SCREEN_COLS; x++)
    {
        if ((x % 9) < 7) { tileAt(x, 3, (x & 1) ? T_LEAF : T_LEAF_SHADE); tileAt(x, 4, T_LEAF); }
        if ((x % 13) == 3) tileAt(x, 1, T_CLOUD);
        if ((x % 11) == 5)
            for (y = 5; y < FLOOR_2 - 1; y++) tileAt(x, y, ((y + x) & 1) ? T_TRUNK : T_TRUNK_SHADE);
    }

    /* Three chunky walkable decks with soil undersides. */
    drawPlatform(FLOOR_2);
    drawPlatform(FLOOR_1);
    drawPlatform(FLOOR_0);

    /* Ladders are continuous between adjacent decks. */
    for (y = FLOOR_2 + 2; y < FLOOR_1; y++) tileAt(20, y, T_LADDER);
    for (y = FLOOR_1 + 2; y < FLOOR_0; y++)
    {
        tileAt(8, y, T_LADDER);
        tileAt(32, y, T_LADDER);
    }
    for (y = FLOOR_2 + 2; y < FLOOR_1; y++) tileAt(32, y, T_LADDER);

    /* HUD strip: solid dark backing and readable score/lives. */
    for (x = 0; x < SCREEN_COLS; x++) tileAt(x, 0, T_STONE);
    VDP_drawText("FOREST WORLD", 1, 0);
    VDP_drawText("SCORE", 24, 0);
    VDP_drawText("LIVES", 1, 1);
    VDP_drawText("MOVE  CLIMB  A:KICK", 18, 1);

    /* Small environmental details and animated-object stand-ins. */
    tileAt(5, FLOOR_2 - 1, T_STONE);
    tileAt(34, FLOOR_1 - 1, T_ORB);
    tileAt(35, FLOOR_1 - 1, T_GLOW);

}

