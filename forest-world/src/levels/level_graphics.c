#include "forest_world.h"
#include "tiger_gfx.h"

/* Level and presentation graphics. Source tiles are temporary prototype art;
   these arrays will be replaced by indexed PNG resources via SGDK ResComp. */

/* 16x16 beetle, hand-pixeled as four 8x8 tiles in row-major order.
   Palette 1: index 0 stays transparent; 1=outline, 2=shadow,
   3=green shell, 4=leaf highlight, 5=amber eyes, 6=face, 7=legs. */
static const u32 forestEnemyTiles[9 * 8] = {
        0x00000000,
        0x00000000,
        0x00000000,
        0x00000000,
        0x00000000,
        0x00000000,
        0x00000003,
        0x00000133,
        0x01110000,
        0x01710000,
        0x01711000,
        0x01171000,
        0x00173101,
        0x33332333,
        0x34442444,
        0x44442444,
        0x00111000,
        0x01171000,
        0x01711000,
        0x11710000,
        0x17110000,
        0x31100000,
        0x33000000,
        0x43310000,
        0x00000334,
        0x00001334,
        0x00001344,
        0x00003334,
        0x00011334,
        0x00001333,
        0x00011333,
        0x00111133,
        0x44442444,
        0x44442444,
        0x44442444,
        0x44442444,
        0x44442444,
        0x44442444,
        0x34441444,
        0x31116111,
        0x44330000,
        0x44331000,
        0x44431000,
        0x44333000,
        0x44331100,
        0x43331000,
        0x33331100,
        0x33311110,
        0x01171113,
        0x01711111,
        0x01111171,
        0x00011711,
        0x00117110,
        0x00171100,
        0x00111000,
        0x00000000,
        0x55566655,
        0x51566651,
        0x55566655,
        0x16666666,
        0x11666661,
        0x01716171,
        0x07711007,
        0x71110000,
        0x53111711,
        0x51111171,
        0x51711111,
        0x11171000,
        0x10171100,
        0x00117100,
        0x00011100,
        0x70000000,
};

/* Hand-authored 4bpp forest tiles. Each row is eight palette indices,
   packed left-to-right; the patterns are designed for Genesis tile hardware. */
static const u32 worldTiles[T_COUNT][8] = {
 /* sky: soft blue with a high-altitude light band */
 {0x11111111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111},
 /* cloud: pale cream core with broken edges */
 {0x00000000,0x00011000,0x001EE110,0x01EEEEE1,0x1EEEEEEE,0x01EEEEE1,0x00111110,0x00000000},
 /* canopy: layered sunlit leaves */
 {0x00222200,0x02233220,0x22333322,0x23332332,0x33333333,0x23333232,0x23333332,0x02222220},
 /* trunk: bark grain and warm highlights */
 {0x44444444,0x44454444,0x44554444,0x44444444,0x54444444,0x44455444,0x44454444,0x54444444},
 /* grass top: uneven leaf edge */
 {0x33333333,0x23232323,0x33323333,0x33333333,0x32333323,0x33333333,0x33323333,0x33333333},
 /* rich soil */
 {0x55555555,0x55545555,0x55555555,0x54555555,0x55555555,0x55555545,0x55555555,0x55545555},
 /* ladder */
 {0x66000066,0x66000066,0x66666666,0x66000066,0x66000066,0x66666666,0x66000066,0x66000066},
 /* unused enemy marker */
 {0x000DD000,0x00DDDDD0,0x0DD0DD00,0x0DDDDDD0,0x00DDDD00,0x000DD000,0x00D00D00,0x00000000},
 /* orb */
 {0x000AA000,0x00AAAA00,0x0AAAAAA0,0x0AAAAAA0,0x0AAAAAA0,0x00AAAA00,0x000AA000,0x00000000},
 /* glow */
 {0x0000A000,0x000A0000,0x00A00000,0x0A000000,0x00000000,0x00000000,0x00000000,0x00000000},
 /* stone */
 {0xBBBBBBBB,0xBCCCCCCB,0xBCBBBBBC,0xBCBBBBBC,0xBCCCCCCB,0xBBBBBBBB,0xBBBBBBBB,0xBBBBBBBB},
 /* star / flower */
 {0x0000A000,0x000AAA00,0x0000A000,0x000A0000,0x000AAA00,0x0000A000,0x00000000,0x00000000},
 /* sky haze: pale cyan streaks */
 {0x11111111,0x111C1111,0x11C11111,0x111111C1,0x11111111,0x1C111111,0x11111111,0x111C1111},
 /* shaded canopy */
 {0x22222222,0x22332222,0x23333222,0x33322332,0x22333322,0x22233222,0x23333322,0x22222222},
 /* shaded trunk */
 {0x44444444,0x55444444,0x44444444,0x44454444,0x44444444,0x44444455,0x44444444,0x45444444},
 /* alternate grass */
 {0x33333333,0x33323333,0x23333332,0x33333333,0x33323333,0x33333333,0x32333323,0x33333333},
 /* alternate soil */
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
    PAL_setColor(11, RGB24_TO_VDPCOLOR(0xFFB050)); /* tiger coat highlight */
    PAL_setColor(12, RGB24_TO_VDPCOLOR(0x60D8F0));
    PAL_setColor(13, RGB24_TO_VDPCOLOR(0xA8E858));
    PAL_setColor(14, RGB24_TO_VDPCOLOR(0xD8D0B8));
    PAL_setColor(15, RGB24_TO_VDPCOLOR(0xC84038));

    /* Beetle palette 1. Index 0 is hardware transparency and is never painted. */
    PAL_setColor(17, RGB24_TO_VDPCOLOR(0x101820)); /* outline */
    PAL_setColor(18, RGB24_TO_VDPCOLOR(0x284828)); /* shell shadow */
    PAL_setColor(19, RGB24_TO_VDPCOLOR(0x58A838)); /* shell green */
    PAL_setColor(20, RGB24_TO_VDPCOLOR(0xB8E858)); /* leaf highlight */
    PAL_setColor(21, RGB24_TO_VDPCOLOR(0xF8D830)); /* amber eyes */
    PAL_setColor(22, RGB24_TO_VDPCOLOR(0xF8F0D8)); /* face */
    PAL_setColor(23, RGB24_TO_VDPCOLOR(0xA84828)); /* legs */
}

void initGraphics(void)
{
    u16 i;
    setPalette();
    buildForestTigerFrames();
    for (i = 0; i < T_COUNT; i++) VDP_loadTileData(worldTiles[i], GFX_BASE + i, 1, DMA);
    VDP_loadTileData(forestTigerAnimTiles, TIGER_GFX_BASE, TIGER_FRAME_COUNT * 16, DMA);
    VDP_loadTileData(forestEnemyTiles, ENEMY_GFX_BASE, 9, DMA);
}

static void tileAtPlane(u16 plane, u16 x, u16 y, u16 tile, u8 priority)
{
    if (x < SCREEN_COLS && y < SCREEN_ROWS)
        VDP_setTileMapXY(plane, TILE_ATTR_FULL(PAL0, priority, FALSE, FALSE, GFX_BASE + tile), x, y);
}

static void tileAt(u16 x, u16 y, u16 tile)
{
    tileAtPlane(BG_A, x, y, tile, TRUE);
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

    /* Deep background: a clean sky gradient and a distant canopy on BG_B.
       BG_A stays transparent above the platforms so the parallax layer shows. */
    for (y = 0; y < SCREEN_ROWS; y++)
        for (x = 0; x < SCREEN_COLS; x++)
            tileAtPlane(BG_B, x, y, (y < 3 || ((x + y) % 13 == 0)) ? T_SKY_SHADE : T_SKY, FALSE);

    /* Distant tree line: smaller, darker shapes behind the playable forest. */
    for (x = 0; x < SCREEN_COLS; x++)
    {
        u16 canopy = (x * 7) % 13;
        if (canopy < 9)
        {
            tileAtPlane(BG_B, x, 5, T_LEAF_SHADE, FALSE);
            if (canopy > 1 && canopy < 7)
                tileAtPlane(BG_B, x, 6, T_LEAF_SHADE, FALSE);
        }
        if ((x % 17) == 3 || (x % 17) == 4)
            tileAtPlane(BG_B, x, 2, T_CLOUD, FALSE);
    }

    /* Foreground forest: overlapping crowns with uneven edges and gaps.
       The irregular spacing avoids the old evenly repeated green-block band. */
    for (x = 0; x < SCREEN_COLS; x++)
    {
        u16 canopy = (x * 11 + (x / 4) * 7) % 19;
        if (canopy < 15)
        {
            tileAt(x, 3, (canopy < 3 || canopy > 12) ? T_LEAF_SHADE : T_LEAF);
            if (canopy > 1 && canopy < 14)
                tileAt(x, 4, ((x + canopy) % 4 == 0) ? T_LEAF : T_LEAF_SHADE);
            if (canopy > 4 && canopy < 11 && ((x * 5 + canopy) % 7 < 3))
                tileAt(x, 5, T_LEAF_SHADE);
        }

        /* Trunks are thinner, farther apart and have staggered starts. */
        if ((x % 13) == 3 || (x % 13) == 4)
        {
            u16 startRow = 5 + ((x * 3) % 3);
            for (y = startRow; y < FLOOR_2 - 1; y++)
                tileAt(x, y, ((x + y) & 1) ? T_TRUNK_SHADE : T_TRUNK);
        }
    }

    /* Mid-distance foliage breaks the skyline in small, offset clusters. */
    for (x = 1; x < SCREEN_COLS; x += 9)
    {
        tileAt(x, 7, T_LEAF_SHADE);
        tileAt(x + 1, 7, T_LEAF);
        if ((x % 3) != 1) tileAt(x + 2, 7, T_LEAF_SHADE);
        tileAt(x + 1, 6, T_LEAF);
        if ((x % 2) == 0) tileAt(x + 2, 6, T_LEAF_SHADE);
    }

    /* Three walkable forest decks, with alternating grass and soil grain. */
    drawPlatform(FLOOR_2);
    drawPlatform(FLOOR_1);
    drawPlatform(FLOOR_0);

    /* Roots, grass tufts and small flowers break up the straight platform edge. */
    for (x = 4; x < SCREEN_COLS; x += 8)
    {
        tileAt(x, FLOOR_2 + 2, T_TRUNK_SHADE);
        tileAt(x + 3, FLOOR_1 - 1, T_GRASS_ALT);
        tileAt(x + 5, FLOOR_0 - 1, T_GRASS);
    }
    tileAt(6, FLOOR_2 - 1, T_STAR);
    tileAt(17, FLOOR_1 - 1, T_STAR);
    tileAt(29, FLOOR_0 - 1, T_STAR);

    /* Continuous ladders between the three decks. */
    for (y = FLOOR_2 + 2; y < FLOOR_1; y++) tileAt(20, y, T_LADDER);
    for (y = FLOOR_1 + 2; y < FLOOR_0; y++)
    {
        tileAt(8, y, T_LADDER);
        tileAt(32, y, T_LADDER);
    }
    for (y = FLOOR_2 + 2; y < FLOOR_1; y++) tileAt(32, y, T_LADDER);

    /* Collectible glints. */
    tileAt(34, FLOOR_1 - 1, T_ORB);
    tileAt(35, FLOOR_1 - 1, T_GLOW);
    tileAt(27, FLOOR_0 - 1, T_LEAF);

    /* HUD plate is deliberately the highest-priority foreground layer. */
    for (x = 0; x < SCREEN_COLS; x++) tileAt(x, 0, T_STONE);
    VDP_drawText("FOREST WORLD", 1, 0);
    VDP_drawText("SCORE", 24, 0);
    VDP_drawText("LIVES", 1, 1);
    VDP_drawText("MOVE  CLIMB  A:KICK", 18, 1);
}
