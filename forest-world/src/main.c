#include <genesis.h>
#include "tiger_gfx.h"

/*
 * FOREST WORLD - first playable arcade prototype
 * Sega Mega Drive / Genesis | SGDK 2.11
 *
 * Text-mode prototype used to validate the arena loop and controller input.
 * Production pixel-art sprites and audio will replace the text rendering
 * after the movement/combat loop is validated on real emulator hardware.
 */

#define SCREEN_W 40
#define SCREEN_H 28
#define FLOOR_COUNT 3
#define ENEMY_COUNT 2

#define FLOOR_0 22
#define FLOOR_1 16
#define FLOOR_2 10

typedef struct
{
    s16 x;
    s16 y;          /* feet row */
    s16 floor;
    u8 cooldown;
    u8 invulnerable;
} Player;

typedef struct
{
    s16 x;
    s16 floor;
    s8 direction;
    u8 alive;
    u8 moveTimer;
} Enemy;

static Player player;
static Enemy enemies[ENEMY_COUNT];
static u16 score;
static u8 lives;
static u8 gameOver;
static u8 attackFlash;
static u16 previousButtons;
static bool facingLeft;
static u8 animationTick;

static const s16 floorRows[FLOOR_COUNT] = { FLOOR_0, FLOOR_1, FLOOR_2 };
static const s16 ladderXs[3] = { 8, 20, 32 };

static void drawAt(s16 x, s16 y, const char *s)
{
    if (x >= 0 && x < SCREEN_W && y >= 0 && y < SCREEN_H)
        VDP_drawText(s, x, y);
}

static void drawNumberAt(u16 value, s16 x, s16 y)
{
    char buffer[8];
    uintToStr(value, buffer, 1);
    drawAt(x, y, buffer);
}

static void resetGame(void)
{
    player.x = 4;
    player.floor = 0;
    player.y = FLOOR_0 - 1;
    player.cooldown = 0;
    player.invulnerable = 0;

    enemies[0].x = 27;
    enemies[0].floor = 0;
    enemies[0].direction = -1;
    enemies[0].alive = TRUE;
    enemies[0].moveTimer = 0;

    enemies[1].x = 35;
    enemies[1].floor = 1;
    enemies[1].direction = -1;
    enemies[1].alive = TRUE;
    enemies[1].moveTimer = 0;

    score = 0;
    lives = 3;
    gameOver = FALSE;
    attackFlash = 0;
    facingLeft = FALSE;
    animationTick = 0;
}

static void drawFloor(s16 row)
{
    s16 x;
    for (x = 0; x < SCREEN_W; x += 2)
        drawAt(x, row, "==");
}

static void drawLadder(s16 x, s16 topRow, s16 bottomRow)
{
    s16 y;
    for (y = topRow + 1; y < bottomRow; y++)
        drawAt(x, y, "H");
}

static void drawWorld(void)
{
    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);

    drawAt(1, 0, "FOREST WORLD");
    drawAt(25, 0, "SCORE:");
    drawNumberAt(score, 32, 0);
    drawAt(1, 1, "LIVES:");
    drawNumberAt(lives, 8, 1);
    drawAt(15, 1, "D-PAD MOVE / UP-DOWN CLIMB / A ATTACK");

    drawFloor(FLOOR_0);
    drawFloor(FLOOR_1);
    drawFloor(FLOOR_2);

    drawLadder(8, FLOOR_1, FLOOR_0);
    drawLadder(20, FLOOR_2, FLOOR_1);
    drawLadder(32, FLOOR_1, FLOOR_0);
    drawLadder(32, FLOOR_2, FLOOR_1);

    drawAt(0, 25, "COLLECT THE FALLING BONUSES - CLEAR THE ARENA!");
    drawAt(0, 27, "PROTOTYPE 01  |  MEGA DRIVE");

    {
        s16 i;
        for (i = 0; i < ENEMY_COUNT; i++)
        {
            if (enemies[i].alive)
                drawAt(enemies[i].x, floorRows[enemies[i].floor] - 1, "M");
        }
    }

    if (attackFlash)
    {
        s16 attackX = player.x + 1;
        if (attackX < SCREEN_W)
            drawAt(attackX, player.y, "*");
    }

    if (gameOver)
    {
        drawAt(14, 12, "GAME OVER");
        drawAt(8, 14, "PRESS START TO PLAY AGAIN");
    }
}


static void initTigerGraphics(void)
{
    /* Palette indices used by the 4bpp sprite: 6 orange, 7 dark stripes,
       8 cream muzzle/chest, 9 red sneakers. Index 0 remains transparent. */
    PAL_setColor(6, RGB24_TO_VDPCOLOR(0xF87820));
    PAL_setColor(7, RGB24_TO_VDPCOLOR(0x202028));
    PAL_setColor(8, RGB24_TO_VDPCOLOR(0xF8E8D0));
    PAL_setColor(9, RGB24_TO_VDPCOLOR(0xD84030));
    VDP_loadTileData(forestTigerAnimTiles, TILE_USER_INDEX + 16, 64, DMA);
    VDP_updateSprites(0, DMA);
}

static void drawTigerSprite(u16 buttons)
{
    u16 frame = 0;
    s16 screenX = (player.x * 8) - 16;
    s16 screenY = (floorRows[player.floor] - 1) * 8 - 24;

    if (buttons & BUTTON_LEFT) facingLeft = TRUE;
    if (buttons & BUTTON_RIGHT) facingLeft = FALSE;

    if (attackFlash) frame = 3;
    else if (buttons & (BUTTON_UP | BUTTON_DOWN)) frame = 2;
    else if (buttons & (BUTTON_LEFT | BUTTON_RIGHT))
        frame = (animationTick >> 3) & 1;

    if (screenX > -32 && screenX < 320 &&
        screenY > -32 && screenY < 224 &&
        (!player.invulnerable || ((player.invulnerable & 4) == 0)))
    {
        VDP_setSprite(0, screenX, screenY, SPRITE_SIZE(4, 4),
            TILE_ATTR_FULL(PAL0, TRUE, FALSE, facingLeft,
                           TILE_USER_INDEX + 16 + (frame * 16)));
        VDP_updateSprites(1, DMA);
    }
    else
        VDP_updateSprites(0, DMA);
}

static void movePlayer(u16 buttons)
{
    s16 nextX = player.x;
    s16 row = floorRows[player.floor];

    if (buttons & BUTTON_LEFT) nextX--;
    if (buttons & BUTTON_RIGHT) nextX++;
    if (nextX < 1) nextX = 1;
    if (nextX > SCREEN_W - 2) nextX = SCREEN_W - 2;
    player.x = nextX;

    if ((buttons & BUTTON_UP) && player.floor < FLOOR_COUNT - 1)
    {
        if ((player.x >= ladderXs[0] - 1 && player.x <= ladderXs[0] + 1 && player.floor == 0) ||
            (player.x >= ladderXs[1] - 1 && player.x <= ladderXs[1] + 1 && player.floor == 1) ||
            (player.x >= ladderXs[2] - 1 && player.x <= ladderXs[2] + 1))
        {
            player.floor++;
        }
    }
    else if ((buttons & BUTTON_DOWN) && player.floor > 0)
    {
        if ((player.x >= ladderXs[0] - 1 && player.x <= ladderXs[0] + 1 && player.floor == 1) ||
            (player.x >= ladderXs[1] - 1 && player.x <= ladderXs[1] + 1 && player.floor == 2) ||
            (player.x >= ladderXs[2] - 1 && player.x <= ladderXs[2] + 1))
        {
            player.floor--;
        }
    }

    row = floorRows[player.floor];
    player.y = row - 1;
}

static void attack(void)
{
    s16 i;
    if (player.cooldown) return;

    attackFlash = 5;
    player.cooldown = 12;

    for (i = 0; i < ENEMY_COUNT; i++)
    {
        s16 distance;
        if (!enemies[i].alive || enemies[i].floor != player.floor) continue;
        distance = enemies[i].x - player.x;
        if (distance >= -2 && distance <= 2)
        {
            enemies[i].alive = FALSE;
            score += 100;
        }
    }
}

static void updateEnemies(void)
{
    s16 i;
    for (i = 0; i < ENEMY_COUNT; i++)
    {
        Enemy *e = &enemies[i];
        if (!e->alive) continue;

        if (e->moveTimer) e->moveTimer--;
        else
        {
            e->moveTimer = 9;
            e->x += e->direction;
            if (e->x < 2) { e->x = 2; e->direction = 1; }
            if (e->x > SCREEN_W - 3) { e->x = SCREEN_W - 3; e->direction = -1; }
        }

        if (!player.invulnerable && e->floor == player.floor &&
            (e->x - player.x <= 1) && (e->x - player.x >= -1))
        {
            if (lives) lives--;
            player.invulnerable = 90;
            player.x = 4;
            player.floor = 0;
            player.y = FLOOR_0 - 1;
            if (!lives) gameOver = TRUE;
        }
    }
}

int main(bool hardReset)
{
    u16 buttons;
    u16 pressed;

    (void)hardReset;
    JOY_init();
    VDP_setScreenWidth320();
    VDP_setTextPlane(BG_A);
    initTigerGraphics();
    resetGame();

    while (TRUE)
    {
        buttons = JOY_readJoypad(JOY_1);
        pressed = buttons & (u16)~previousButtons;
        previousButtons = buttons;

        if (gameOver)
        {
            if (pressed & BUTTON_START) resetGame();
        }
        else
        {
            if (buttons & BUTTON_LEFT) movePlayer(BUTTON_LEFT);
            if (buttons & BUTTON_RIGHT) movePlayer(BUTTON_RIGHT);
            animationTick++;
            if (pressed & BUTTON_UP) movePlayer(BUTTON_UP);
            if (pressed & BUTTON_DOWN) movePlayer(BUTTON_DOWN);
            if (pressed & BUTTON_A) attack();

            updateEnemies();

            if (player.cooldown) player.cooldown--;
            if (player.invulnerable) player.invulnerable--;
            if (attackFlash) attackFlash--;

            if (!enemies[0].alive && !enemies[1].alive)
            {
                drawWorld();
                drawAt(11, 12, "ARENA CLEAR!  +500");
                score += 500;
                SYS_doVBlankProcess();
                while (!(JOY_readJoypad(JOY_1) & BUTTON_START))
                    SYS_doVBlankProcess();
                resetGame();
            }
        }

        drawWorld();
        drawTigerSprite(buttons);
        SYS_doVBlankProcess();
    }

    return 0;
}
