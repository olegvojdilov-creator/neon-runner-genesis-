#include <genesis.h>

/*
 * NEON RUNNER — first playable prototype
 * Target: Sega Mega Drive / Genesis
 * SDK: SGDK
 *
 * This milestone uses the text plane so the gameplay loop can be tested
 * before custom sprite and tile resources are introduced.
 */

#define SCREEN_COLS 40
#define FLOOR_ROW   24
#define PLAYER_ROW  22
#define PLAYER_MIN  1
#define PLAYER_MAX  37

#define ENEMY_START 32

typedef struct
{
    s16 x;
    s16 y;
    s16 vy;
    bool grounded;
} Player;

typedef struct
{
    s16 x;
    s16 y;
    bool active;
} Shot;

static Player player;
static Shot shot;
static s16 enemyX;
static s16 enemyDirection;
static u16 score;
static u16 lives;
static bool gameOver;

static void drawNumber(u16 value, u16 x, u16 y)
{
    char text[8];
    uintToStr(value, text, 1);
    VDP_drawText(text, x, y);
}

static void drawScene(void)
{
    char line[SCREEN_COLS + 1];
    u16 i;

    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);

    VDP_drawText("NEON RUNNER", 14, 1);
    VDP_drawText("MOVE: LEFT/RIGHT  JUMP: UP/A  FIRE: B/C", 1, 3);
    VDP_drawText("SCORE:", 2, 5);
    drawNumber(score, 9, 5);
    VDP_drawText("LIVES:", 29, 5);
    drawNumber(lives, 36, 5);

    for (i = 0; i < SCREEN_COLS; i++)
        line[i] = '=';
    line[SCREEN_COLS] = 0;
    VDP_drawText(line, 0, FLOOR_ROW);

    VDP_drawText("P", player.x, player.y);
    VDP_drawText("X", enemyX, FLOOR_ROW - 1);

    if (shot.active)
        VDP_drawText("-", shot.x, shot.y);

    if (gameOver)
    {
        VDP_drawText("GAME OVER", 16, 12);
        VDP_drawText("PRESS START TO PLAY AGAIN", 8, 14);
    }
}

static void resetGame(void)
{
    player.x = 4;
    player.y = PLAYER_ROW;
    player.vy = 0;
    player.grounded = TRUE;

    shot.x = -1;
    shot.y = 0;
    shot.active = FALSE;

    enemyX = ENEMY_START;
    enemyDirection = -1;
    score = 0;
    lives = 3;
    gameOver = FALSE;
}

static void fireShot(void)
{
    if (!shot.active)
    {
        shot.active = TRUE;
        shot.x = player.x + 1;
        shot.y = player.y;
    }
}

static void updatePlayer(u16 joy)
{
    if ((joy & BUTTON_LEFT) && player.x > PLAYER_MIN)
        player.x--;

    if ((joy & BUTTON_RIGHT) && player.x < PLAYER_MAX)
        player.x++;

    if ((joy & (BUTTON_UP | BUTTON_A)) && player.grounded)
    {
        player.vy = -3;
        player.grounded = FALSE;
    }

    if (!player.grounded)
    {
        player.y += player.vy;
        player.vy++;

        if (player.y >= PLAYER_ROW)
        {
            player.y = PLAYER_ROW;
            player.vy = 0;
            player.grounded = TRUE;
        }

        if (player.y < 8)
        {
            player.y = 8;
            player.vy = 1;
        }
    }

    if (joy & (BUTTON_B | BUTTON_C))
        fireShot();
}

static void updateShot(void)
{
    if (!shot.active)
        return;

    shot.x += 2;

    if (shot.x >= SCREEN_COLS - 1)
    {
        shot.active = FALSE;
        return;
    }

    /* Use a small hit window so moving targets are not skipped between frames. */
    if (shot.y >= FLOOR_ROW - 2 &&
        shot.x >= enemyX - 2 && shot.x <= enemyX + 2)
    {
        shot.active = FALSE;
        enemyX = ENEMY_START;
        score += 100;
    }
}

static void updateEnemy(void)
{
    enemyX += enemyDirection;

    if (enemyX <= 2)
        enemyDirection = 1;
    else if (enemyX >= SCREEN_COLS - 3)
        enemyDirection = -1;

    if (player.x == enemyX && player.y >= FLOOR_ROW - 2)
    {
        if (lives > 0)
            lives--;

        if (lives == 0)
            gameOver = TRUE;
        else
        {
            player.x = 4;
            player.y = PLAYER_ROW;
            player.vy = 0;
            player.grounded = TRUE;
        }
    }
}

int main(bool hardReset)
{
    u16 joy;

    (void) hardReset;

    /* Keep SGDK's default 320-pixel mode: the HUD uses 40 text columns. */
    VDP_setTextPlane(BG_A);
    VDP_setTextPalette(PAL0);
    VDP_setBackgroundColor(0);

    JOY_init();
    resetGame();

    while (TRUE)
    {
        joy = JOY_readJoypad(JOY_1);

        if (gameOver)
        {
            if (joy & BUTTON_START)
                resetGame();
        }
        else
        {
            updatePlayer(joy);
            updateShot();
            updateEnemy();
        }

        drawScene();
        SYS_doVBlankProcess();
    }

    return 0;
}
