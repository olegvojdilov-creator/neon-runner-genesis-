#include <genesis.h>

/*
 * FOREST KILLER — core gameplay prototype
 * Hero: FOREST, the cartoon tiger
 * Target: Sega Mega Drive / Genesis (SGDK)
 *
 * Text characters are temporary placeholders. This prototype exercises
 * momentum, jumping, a spring launcher, collectible energy orbs and a
 * close-range spin attack and a speed-gated Tiger Kick before the sprite/tilemap production pass.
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
#define FALL_LIMIT     (PLAYER_ROW + 6)
#define CHECKPOINT_X   60
#define GATE_X         116

#define MOVE_ACCEL  1
#define MAX_SPEED   12
#define FRICTION    1

#define GRAVITY          1
#define JUMP_VELOCITY   (-5)
#define SPRING_VELOCITY (-8)

#define ORB_COUNT       12
#define TV_COUNT        8
#define SPIN_DURATION  12
#define SPIN_RANGE      2
#define KICK_DURATION   8
#define KICK_MIN_SPEED  6
#define KICK_SUPER_SPEED 10
#define KICK_RANGE      3

typedef struct
{
    s16 x;       /* Horizontal position in 1/8 character-cell units. */
    s16 vx;
    s16 y;
    s16 vy;
    bool grounded;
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

static const s16 orbPositions[ORB_COUNT] = {8, 11, 14, 25, 28, 35, 46, 49, 52, 72, 76, 91};
static bool orbActive[ORB_COUNT];
static const s16 tvPositions[TV_COUNT] = {6, 16, 27, 35, 48, 63, 82, 104};
static bool tvActive[TV_COUNT];
static u16 tvsBroken;
static bool checkpointActive;
static s16 checkpointX;

static void damagePlayer(void);

static bool isOverGap(s16 worldColumn)
{
    return worldColumn >= GAP_START && worldColumn <= GAP_END;
}

static s16 playerColumn(void)
{
    return player.x >> 3;
}

static s16 cameraColumn(void)
{
    s16 camera = playerColumn() - CAMERA_LEAD;
    if (camera < 0) camera = 0;
    if (camera > LEVEL_END - SCREEN_COLS) camera = LEVEL_END - SCREEN_COLS;
    return camera;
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
    s16 camera = cameraColumn();
    s16 screenX;

    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);

    VDP_drawText("FOREST KILLER", 13, 1);
    VDP_drawText("MOVE: LEFT/RIGHT  JUMP: UP/A  SPIN: B/C", 0, 3);
    VDP_drawText("TIGER KICK: DOWN+B WHILE RUNNING FAST", 2, 4);
    VDP_drawText("SCORE:", 1, 5);
    drawNumber(score, 8, 5);
    VDP_drawText("ORBS:", 17, 5);
    drawNumber(orbCount, 23, 5);
    VDP_drawText("LIVES:", 29, 5);
    drawNumber(lives, 36, 5);
    VDP_drawText("TV:", 1, 6);
    drawNumber(tvsBroken, 5, 6);
    VDP_drawText(checkpointActive ? "CP: ON" : "CP: --", 12, 6);
    VDP_drawText("PAD:", 25, 6);
    drawNumber(currentJoy, 30, 6);

    /* Temporary diagnostics: world tile and horizontal speed.
       VX is displayed with an offset of MAX_SPEED to avoid signed formatting. */
    VDP_drawText("X:", 1, 7);
    drawNumber(playerColumn(), 4, 7);
    VDP_drawText("VX+12:", 12, 7);
    drawNumber(player.vx + MAX_SPEED, 19, 7);

    for (i = 0; i < SCREEN_COLS; i++)
    {
        s16 worldX = camera + i;
        line[i] = isOverGap(worldX) ? ' ' : '=';
    }
    line[SCREEN_COLS] = 0;
    VDP_drawText(line, 0, FLOOR_ROW);

    /* First raised platform: world-space span, camera-relative rendering. */
    screenX = PLATFORM_START - camera;
    if (screenX < SCREEN_COLS && screenX + (PLATFORM_END - PLATFORM_START) >= 0)
    {
        s16 start = (screenX < 0) ? 0 : screenX;
        s16 end = screenX + (PLATFORM_END - PLATFORM_START);
        if (end >= SCREEN_COLS) end = SCREEN_COLS - 1;
        for (i = 0; i < SCREEN_COLS; i++)
            line[i] = ' ';
        for (i = start; i <= end; i++)
            line[i] = '#';
        line[SCREEN_COLS] = 0;
        VDP_drawText(line, 0, PLATFORM_ROW);
    }

    VDP_drawText("^", SPRING_X - camera, FLOOR_ROW - 1);
    VDP_drawText(checkpointActive ? "[C]" : " C ", CHECKPOINT_X - camera, FLOOR_ROW - 1);

    screenX = GATE_X - camera;
    if (screenX >= 1 && screenX <= SCREEN_COLS - 3)
    {
        VDP_drawText("|||", screenX, FLOOR_ROW - 1);
        VDP_drawText("GATE", screenX - 1, FLOOR_ROW - 2);
    }

    for (i = 0; i < TV_COUNT; i++)
    {
        if (tvActive[i])
        {
            screenX = tvPositions[i] - camera;
            if (screenX >= 0 && screenX < SCREEN_COLS - 2)
                VDP_drawText("[Z]", screenX, FLOOR_ROW - 1);
        }
    }

    for (i = 0; i < ORB_COUNT; i++)
    {
        if (orbActive[i])
        {
            screenX = orbPositions[i] - camera;
            if (screenX >= 0 && screenX < SCREEN_COLS)
                VDP_drawText("*", screenX, FLOOR_ROW - 1);
        }
    }

    screenX = px - camera;
    VDP_drawText(kickActive ? (kickSuper ? "!" : ">") : (spinActive ? "@" : "F"), screenX, player.y);
    if (kickActive)
        VDP_drawText(kickSuper ? "SUPER TIGER KICK!" : "TIGER KICK!", 12, 8);
    screenX = enemyX - camera;
    if (screenX >= 0 && screenX < SCREEN_COLS)
        VDP_drawText("X", screenX, FLOOR_ROW - 1);

    if (gameOver)
    {
        VDP_drawText("GAME OVER", 16, 12);
        VDP_drawText("PRESS START TO PLAY AGAIN", 8, 14);
    }
    else if (stageClear)
    {
        VDP_drawText("DEEP GREEN FOREST", 11, 10);
        VDP_drawText("LEVEL CLEAR!", 14, 12);
        VDP_drawText("FOREST REACHED THE GATE", 8, 14);
        VDP_drawText("PRESS START TO PLAY AGAIN", 8, 16);
    }
}

static void resetGame(void)
{
    u16 i;

    checkpointActive = FALSE;
    checkpointX = 4;

    player.x = checkpointX * 8;
    player.vx = 0;
    player.y = PLAYER_ROW;
    player.vy = 0;
    player.grounded = TRUE;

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

    for (i = 0; i < ORB_COUNT; i++)
        orbActive[i] = TRUE;

    tvsBroken = 0;
    for (i = 0; i < TV_COUNT; i++)
        tvActive[i] = TRUE;

}

static void updateHorizontal(u16 joy)
{
    /* A committed Tiger Kick locks horizontal steering until impact/recovery. */
    if (kickActive)
    {
        player.x += player.vx;
        if (player.x < PLAYER_MIN * 8) player.x = PLAYER_MIN * 8;
        if (player.x > LEVEL_END * 8) player.x = LEVEL_END * 8;
        return;
    }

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
    else if (!kickActive)
    {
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
        if (player.vx < 0)
            player.vx = 0;
    }
    else if (player.x > LEVEL_END * 8)
    {
        player.x = LEVEL_END * 8;
        if (player.vx > 0)
            player.vx = 0;
    }
}

static void updateVertical(u16 joy)
{
    s16 previousY = player.y;
    s16 px = playerColumn();
    bool jumpPressed = (joy & (BUTTON_UP | BUTTON_A)) != 0;
    bool jumpWasHeld = (previousJoy & (BUTTON_UP | BUTTON_A)) != 0;
    bool overGap = isOverGap(px);

    /* Leaving the raised platform edge starts a fall toward the ground below. */
    if (player.grounded && player.y == PLATFORM_ROW &&
        (px < PLATFORM_START || px > PLATFORM_END))
    {
        player.grounded = FALSE;
        player.vy = 0;
    }

    /* Leaving solid ground starts a fall; there is no invisible floor in the pit. */
    if (player.grounded && overGap)
    {
        player.grounded = FALSE;
        player.vy = 0;
    }

    /* Jump is edge-triggered: holding the button cannot auto-hop on landing. */
    if (player.grounded && jumpPressed && !jumpWasHeld)
    {
        player.vy = JUMP_VELOCITY;
        player.grounded = FALSE;
    }

    if (!player.grounded)
    {
        player.y += player.vy;
        player.vy += GRAVITY;

        /* Land on the raised platform only while descending through its top. */
        if (player.vy > 0 && previousY < PLATFORM_ROW &&
            player.y >= PLATFORM_ROW && px >= PLATFORM_START && px <= PLATFORM_END)
        {
            player.y = PLATFORM_ROW;
            player.vy = 0;
            player.grounded = TRUE;
        }
        /* Solid ground exists only outside the gap. */
        else if (!overGap && player.y >= PLAYER_ROW)
        {
            player.y = PLAYER_ROW;
            player.vy = 0;
            player.grounded = TRUE;
        }
        else if (overGap && player.y > FALL_LIMIT)
        {
            damagePlayer();
            return;
        }
    }

    /* Use a one-cell trigger window so high horizontal speed cannot skip it. */
    if (player.grounded)
    {
        s16 springDistance = playerColumn() - SPRING_X;
        if (springDistance < 0)
            springDistance = -springDistance;

        if (springDistance <= 1)
        {
            player.vy = SPRING_VELOCITY;
            player.grounded = FALSE;
        }
    }

    if (player.y < 7)
    {
        player.y = 7;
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
    s16 speed = player.vx;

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
        else if (speed < MAX_SPEED - 2)
            player.vx = kickDirection * (MAX_SPEED - 2);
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
                player.vx = kickDirection * 2;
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
    s16 px = playerColumn();

    for (i = 0; i < ORB_COUNT; i++)
    {
        if (orbActive[i] && px >= orbPositions[i] - 1 &&
            px <= orbPositions[i] + 1 && player.y >= FLOOR_ROW - 3)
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
    s16 px = playerColumn();

    for (i = 0; i < TV_COUNT; i++)
    {
        s16 distance;

        if (!tvActive[i])
            continue;

        distance = px - tvPositions[i];
        if (distance < 0)
            distance = -distance;

        /*
         * Z TVs are breakable bonus monitors. A spin or committed Tiger Kick
         * breaks them at close range; a jump landing on one also counts.
         * This text prototype uses proximity; sprite collision comes later.
         */
        if ((spinActive || kickActive) && distance <= 2 &&
            player.y >= FLOOR_ROW - 4)
        {
            tvActive[i] = FALSE;
            tvsBroken++;
            score += 150;
            if (kickActive)
            {
                kickHit = TRUE;
                kickActive = FALSE;
                kickTimer = 0;
                player.vx = kickDirection * (kickSuper ? MAX_SPEED : MAX_SPEED - 2);
            }
        }
        else if (!player.grounded && player.vy > 0 &&
                 distance <= 1 && player.y >= PLAYER_ROW - 1)
        {
            tvActive[i] = FALSE;
            tvsBroken++;
            score += 150;
            player.vy = JUMP_VELOCITY;
        }
    }
}

static void damagePlayer(void)
{
    if (lives > 0)
        lives--;

    if (lives == 0)
    {
        gameOver = TRUE;
        return;
    }

    player.x = checkpointX * 8;
    player.vx = 0;
    player.y = PLAYER_ROW;
    player.vy = 0;
    player.grounded = TRUE;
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
    s16 px = playerColumn();
    s16 distance = px - enemyX;

    /* Move the patrol in measured steps, not one full tile every frame. */
    enemyMoveTimer++;
    if (enemyMoveTimer >= ENEMY_STEP_FRAMES)
    {
        enemyMoveTimer = 0;
        enemyX += enemyDirection;

        if (enemyX <= ENEMY_MIN)
            enemyDirection = 1;
        else if (enemyX >= ENEMY_MAX)
            enemyDirection = -1;
    }

    distance = px - enemyX;
    if (distance < 0)
        distance = -distance;

    if (kickActive && !kickHit && player.y >= FLOOR_ROW - 2 &&
        ((enemyX - px) * kickDirection) >= 0 &&
        distance <= KICK_RANGE)
    {
        kickHit = TRUE;
        kickActive = FALSE;
        kickTimer = 0;
        enemyX = ENEMY_START;
        enemyDirection = -1;
        score += kickSuper ? 400 : 200;
        /* Rebound on impact rewards a clean hit and preserves the run. */
        player.vx = kickDirection * (kickSuper ? MAX_SPEED : MAX_SPEED - 2);
    }
    else if (distance <= SPIN_RANGE && spinActive && player.y >= FLOOR_ROW - 4)
    {
        enemyX = ENEMY_START;
        enemyDirection = -1;
        score += 100;
    }
    else if (distance == 0 && player.y >= FLOOR_ROW - 2 && !kickActive)
    {
        damagePlayer();
    }
}

int main(bool hardReset)
{
    u16 joy;

    (void) hardReset;

    VDP_setTextPlane(BG_A);
    VDP_setTextPalette(PAL0);
    VDP_setBackgroundColor(0);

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
