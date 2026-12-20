#include <genesis.h>
#include "forest_world.h"

/* FOREST WORLD — gameplay orchestration, SGDK 2.11 */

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

static void movePlayer(u16 buttons)
{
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
    if (buttons & BUTTON_LEFT) facingLeft = TRUE;
    if (buttons & BUTTON_RIGHT) facingLeft = FALSE;
    if (buttons & BUTTON_LEFT) player.x--;
    if (buttons & BUTTON_RIGHT) player.x++;
    if (player.x < 1) player.x = 1;
    if (player.x > SCREEN_COLS - 2) player.x = SCREEN_COLS - 2;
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
        drawActors(&player, enemies, buttons, facingLeft, attackFlash, animationTick);
        SYS_doVBlankProcess();
    }
    return 0;
}
