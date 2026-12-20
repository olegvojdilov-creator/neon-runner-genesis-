#include <genesis.h>
#include "forest_world.h"

/* FOREST WORLD — illustrated arena rebuild, SGDK 2.11 */
typedef struct { s16 x; s16 floor; u8 cooldown; u8 invulnerable; } Player;
typedef struct { s16 x; s16 floor; s8 direction; u8 alive; u8 moveTimer; } Enemy;

static Player player;
static Enemy enemies[ENEMY_COUNT];
static u16 score;
static u8 lives;
static u8 gameOver, attackFlash, facingLeft, animationTick;
static u16 previousButtons;
static u16 shownScore = 0xFFFF;
static u8 shownLives = 0xFF;
static u8 gameOverDrawn = FALSE;
static u8 horizontalRepeat = 0;
static const s16 floorRows[FLOOR_COUNT] = { FLOOR_0, FLOOR_1, FLOOR_2 };
static const s16 ladderXs[3] = { 8, 20, 32 };

static void resetGame(void)
{
    player.x = 4; player.floor = 0; player.cooldown = 0; player.invulnerable = 0;
    enemies[0].x = 27; enemies[0].floor = 0; enemies[0].direction = -1; enemies[0].alive = TRUE; enemies[0].moveTimer = 0;
    enemies[1].x = 35; enemies[1].floor = 1; enemies[1].direction = -1; enemies[1].alive = TRUE; enemies[1].moveTimer = 0;
    score = 0; lives = 3; gameOver = FALSE; attackFlash = 0; facingLeft = FALSE; animationTick = 0;
    horizontalRepeat = 0; previousButtons = 0; gameOverDrawn = FALSE;
}

static void updateHud(void)
{
    char buf[8];
    if (shownScore != score)
    {
        uintToStr(score, buf, 1);
        VDP_drawText("      ", 30, 0);
        VDP_drawText(buf, 30, 0);
        shownScore = score;
    }
    if (shownLives != lives)
    {
        uintToStr(lives, buf, 1);
        VDP_drawText("  ", 7, 1);
        VDP_drawText(buf, 7, 1);
        shownLives = lives;
    }
}

static void drawActors(u16 buttons)
{
    u16 frame = 0;
    s16 px = (player.x * 8) - 16;
    s16 py = (floorRows[player.floor] - 1) * 8 - 24;
    u16 count = 0;
    s16 i;

    if (buttons & BUTTON_LEFT) facingLeft = TRUE;
    if (buttons & BUTTON_RIGHT) facingLeft = FALSE;
    if (attackFlash) frame = 3;
    else if (buttons & (BUTTON_UP | BUTTON_DOWN)) frame = 2;
    else if (buttons & (BUTTON_LEFT | BUTTON_RIGHT)) frame = (animationTick >> 3) & 1;

    VDP_clearSprites();
    if (px > -32 && px < 320 && py > -32 && py < 224 &&
        (!player.invulnerable || ((player.invulnerable & 4) == 0)))
    {
        VDP_setSprite(count++, px, py, SPRITE_SIZE(4, 4),
            TILE_ATTR_FULL(PAL0, TRUE, FALSE, facingLeft, GFX_BASE + 16 + frame * 16));
    }

    for (i = 0; i < ENEMY_COUNT; i++)
    {
        s16 ex, ey;
        if (!enemies[i].alive) continue;
        ex = enemies[i].x * 8 - 4;
        ey = (floorRows[enemies[i].floor] - 1) * 8 - 8;
        VDP_setSprite(count++, ex, ey, SPRITE_SIZE(2, 2),
            TILE_ATTR_FULL(PAL1, TRUE, FALSE, enemies[i].direction > 0, GFX_BASE + 80));
    }
    VDP_updateSprites(count, DMA);
}

static void movePlayer(u16 buttons)
{
    if (buttons & BUTTON_LEFT) { player.x--; facingLeft = TRUE; }
    if (buttons & BUTTON_RIGHT) { player.x++; facingLeft = FALSE; }
    if (player.x < 1) player.x = 1;
    if (player.x > SCREEN_COLS - 2) player.x = SCREEN_COLS - 2;

    if ((buttons & BUTTON_UP) && player.floor < FLOOR_COUNT - 1)
    {
        if ((player.x >= ladderXs[0]-1 && player.x <= ladderXs[0]+1 && player.floor == 0) ||
            (player.x >= ladderXs[1]-1 && player.x <= ladderXs[1]+1 && player.floor == 1) ||
            (player.x >= ladderXs[2]-1 && player.x <= ladderXs[2]+1)) player.floor++;
    }
    else if ((buttons & BUTTON_DOWN) && player.floor > 0)
    {
        if ((player.x >= ladderXs[0]-1 && player.x <= ladderXs[0]+1 && player.floor == 1) ||
            (player.x >= ladderXs[1]-1 && player.x <= ladderXs[1]+1 && player.floor == 2) ||
            (player.x >= ladderXs[2]-1 && player.x <= ladderXs[2]+1)) player.floor--;
    }
}

static void attack(void)
{
    s16 i;
    if (player.cooldown) return;
    attackFlash = 7; player.cooldown = 16;
    for (i = 0; i < ENEMY_COUNT; i++)
        if (enemies[i].alive && enemies[i].floor == player.floor)
        {
            s16 delta = enemies[i].x - player.x;
            if ((!facingLeft && delta >= 0 && delta <= 3) ||
                (facingLeft && delta <= 0 && delta >= -3))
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
            e->moveTimer = 9; e->x += e->direction;
            if (e->x < 2) { e->x = 2; e->direction = 1; }
            if (e->x > SCREEN_COLS - 3) { e->x = SCREEN_COLS - 3; e->direction = -1; }
        }
        if (!player.invulnerable && e->floor == player.floor &&
            e->x - player.x <= 1 && e->x - player.x >= -1)
        {
            if (lives) lives--;
            player.invulnerable = 90; player.x = 4; player.floor = 0;
            if (!lives) gameOver = TRUE;
        }
    }
}

int main(bool hardReset)
{
    u16 buttons, pressed;
    (void)hardReset;
    JOY_init();
    VDP_setScreenWidth320();
    VDP_setTextPlane(BG_A);
    initGraphics();
    resetGame();
    drawWorld();
    updateHud();

    while (TRUE)
    {
        buttons = JOY_readJoypad(JOY_1);
        pressed = buttons & (u16)~previousButtons;
        previousButtons = buttons;

        if (gameOver)
        {
            if (pressed & BUTTON_START)
            {
                resetGame();
                VDP_drawText("                         ", 9, 12);
                VDP_drawText("                         ", 9, 14);
                gameOverDrawn = FALSE;
                shownScore = 0xFFFF; shownLives = 0xFF;
            }
        }
        else
        {
            if (buttons & (BUTTON_LEFT | BUTTON_RIGHT))
            {
                if (!horizontalRepeat)
                {
                    movePlayer(buttons & (BUTTON_LEFT | BUTTON_RIGHT));
                    horizontalRepeat = 5;
                }
                else horizontalRepeat--;
            }
            else horizontalRepeat = 0;
            animationTick++;
            if (pressed & BUTTON_UP) { movePlayer(BUTTON_UP); animationTick = 0; }
            if (pressed & BUTTON_DOWN) { movePlayer(BUTTON_DOWN); animationTick = 0; }
            if (pressed & BUTTON_A) attack();
            updateEnemies();
            if (player.cooldown) player.cooldown--;
            if (player.invulnerable) player.invulnerable--;
            if (attackFlash) attackFlash--;

            if (!enemies[0].alive && !enemies[1].alive)
            {
                score += 500;
                enemies[0].alive = TRUE; enemies[0].x = 27; enemies[0].floor = 0; enemies[0].direction = -1; enemies[0].moveTimer = 0;
                enemies[1].alive = TRUE; enemies[1].x = 35; enemies[1].floor = 1; enemies[1].direction = -1; enemies[1].moveTimer = 0;
            }
        }

        if (gameOver && !gameOverDrawn)
        {
            VDP_drawText("GAME OVER", 16, 12);
            VDP_drawText("PRESS START TO TRY AGAIN", 9, 14);
            gameOverDrawn = TRUE;
        }
        updateHud();
        drawActors(buttons);
        SYS_doVBlankProcess();
    }
    return 0;
}
