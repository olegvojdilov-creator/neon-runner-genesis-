#include <genesis.h>

/*
 * FOREST KILLER — movement prototype
 * Hero: DRIVER, the cartoon tiger
 * Target: Sega Mega Drive / Genesis
 * SDK: SGDK
 *
 * This milestone uses text characters as temporary placeholders.
 * It tests acceleration, momentum, jumping and a spring launcher before
 * custom sprite and tile resources are added.
 */

#define SCREEN_COLS 40
#define FLOOR_ROW   24
#define PLAYER_ROW  22
#define PLAYER_MIN  1
#define PLAYER_MAX  37
#define ENEMY_START 32
#define SPRING_X    20

/* Horizontal position and velocity use 1/8 character-cell units. */
#define MOVE_ACCEL  1
#define MAX_SPEED   12
#define FRICTION    1

#define GRAVITY       1
#define JUMP_VELOCITY (-5)
#define SPRING_VELOCITY (-8)

typedef struct
{
    s16 x;
    s16 vx;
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

static s16 playerColumn(void)
{
    return player.x >> 3;
}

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
    s16 px = playerColumn();

    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);

    VDP_drawText("FOREST KILLER", 13, 1);
    VDP_drawText("DRIVER: LEFT/RIGHT  JUMP: UP/A  ATTACK: B/C", 0, 3);
    VDP_drawText("SCORE:", 2, 5);
    drawNumber(score, 9, 5);
    VDP_drawText("LIVES:", 29, 5);
    drawNumber(lives, 36, 5);

    for (i = 0; i < SCREEN_COLS; i++)
        line[i] = '=';
    line[SCREEN_COLS] = 0;
    VDP_drawText(line, 0, FLOOR_ROW);

    /* Temporary markers: D = DRIVER, ^ = spring, X = enemy. */
    VDP_drawText("^", SPRING_X, FLOOR_ROW - 1);
    VDP_drawText("D", px, player.y);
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
    player.x = 4 * 8;
    player.vx = 0;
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
        shot.x = playerColumn() + 1;
        shot.y = player.y;
    }
}

static void updateHorizontal(u16 joy)
{
    if (joy & BUTTON_LEFT)
    {
        player.vx -= MOVE_ACCEL;
        if (player.vx < -MAX_SPEED)
            player.vx = -MAX_SPEED;
    }
    else if (joy & BUTTON_RIGHT)
    {
        player.vx += MOVE_ACCEL;
        if (player.vx > MAX_SPEED)
            player.vx = MAX_SPEED;
    }
    else
    {
        /* Friction gradually removes momentum when no direction is held. */
        if (player.vx > 0)
        {
            player.vx -= FRICTION;
            if (player.vx < 0)
                player.vx = 0;
        }
        else if (player.vx < 0)
        {
            player.vx += FRICTION;
            if (player.vx > 0)
                player.vx = 0;
        }
    }

    player.x += player.vx;

    if (player.x < PLAYER_MIN * 8)
    {
        player.x = PLAYER_MIN * 8;
        player.vx = 0;
    }
    else if (player.x > PLAYER_MAX * 8)
    {
        player.x = PLAYER_MAX * 8;
        player.vx = 0;
    }
}

static void updateVertical(u16 joy)
{
    bool jumpPressed = (joy & (BUTTON_UP | BUTTON_A)) != 0;

    if (player.grounded && jumpPressed)
    {
        player.vy = JUMP_VELOCITY;
        player.grounded = FALSE;
    }

    if (!player.grounded)
    {
        player.y += player.vy;
        player.vy += GRAVITY;

        if (player.y >= PLAYER_ROW)
        {
            player.y = PLAYER_ROW;
            player.vy = 0;
            player.grounded = TRUE;

            /* Landing on the spring launches DRIVER high into the air. */
            if (playerColumn() == SPRING_X)
            {
                player.vy = SPRING_VELOCITY;
                player.grounded = FALSE;
            }
        }
    }

    /* A grounded player standing on the spring is launched immediately. */
    if (player.grounded && playerColumn() == SPRING_X)
    {
        player.vy = SPRING_VELOCITY;
        player.grounded = FALSE;
    }

    /* Keep the prototype playfield bounded vertically. */
    if (player.y < 7)
    {
        player.y = 7;
        if (player.vy < 0)
            player.vy = 0;
    }
}

static void updatePlayer(u16 joy)
{
    updateHorizontal(joy);
    updateVertical(joy);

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

    if (shot.y >= FLOOR_ROW - 2 &&
        shot.x >= enemyX - 2 && shot.x <= enemyX + 2)
    {
        shot.active = FALSE;
        enemyX = ENEMY_START;
        score += 100;
    }
}

static void damagePlayer(void)
{
    if (lives > 0)
        lives--;

    if (lives == 0)
        gameOver = TRUE;
    else
    {
        player.x = 4 * 8;
        player.vx = 0;
        player.y = PLAYER_ROW;
        player.vy = 0;
        player.grounded = TRUE;
    }
}

static void updateEnemy(void)
{
    s16 px = playerColumn();

    enemyX += enemyDirection;

    if (enemyX <= 2)
        enemyDirection = 1;
    else if (enemyX >= SCREEN_COLS - 3)
        enemyDirection = -1;

    if (px == enemyX && player.y >= FLOOR_ROW - 2)
        damagePlayer();
}

int main(bool hardReset)
{
    u16 joy;

    (void) hardReset;

    /* Keep SGDK's default 320-pixel mode; the HUD uses 40 text columns. */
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
