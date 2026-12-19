#include <genesis.h>

/*
 * FOREST KILLER — core gameplay prototype
 * Hero: FOREST, the cartoon tiger
 * Target: Sega Mega Drive / Genesis (SGDK)
 *
 * First graphics/gameplay integration pass: colored VDP tilemap plus a
 * 32x32 hardware-sprite FOREST. Horizontal motion uses 8.8 fixed-point
 * pixels so acceleration, braking, air control and friction can be tuned
 * independently without discarding sub-pixel movement.
 */

#define SCREEN_COLS 40
#define FLOOR_ROW   24
#define PLAYER_ROW  22
#define PLAYER_MIN  1
#define LEVEL_END   120
#define CAMERA_LEAD 12
#define ENEMY_START 32
#define ENEMY_MIN   24
#define ENEMY_MAX   40
#define ENEMY_STEP_FRAMES 8
#define SPRING_X    20
#define PLATFORM_START 42
#define PLATFORM_END   54
#define PLATFORM_ROW   18
#define GAP_START      68
#define GAP_END        75
#define FALL_LIMIT     ((PLAYER_ROW + 6) * 8)
#define CHECKPOINT_X   60
#define GATE_X         116

#define FIX_SHIFT 8
#define FIX_ONE   (1L << FIX_SHIFT)
#define MOVE_ACCEL_GROUND 48  /* 0.1875 px/frame^2 */
#define MOVE_ACCEL_AIR    24  /* 0.09375 px/frame^2 */
#define MOVE_BRAKE        96  /* 0.375 px/frame^2 */
#define FRICTION          32  /* 0.125 px/frame^2 */
#define MAX_SPEED       (6L * FIX_ONE)

#define GRAVITY          48  /* 0.1875 px/frame^2, 8.8 fixed-point. */
#define JUMP_VELOCITY   (-5L * FIX_ONE)
#define COYOTE_FRAMES    6
#define JUMP_BUFFER_FRAMES 6
#define SPRING_VELOCITY (-6L * FIX_ONE)

#define ORB_COUNT       12
#define TV_COUNT        8
#define SPIN_DURATION  12
#define SPIN_RANGE      2
#define KICK_DURATION   8
#define KICK_MIN_SPEED    (3L * FIX_ONE)
#define KICK_SUPER_SPEED  (5L * FIX_ONE)
#define KICK_RANGE      3

typedef struct
{
    s32 left, top, right, bottom;
} HitBox;

typedef struct
{
    s32 x;       /* Horizontal position, 8.8 fixed-point pixels. */
    s32 vx;      /* Horizontal velocity, 8.8 fixed-point pixels/frame. */
    s32 y;       /* Vertical position, 8.8 fixed-point world pixels. */
    s32 vy;       /* Vertical velocity, 8.8 fixed-point pixels/frame. */
    bool grounded;
    bool jumpCuttable; /* TRUE only for a manually initiated jump, never a spring launch. */
} Player;

static Player player;
static s16 enemyX;
static s16 enemyDirection;
static u8 enemyMoveTimer;
static u16 currentJoy;
static u16 score;
static u16 lives;
static u16 orbCount;
static bool gameOver;
static bool stageClear;
static bool spinActive;
static u8 spinTimer;
static bool kickActive;
static bool kickSuper;
static bool kickHit;
static s8 kickDirection;
static u8 kickTimer;
static u16 previousJoy;
static u8 coyoteTimer;
static u8 jumpBufferTimer;

static const s16 orbPositions[ORB_COUNT] = {8, 11, 14, 25, 28, 35, 46, 49, 52, 72, 76, 91};
static bool orbActive[ORB_COUNT];
static const s16 tvPositions[TV_COUNT] = {6, 16, 27, 35, 48, 63, 82, 104};
static bool tvActive[TV_COUNT];
static u16 tvsBroken;
static bool checkpointActive;
static s16 checkpointX;
static u8 invulnerabilityTimer;
static u8 blinkTimer;

static void damagePlayer(void);

static bool isOverGap(s16 worldColumn)
{
    return worldColumn >= GAP_START && worldColumn <= GAP_END;
}

/* player.x is the horizontal center; player.y is the feet anchor. The
   visible 32px sprite extends from y-24 to y+8. Use inset gameplay bounds. */
static HitBox playerHitBox(void)
{
    HitBox b;
    s32 x = player.x >> FIX_SHIFT;
    s32 y = player.y >> FIX_SHIFT;
    b.left = x - 11; b.right = x + 11;
    b.top = y - 20; b.bottom = y + 4;
    return b;
}

static HitBox objectHitBox(s16 column, s16 row, s16 width, s16 height)
{
    HitBox b;
    b.left = (s32)column * 8; b.top = (s32)row * 8;
    b.right = b.left + (s32)width * 8;
    b.bottom = b.top + (s32)height * 8;
    return b;
}

static bool boxesOverlap(HitBox a, HitBox b)
{
    return a.left < b.right && a.right > b.left &&
           a.top < b.bottom && a.bottom > b.top;
}

static s16 playerColumn(void)
{
    return (s16)((player.x >> FIX_SHIFT) >> 3);
}

/* Camera position in world pixels. Keeping the sub-tile remainder lets
   the VDP scroll smoothly instead of snapping eight pixels at a time. */
static s32 cameraPixel(void)
{
    s32 camera = (player.x >> FIX_SHIFT) - (CAMERA_LEAD * 8);
    const s32 maxCamera = (LEVEL_END - SCREEN_COLS) * 8;
    if (camera < 0) camera = 0;
    if (camera > maxCamera) camera = maxCamera;
    return camera;
}

static s16 cameraColumn(void)
{
    return (s16)(cameraPixel() >> 3);
}

static void drawNumber(u16 value, u16 x, u16 y)
{
    char text[8];
    uintToStr(value, text, 1);
    VDP_drawText(text, x, y);
}


#define GFX_BASE TILE_USER_INDEX
#define T_SKY 0
#define T_CANOPY 1
#define T_TRUNK 2
#define T_GRASS 3
#define T_SOIL 4
#define T_TIGER 5
#define T_STRIPE 6
#define T_MUZZLE 7
#define T_SHOE 8
#define T_ORB 9
#define T_TV 10
#define T_TVSCREEN 11
#define T_ENEMY 12
#define T_SPRING 13
#define T_CANOPY_SHADE 14
#define T_TRUNK_SHADE 15

/* 32x32 FOREST pose set: two run poses, one airborne pose, one kick pose.
   Palette indices: 0 transparent, 6 orange, 7 stripe/outline,
   8 cream, 9 red. Tile order is column-major (top-to-bottom, then left-to-right), as required by the Mega Drive VDP sprite pattern layout. */
static const u32 forestTigerAnimTiles[4 * 16 * 8] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000007, 0x00000707,
    0x00000007, 0x00000007, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000077, 0x00000788, 0x00007888, 0x00007888, 0x00000788, 0x00000077, 0x00000000, 0x00000000,
    0x00000000, 0x00000006, 0x00000067, 0x00006000, 0x00990000, 0x09900000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000077, 0x07777766, 0x76776766, 0x67666676, 0x67666676,
    0x76666676, 0x76667666, 0x76688869, 0x76888899, 0x78888899, 0x08888889, 0x07888886, 0x00788866,
    0x07777766, 0x77677777, 0x87667778, 0x87688788, 0x76688888, 0x76678888, 0x07777888, 0x06700000,
    0x67000000, 0x70000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x77700000, 0x67677777, 0x67666776, 0x67667667, 0x67667667,
    0x67667666, 0x66667666, 0x99688866, 0x99988886, 0x99988888, 0x99888888, 0x66888887, 0x66688870,
    0x66677770, 0x77767770, 0x88886777, 0x88888677, 0x88888667, 0x88887667, 0x88877770, 0x00006700,
    0x00006700, 0x00006700, 0x00000670, 0x00000067, 0x00000009, 0x00000009, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x70000000, 0x67000000, 0x67000000,
    0x77000000, 0x77000000, 0x70000000, 0x70000000, 0x70000000, 0x00000000, 0x00000000, 0x00000000,
    0x07700000, 0x78870000, 0x88887000, 0x88887670, 0x78876670, 0x07700667, 0x70007667, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x90000000, 0x90000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000007, 0x00000007,
    0x00000007, 0x00000007, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000077, 0x00000788, 0x00007888, 0x00007888, 0x00000788, 0x00000077, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000077, 0x07777766, 0x76776766, 0x67666676, 0x67666676,
    0x76666676, 0x76667666, 0x76688869, 0x76888899, 0x78888899, 0x08888889, 0x07888886, 0x00788866,
    0x07777766, 0x77677777, 0x87667778, 0x87688788, 0x76688888, 0x76678888, 0x07777888, 0x00670000,
    0x00670000, 0x00067000, 0x00006700, 0x00000670, 0x00000099, 0x00000099, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x77700000, 0x67677777, 0x67666776, 0x67667667, 0x67667667,
    0x67667666, 0x66667666, 0x99688866, 0x99988886, 0x99988888, 0x99888888, 0x66888887, 0x66688870,
    0x66677770, 0x77767770, 0x88886777, 0x88888677, 0x88888667, 0x88887667, 0x88877770, 0x00067000,
    0x00067000, 0x00670000, 0x06700000, 0x67000000, 0x99000000, 0x99000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x70000000, 0x67000000, 0x67000000,
    0x77000000, 0x77000000, 0x70000000, 0x70000000, 0x70000000, 0x00000000, 0x00000000, 0x00000000,
    0x07700000, 0x78870000, 0x88887000, 0x88887670, 0x78876670, 0x07700667, 0x70007667, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000007, 0x00000007,
    0x00000007, 0x00000007, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000077, 0x00000788, 0x00007888, 0x00007888, 0x00000788, 0x00000077, 0x00000000, 0x00000000,
    0x00000006, 0x00000067, 0x00000670, 0x00006700, 0x00990000, 0x09900000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000077, 0x07777766, 0x76776766, 0x67666676, 0x67666676,
    0x76666676, 0x76667666, 0x76688869, 0x76888899, 0x78888899, 0x08888889, 0x07888886, 0x00788866,
    0x07777766, 0x77677777, 0x87667778, 0x87688788, 0x76688888, 0x76678888, 0x07777888, 0x67000000,
    0x70000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x77700000, 0x67677777, 0x67666776, 0x67667667, 0x67667667,
    0x67667666, 0x66667666, 0x99688866, 0x99988886, 0x99988888, 0x99888888, 0x66888887, 0x66688870,
    0x66677770, 0x77767770, 0x88886777, 0x88888677, 0x88888667, 0x88887667, 0x88877770, 0x00006700,
    0x00000670, 0x00000067, 0x00000006, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x70000000, 0x67000000, 0x67000000,
    0x77000000, 0x77000000, 0x70000000, 0x70000000, 0x70000000, 0x00000000, 0x00000000, 0x00000000,
    0x07700000, 0x78870000, 0x88887000, 0x88887670, 0x78876670, 0x07700667, 0x70007667, 0x00000000,
    0x00000000, 0x00000000, 0x70000000, 0x67000000, 0x09900000, 0x09900000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000007, 0x00000007,
    0x00000007, 0x00000007, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000077, 0x00000788, 0x00007888, 0x00007888, 0x00000788, 0x00000077, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000077, 0x07777766, 0x76776766, 0x67666676, 0x67666676,
    0x76666676, 0x76667666, 0x76688869, 0x76888899, 0x78888899, 0x08888889, 0x07888886, 0x00788866,
    0x07777766, 0x77677777, 0x87667778, 0x87688788, 0x76688888, 0x76678888, 0x07777888, 0x00670000,
    0x00067000, 0x00006700, 0x00000670, 0x00000066, 0x00000099, 0x00000009, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x77700000, 0x67677777, 0x67666776, 0x67667667, 0x67667667,
    0x67667666, 0x66667666, 0x99688866, 0x99988886, 0x99988888, 0x99888888, 0x66888887, 0x66688870,
    0x66677770, 0x77767770, 0x88886777, 0x88888677, 0x88888667, 0x88887667, 0x88877770, 0x00067000,
    0x00670000, 0x06700000, 0x67000000, 0x70000000, 0x00000000, 0x90000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x70000000, 0x67000000, 0x67000000,
    0x77000000, 0x77000000, 0x70000000, 0x70000000, 0x70000000, 0x00000000, 0x00000000, 0x00000000,
    0x07700000, 0x78870000, 0x88887000, 0x88887670, 0x78876670, 0x07700667, 0x70007667, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

static void tileAt(u16 x, u16 y, u16 pal, u16 tile)
{
    if (x < 40 && y < 28)
        VDP_setTileMapXY(BG_A, TILE_ATTR_FULL(pal, TRUE, FALSE, FALSE, GFX_BASE + tile), x, y);
}

static void initGraphics(void)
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
    PAL_setColor(13, RGB24_TO_VDPCOLOR(0xB8E8F8));
    PAL_setColor(14, RGB24_TO_VDPCOLOR(0xD8D0B8));
    PAL_setColor(15, RGB24_TO_VDPCOLOR(0xC84038));
    PAL_setColor(16, RGB24_TO_VDPCOLOR(0xF8F8F8));
    PAL_setColor(17, RGB24_TO_VDPCOLOR(0xA8E858));
    PAL_setColor(18, RGB24_TO_VDPCOLOR(0xE0B878));

    /* Hand-authored 8x8 4bpp pixel tiles. Each row packs eight color nibbles. */
    static const u32 art[T_TRUNK_SHADE + 1][8] =
    {
        /* Sky */
        {0x11111111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111,0x11111111},
        /* Layered leafy canopy */
        {0x00222200,0x02233220,0x22333322,0x23322332,0x22222222,0x22332222,0x23333222,0x22222222},
        /* Tree trunk with bark grain */
        {0x44444444,0x44454444,0x44454444,0x44444444,0x54444444,0x44444444,0x44454444,0x44444444},
        /* Grass edge */
        {0x33333333,0x23232323,0x33333333,0x33323333,0x33333333,0x33333333,0x33333333,0x33333333},
        /* Earth with darker flecks */
        {0x55555555,0x55545555,0x55555555,0x54555555,0x55555555,0x55555545,0x55555555,0x55555555},
        /* FOREST orange body */
        {0x00066000,0x00666660,0x06666666,0x06666666,0x00666660,0x00666600,0x00066000,0x00000000},
        /* Black tiger stripes */
        {0x00077000,0x00700700,0x07000070,0x07000070,0x00700700,0x00077000,0x00000000,0x00000000},
        /* Cream muzzle / chest */
        {0x00000000,0x00088000,0x00888800,0x08888880,0x00888800,0x00088000,0x00000000,0x00000000},
        /* Red sneakers */
        {0x00000000,0x00000000,0x00099000,0x00999990,0x09999990,0x09999900,0x00000000,0x00000000},
        /* Golden energy orb */
        {0x000AA000,0x00AAAA00,0x0AAAAAA0,0x0AAAAAA0,0x0AAAAAA0,0x00AAAA00,0x000AA000,0x00000000},
        /* CRT cabinet */
        {0x00BBBB00,0x0BBBBBB0,0xBB0000BB,0xBB0000BB,0xBBBBBBBB,0x0BBBBBB0,0x00B00B00,0x00000000},
        /* Cyan screen with bright reflection */
        {0x000CC000,0x00CCCC00,0x0CCCCCC0,0x0CCCCCC0,0x0CCCCCC0,0x00CCCC00,0x000CC000,0x00000000},
        /* Small enemy silhouette */
        {0x000DD000,0x00DDDDD0,0x0DD0DD00,0x0DDDDDD0,0x00DDDD00,0x000DD000,0x00D00D00,0x00000000},
        /* Spring coils */
        {0x000EE000,0x00E00E00,0x0EEEEEE0,0x00E00E00,0x0EEEEEE0,0x00E00E00,0x000EE000,0x00000000},
        /* Deep canopy shadow: broken leaf clusters, not a solid rectangle. */
        {0x00022200,0x00222220,0x02222222,0x22222222,0x22222222,0x02222220,0x00222200,0x00000000},
        /* Shaded bark with a few lighter grain marks. */
        {0x55555555,0x55545555,0x55555554,0x55555555,0x54555555,0x55555555,0x55545555,0x55555555}
    };
    for (u16 t = 0; t <= T_TRUNK_SHADE; t++)
        VDP_loadTileData(art[t], GFX_BASE + t, 1, DMA);

    /* Reserve the next 16 tiles for FOREST's 32x32 hardware sprite. */
    VDP_loadTileData(forestTigerAnimTiles, GFX_BASE + 16, 64, DMA);
}

static void drawScene(void)
{
    u16 x, y, i;
    s32 cameraX = cameraPixel();
    s16 camera = (s16)(cameraX >> 3);
    s16 cameraSubpixel = (s16)(cameraX & 7);
    s16 sx;

    /* BG_A is rebuilt in whole 8px cells; the plane scroll supplies the
       remaining pixels so the scenery and foreground move continuously. */
    VDP_setHorizontalScroll(BG_A, -cameraSubpixel);

    for (y = 0; y < 28; y++)
        for (x = 0; x < 40; x++)
            tileAt(x, y, PAL0, T_SKY);

    /* Dense, uneven canopy band. Its lower edge varies by world column,
       creating a forest ceiling instead of isolated repeated blocks. */
    for (x = 0; x < 40; x++)
    {
        s16 worldX = camera + x;
        u16 phase = (u16)(worldX % 19);
        tileAt(x, 5, PAL0, (phase % 5 == 0) ? T_CANOPY_SHADE : T_CANOPY);
        tileAt(x, 6, PAL0, (phase % 4 == 0) ? T_CANOPY_SHADE : T_CANOPY);
        if ((phase < 15) || (phase > 17))
            tileAt(x, 7, PAL0, (phase % 3 == 0) ? T_CANOPY_SHADE : T_CANOPY);
        if ((phase >= 3 && phase <= 12) || phase >= 17)
            tileAt(x, 8, PAL0, T_CANOPY_SHADE);
    }

    /* Tree trunks are two tiles wide with alternating bark shade. Their
       spacing is world-based, so they remain stable while the camera moves. */
    for (i = 0; i < 6; i++)
    {
        sx = (s16)(i * 21 + 5 - camera);
        while (sx < -1) sx += 126;
        if (sx >= -1 && sx < 40)
            for (y = 9; y < FLOOR_ROW - 1; y++)
            {
                if (sx >= 0 && sx < 40)
                    tileAt((u16)sx, y, PAL0, T_TRUNK);
                if (sx + 1 >= 0 && sx + 1 < 40)
                    tileAt((u16)(sx + 1), y, PAL0,
                           ((y + i) & 1) ? T_TRUNK_SHADE : T_TRUNK);
            }
    }

    for (x = 0; x < 40; x++)
    {
        s16 worldX = camera + x;
        if (!isOverGap(worldX))
        {
            /* Break up the ruler-straight grass edge with occasional dark
               leaf clumps; vary soil flecks by world position, not screen. */
            tileAt(x, FLOOR_ROW - 1, PAL0,
                   ((worldX % 7) == 0) ? T_CANOPY_SHADE : T_GRASS);
            for (y = FLOOR_ROW; y < 28; y++)
            {
                u16 soilTile = (((worldX + y * 3) % 11) == 0) ?
                               T_TRUNK_SHADE : T_SOIL;
                tileAt(x, y, PAL0, soilTile);
            }
        }
    }

    sx = PLATFORM_START - camera;
    for (i = 0; i <= PLATFORM_END - PLATFORM_START; i++)
        if (sx + i >= 0 && sx + i < 40)
        {
            tileAt((u16)(sx + i), PLATFORM_ROW, PAL0, T_GRASS);
            tileAt((u16)(sx + i), PLATFORM_ROW + 1, PAL0, T_SOIL);
        }

    sx = SPRING_X - camera;
    if (sx >= 0 && sx < 40)
            tileAt((u16)sx, FLOOR_ROW - 2, PAL0, T_SPRING);

    for (i = 0; i < ORB_COUNT; i++)
        if (orbActive[i])
        {
            sx = orbPositions[i] - camera;
            if (sx >= 0 && sx < 40)
                tileAt((u16)sx, FLOOR_ROW - 2, PAL0, T_ORB);
        }

    for (i = 0; i < TV_COUNT; i++)
        if (tvActive[i])
        {
            sx = tvPositions[i] - camera;
            if (sx >= 0 && sx < 39)
            {
                tileAt((u16)sx, FLOOR_ROW - 3, PAL0, T_TV);
                tileAt((u16)(sx + 1), FLOOR_ROW - 3, PAL0, T_TVSCREEN);
                tileAt((u16)sx, FLOOR_ROW - 2, PAL0, T_TV);
            }
        }

    sx = enemyX - camera;
    if (sx >= 0 && sx < 40)
        tileAt((u16)sx, FLOOR_ROW - 2, PAL0, T_ENEMY);

    /* Animated 32x32 FOREST hardware sprite. */
    VDP_clearSprites();
    {
        static u8 runFrame = 0;
        static u8 animTick = 0;
        u16 frame = 0;
        s16 playerScreenX = (s16)((player.x >> FIX_SHIFT) - cameraX - 16);
        s16 playerScreenY = (s16)((player.y >> FIX_SHIFT) - 24);

        if (kickActive) frame = 3;                 /* extended kick pose */
        else if (!player.grounded) frame = 2;     /* airborne tuck pose */
        else if (player.vx > FIX_ONE || player.vx < -FIX_ONE)
        {
            if (++animTick >= 5)
            {
                animTick = 0;
                /* Frames 0-1 are the two usable run poses.
                   Frame 2 is reserved for airborne; frame 3 for Tiger Kick. */
                runFrame = (runFrame + 1) & 1;
            }
            frame = runFrame;
        }
        else
        {
            animTick = 0;
            runFrame = 0;
            frame = 0;                            /* standing pose */
        }

        if (playerScreenX > -32 && playerScreenX < 320 &&
            playerScreenY > -32 && playerScreenY < 224 &&
            (invulnerabilityTimer == 0 || (blinkTimer & 4) == 0))
        {
            VDP_setSprite(0, playerScreenX, playerScreenY, SPRITE_SIZE(4, 4),
                          TILE_ATTR_FULL(PAL0, TRUE, FALSE, player.vx < 0,
                                         GFX_BASE + 16 + frame * 16));
            VDP_updateSprites(1, DMA);
        }
        else
            VDP_updateSprites(0, DMA);
    }

    sx = GATE_X - camera;
    if (sx >= 0 && sx < 40)
    {
        tileAt((u16)sx, FLOOR_ROW - 3, PAL0, T_TV);
        tileAt((u16)sx, FLOOR_ROW - 2, PAL0, T_TVSCREEN);
    }

    VDP_clearPlane(BG_B, TRUE);
    VDP_drawTextBG(BG_B, "FOREST KILLER  /  DEEP GREEN FOREST", 1, 1);
    VDP_drawTextBG(BG_B, "SCORE", 1, 3); drawNumber(score, 7, 3);
    VDP_drawTextBG(BG_B, "ORB", 12, 3); drawNumber(orbCount, 16, 3);
    VDP_drawTextBG(BG_B, "LIFE", 22, 3); drawNumber(lives, 27, 3);
    VDP_drawTextBG(BG_B, "TV", 32, 3); drawNumber(tvsBroken, 35, 3);
    if (gameOver) VDP_drawTextBG(BG_B, "GAME OVER - PRESS START", 10, 14);
    else if (stageClear) VDP_drawTextBG(BG_B, "ACT 1 CLEAR - PRESS START", 9, 14);
}

static void resetGame(void)
{
    u16 i;

    checkpointActive = FALSE;
    checkpointX = 4;

    player.x = (s32)checkpointX * 8 * FIX_ONE;
    player.vx = 0;
    player.y = (s32)PLAYER_ROW * 8 * FIX_ONE;
    player.vy = 0;
    player.grounded = TRUE;
    player.jumpCuttable = FALSE;
    coyoteTimer = 0;
    jumpBufferTimer = 0;

    enemyX = ENEMY_START;
    enemyDirection = -1;
    enemyMoveTimer = 0;

    score = 0;
    lives = 3;
    orbCount = 0;
    gameOver = FALSE;
    stageClear = FALSE;
    spinActive = FALSE;
    spinTimer = 0;
    kickActive = FALSE;
    kickSuper = FALSE;
    kickHit = FALSE;
    kickDirection = 1;
    kickTimer = 0;
    previousJoy = 0;
    invulnerabilityTimer = 0;
    blinkTimer = 0;

    for (i = 0; i < ORB_COUNT; i++)
        orbActive[i] = TRUE;

    tvsBroken = 0;
    for (i = 0; i < TV_COUNT; i++)
        tvActive[i] = TRUE;

}

static void updateHorizontal(u16 joy)
{
    /* A committed Tiger Kick locks horizontal steering until impact/recovery. */
    s32 accel = player.grounded ? MOVE_ACCEL_GROUND : MOVE_ACCEL_AIR;
    s32 leftBound = (s32)PLAYER_MIN * 8 * FIX_ONE;
    s32 rightBound = (s32)LEVEL_END * 8 * FIX_ONE;

    /* A committed Tiger Kick locks steering until impact/recovery. */
    if (kickActive)
    {
        player.x += player.vx;
        if (player.x < leftBound) player.x = leftBound;
        if (player.x > rightBound) player.x = rightBound;
        return;
    }

    /* Reverse input brakes first; it does not instantly reverse momentum. */
    if ((joy & BUTTON_LEFT) && player.vx > 0)
        player.vx -= (player.vx < MOVE_BRAKE) ? player.vx : MOVE_BRAKE;
    else if ((joy & BUTTON_RIGHT) && player.vx < 0)
        player.vx += (-player.vx < MOVE_BRAKE) ? -player.vx : MOVE_BRAKE;
    else if (joy & BUTTON_LEFT)
    {
        player.vx -= accel;
        if (player.vx < -MAX_SPEED) player.vx = -MAX_SPEED;
    }
    else if (joy & BUTTON_RIGHT)
    {
        player.vx += accel;
        if (player.vx > MAX_SPEED) player.vx = MAX_SPEED;
    }
    else if (player.vx > 0)
    {
        player.vx -= (player.vx < FRICTION) ? player.vx : FRICTION;
    }
    else if (player.vx < 0)
    {
        player.vx += (-player.vx < FRICTION) ? -player.vx : FRICTION;
    }

    player.x += player.vx;

    if (player.x < leftBound)
    {
        player.x = leftBound;
        if (player.vx < 0) player.vx = 0;
    }
    else if (player.x > rightBound)
    {
        player.x = rightBound;
        if (player.vx > 0) player.vx = 0;
    }
}

static void updateVertical(u16 joy)
{
    s32 previousY = player.y;
    s16 px = playerColumn();
    bool jumpPressed = (joy & (BUTTON_UP | BUTTON_A)) != 0;
    bool jumpWasHeld = (previousJoy & (BUTTON_UP | BUTTON_A)) != 0;
    bool overGap = isOverGap(px);
    /* The anchor is at the feet; surface rows are 8px above sprite anchor. */
    const s32 platformY = ((s32)PLATFORM_ROW * 8 - 8) * FIX_ONE;
    const s32 floorY = (s32)PLAYER_ROW * 8 * FIX_ONE;
    const s32 ceilingY = (s32)7 * 8 * FIX_ONE;

    /* A short input buffer makes jumps register just before landing; coyote
       time permits a forgiving jump just after leaving an edge. */
    if (jumpPressed && !jumpWasHeld)
        jumpBufferTimer = JUMP_BUFFER_FRAMES;
    else if (jumpBufferTimer > 0)
        jumpBufferTimer--;

    if (player.grounded)
        coyoteTimer = COYOTE_FRAMES;
    else if (coyoteTimer > 0)
        coyoteTimer--;

    /* Walking off a platform or solid ground starts a real pixel-space fall. */
    if (player.grounded && player.y == platformY &&
        (px < PLATFORM_START || px > PLATFORM_END))
    {
        player.grounded = FALSE;
        player.vy = 0;
    }

    if (player.grounded && overGap)
    {
        player.grounded = FALSE;
        player.vy = 0;
    }

    /* Buffered jump + coyote window: responsive without automatic bunny-hops. */
    if (jumpBufferTimer > 0 && (player.grounded || coyoteTimer > 0))
    {
        player.vy = JUMP_VELOCITY;
        player.grounded = FALSE;
        player.jumpCuttable = TRUE;
        jumpBufferTimer = 0;
        coyoteTimer = 0;
    }

    if (!player.grounded)
    {
        /* Releasing jump early cuts the upward impulse for a shorter hop.
           Spring launches remain full-height because they are not jump-cuttable. */
        if (player.jumpCuttable && !jumpPressed && player.vy < 0)
        {
            player.vy /= 2;
            player.jumpCuttable = FALSE;
        }

        /* Integrate position before gravity, keeping sub-pixel precision. */
        player.y += player.vy;
        player.vy += GRAVITY;

        /* Swept top-surface test: land only while descending through it. */
        if (player.vy > 0 && previousY <= platformY &&
            player.y >= platformY && px >= PLATFORM_START && px <= PLATFORM_END)
        {
            player.y = platformY;
            player.vy = 0;
            player.grounded = TRUE;
            player.jumpCuttable = FALSE;
            coyoteTimer = COYOTE_FRAMES;
        }
        else if (!overGap && player.vy > 0 &&
                 previousY <= floorY && player.y >= floorY)
        {
            player.y = floorY;
            player.vy = 0;
            player.grounded = TRUE;
            player.jumpCuttable = FALSE;
            coyoteTimer = COYOTE_FRAMES;
        }
        else if (overGap && player.y > (s32)FALL_LIMIT * FIX_ONE)
        {
            damagePlayer();
            return;
        }
    }

    /* Wide enough to collect the spring at maximum horizontal speed. */
    if (player.grounded)
    {
        s32 springX = (s32)SPRING_X * 8 * FIX_ONE;
        s32 dx = player.x - springX;
        if (dx < 0) dx = -dx;

        if (dx <= 12L * FIX_ONE)
        {
            player.vy = SPRING_VELOCITY;
            player.grounded = FALSE;
            player.jumpCuttable = FALSE;
            coyoteTimer = 0;
        }
    }

    /* Keep the character inside the upper playfield. */
    if (player.y < ceilingY)
    {
        player.y = ceilingY;
        if (player.vy < 0)
            player.vy = 0;
    }
}

static void updateAttack(u16 joy)
{
    bool attackNow = (joy & (BUTTON_B | BUTTON_C)) != 0;
    bool attackWasHeld = (previousJoy & (BUTTON_B | BUTTON_C)) != 0;
    bool kickRequested = ((joy & BUTTON_DOWN) != 0) &&
                         ((joy & BUTTON_B) != 0) &&
                         ((previousJoy & BUTTON_B) == 0);
    s32 speed = player.vx;

    if (speed < 0)
        speed = -speed;

    if (kickRequested && player.grounded && !kickActive && speed >= KICK_MIN_SPEED)
    {
        kickActive = TRUE;
        kickSuper = (speed >= KICK_SUPER_SPEED);
        kickHit = FALSE;
        kickTimer = KICK_DURATION;
        kickDirection = (player.vx >= 0) ? 1 : -1;
        spinActive = FALSE;
        spinTimer = 0;

        /* A committed forward burst makes the kick feel weighty. */
        if (kickSuper)
            player.vx = kickDirection * MAX_SPEED;
        else if (speed < MAX_SPEED - 2 * FIX_ONE)
            player.vx = kickDirection * (MAX_SPEED - 2 * FIX_ONE);
    }
    else if (attackNow && !attackWasHeld && !kickActive &&
             (joy & BUTTON_DOWN) == 0)
    {
        spinActive = TRUE;
        spinTimer = SPIN_DURATION;
    }

    if (spinTimer > 0)
    {
        spinTimer--;
        if (spinTimer == 0)
            spinActive = FALSE;
    }

    if (kickTimer > 0)
    {
        kickTimer--;
        if (kickTimer == 0 && kickActive)
        {
            kickActive = FALSE;
            /* A missed kick costs momentum and briefly slows FOREST. */
            if (!kickHit)
                player.vx = kickDirection * (2 * FIX_ONE);
        }
    }
}

static void updatePlayer(u16 joy)
{
    updateHorizontal(joy);
    updateVertical(joy);
    updateAttack(joy);
}

static void updateCheckpoint(void)
{
    /* Activate once FOREST reaches the marker on the main ground route. */
    if (!checkpointActive && player.grounded &&
        playerColumn() >= CHECKPOINT_X)
    {
        checkpointActive = TRUE;
        checkpointX = CHECKPOINT_X;
    }
}

static void updateStageClear(void)
{
    if (!stageClear && player.grounded && playerColumn() >= GATE_X)
    {
        stageClear = TRUE;
        player.vx = 0;
        player.vy = 0;
        kickActive = FALSE;
        spinActive = FALSE;
        kickTimer = 0;
        spinTimer = 0;
    }
}

static void updateCollectibles(void)
{
    u16 i;
    HitBox p = playerHitBox();
    for (i = 0; i < ORB_COUNT; i++)
    {
        HitBox orb = objectHitBox(orbPositions[i], FLOOR_ROW - 2, 1, 1);
        if (orbActive[i] && boxesOverlap(p, orb))
        {
            orbActive[i] = FALSE;
            orbCount++;
            score += 10;
        }
    }
}

static void updateZTelevisions(void)
{
    u16 i;
    HitBox p = playerHitBox();
    for (i = 0; i < TV_COUNT; i++)
    {
        HitBox tv = objectHitBox(tvPositions[i], FLOOR_ROW - 3, 2, 2);
        HitBox attack = p;
        bool hit = FALSE;
        if (!tvActive[i]) continue;
        if (kickActive)
        {
            if (kickDirection > 0) { attack.left = p.right - 2; attack.right = p.right + 18; }
            else { attack.left = p.left - 18; attack.right = p.left + 2; }
            hit = boxesOverlap(attack, tv);
        }
        else if (spinActive)
        {
            attack.left -= 8; attack.right += 8;
            attack.top -= 8; attack.bottom += 8;
            hit = boxesOverlap(attack, tv);
        }
        if (hit)
        {
            tvActive[i] = FALSE; tvsBroken++; score += 150;
            if (kickActive)
            {
                kickHit = TRUE; kickActive = FALSE; kickTimer = 0;
                player.vx = kickDirection * (kickSuper ? MAX_SPEED : MAX_SPEED - 2 * FIX_ONE);
            }
        }
        else if (!player.grounded && player.vy > 0 && boxesOverlap(p, tv) &&
                 p.bottom <= tv.top + 8)
        {
            tvActive[i] = FALSE; tvsBroken++; score += 150;
            player.vy = JUMP_VELOCITY;
        }
    }
}

static void damagePlayer(void)
{
    if (invulnerabilityTimer > 0 || gameOver) return;
    if (lives > 0)
        lives--;

    if (lives == 0)
    {
        gameOver = TRUE;
        return;
    }

    player.x = (s32)checkpointX * 8 * FIX_ONE;
    player.vx = 0;
    player.y = (s32)PLAYER_ROW * 8 * FIX_ONE;
    player.vy = 0;
    player.grounded = TRUE;
    player.jumpCuttable = FALSE;
    coyoteTimer = 0;
    jumpBufferTimer = 0;
    invulnerabilityTimer = 90;
    blinkTimer = 0;
    spinActive = FALSE;
    spinTimer = 0;
    kickActive = FALSE;
    kickTimer = 0;
    kickHit = FALSE;
    kickSuper = FALSE;
    /* Restore the patrol to a predictable position after a fall. */
    enemyX = ENEMY_START;
    enemyDirection = -1;
    enemyMoveTimer = 0;
}

static void updateEnemy(void)
{
    HitBox p, enemy, attack;
    bool attackHit = FALSE;
    enemyMoveTimer++;
    if (enemyMoveTimer >= ENEMY_STEP_FRAMES)
    {
        enemyMoveTimer = 0;
        enemyX += enemyDirection;
        if (enemyX <= ENEMY_MIN) enemyDirection = 1;
        else if (enemyX >= ENEMY_MAX) enemyDirection = -1;
    }
    p = playerHitBox();
    enemy = objectHitBox(enemyX, FLOOR_ROW - 2, 1, 1);
    if (kickActive && !kickHit)
    {
        attack = p;
        if (kickDirection > 0) { attack.left = p.right - 2; attack.right = p.right + 20; }
        else { attack.left = p.left - 20; attack.right = p.left + 2; }
        attackHit = boxesOverlap(attack, enemy);
    }
    else if (spinActive)
    {
        attack = p;
        attack.left -= 8; attack.right += 8;
        attack.top -= 8; attack.bottom += 8;
        attackHit = boxesOverlap(attack, enemy);
    }
    if (attackHit)
    {
        bool wasKick = kickActive;
        if (wasKick) kickHit = TRUE;
        kickActive = FALSE; kickTimer = 0;
        enemyX = ENEMY_START; enemyDirection = -1;
        score += wasKick ? (kickSuper ? 400 : 200) : 100;
        if (wasKick)
            player.vx = kickDirection * (kickSuper ? MAX_SPEED : MAX_SPEED - 2 * FIX_ONE);
    }
    else if (boxesOverlap(p, enemy)) damagePlayer();
}

int main(bool hardReset)
{
    u16 joy;

    (void) hardReset;

    VDP_setTextPlane(BG_B);
    VDP_setTextPalette(PAL0);
    VDP_setBackgroundColor(1);
    initGraphics();

    JOY_init();
    resetGame();

    while (TRUE)
    {
        joy = JOY_readJoypad(JOY_1);
        currentJoy = joy;

        if (gameOver || stageClear)
        {
            if ((joy & BUTTON_START) && !(previousJoy & BUTTON_START))
                resetGame();
        }
        else
        {
            if (invulnerabilityTimer > 0) { invulnerabilityTimer--; blinkTimer++; }
            updatePlayer(joy);
            updateCheckpoint();
            updateStageClear();
            if (!stageClear)
            {
                updateCollectibles();
                updateEnemy();
                updateZTelevisions();
            }
        }

        drawScene();
        previousJoy = joy;
        SYS_doVBlankProcess();
    }

    return 0;
}
