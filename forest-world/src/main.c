#include <genesis.h>
#include "forest_world.h"

/* FOREST WORLD — gameplay orchestration, SGDK 2.11 */

static Player player;
static Enemy enemies[ENEMY_COUNT];
static u32 score;
static u8 lives;
static u8 gameOver, attackFlash, facingLeft, animationTick;
static u16 previousButtons;
static u32 shownScore = 0xFFFFFFFFUL;
static u8 shownLives = 0xFF;
static u8 gameOverDrawn = FALSE;
static const s16 ladderXs[3] = { 8, 20, 32 };

static void resetEnemy(Enemy *e, s16 x, s16 floor, s8 direction)
{
    e->x = x;
    e->floor = floor;
    e->pixelY = (floor == 0 ? FLOOR_0 : (floor == 1 ? FLOOR_1 : FLOOR_2)) * 8 - 24;
    e->targetFloor = floor;
    e->climbing = FALSE;
    e->direction = direction;
    e->patrolDirection = direction;
    e->alive = TRUE;
    e->moveTimer = 0;
    e->hp = 2;
    e->hurtTimer = 0;
    e->knockback = 0;
    e->attackWindup = 0;
    e->attackCooldown = 0;
}

static void resetGame(void)
{
    player.x = 4; player.pixelX = 32; player.floor = 0; player.targetFloor = 0;
    player.pixelY = (FLOOR_0 - 1) * 8 - 24; player.climbing = FALSE; player.cooldown = 0; player.invulnerable = 0; player.knockback = 0; player.hitFlash = 0;
    resetEnemy(&enemies[0], 27, 0, -1);
    resetEnemy(&enemies[1], 35, 1, -1);
    score = 0; lives = 3; gameOver = FALSE; attackFlash = 0; facingLeft = FALSE; animationTick = 0;
    previousButtons = 0; gameOverDrawn = FALSE;
}

static void updateHud(void)
{
    char buf[11];
    if (shownScore != score)
    {
        uintToStr(score, buf, 1);
        VDP_drawText("          ", 30, 0);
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
    s16 i;
    if (player.climbing) return;
    if (player.x < 1) player.x = 1;
    if (player.x > SCREEN_COLS - 2) player.x = SCREEN_COLS - 2;

    for (i = 0; i < 3; i++)
    {
        s16 dx = player.x - ladderXs[i];
        if (dx < -1 || dx > 1) continue;
        if ((buttons & BUTTON_UP) && player.floor < FLOOR_COUNT - 1 &&
            (i == 2 || (i == 0 && player.floor == 0) || (i == 1 && player.floor == 1)))
        {
            /* Center the 32px tiger on the ladder before vertical travel.
               The coarse tile-column test alone allowed a 2px-step approach
               to start climbing up to 12px off-center. */
            player.pixelX = ladderXs[i] * 8;
            player.x = ladderXs[i];
            player.targetFloor = player.floor + 1;
            player.climbing = TRUE;
            break;
        }
        if ((buttons & BUTTON_DOWN) && player.floor > 0 &&
            (i == 2 || (i == 0 && player.floor == 1) || (i == 1 && player.floor == 2)))
        {
            /* Use the same exact ladder center when descending. */
            player.pixelX = ladderXs[i] * 8;
            player.x = ladderXs[i];
            player.targetFloor = player.floor - 1;
            player.climbing = TRUE;
            break;
        }
    }
    if (buttons & BUTTON_LEFT) facingLeft = TRUE;
    if (buttons & BUTTON_RIGHT) facingLeft = FALSE;
}

static void updateClimb(void)
{
    const s16 floorRows[FLOOR_COUNT] = { FLOOR_0, FLOOR_1, FLOOR_2 };
    s16 targetY;
    if (!player.climbing) return;
    targetY = (floorRows[player.targetFloor] - 1) * 8 - 24;
    if (player.pixelY < targetY)
    {
        player.pixelY += 2;
        if (player.pixelY > targetY) player.pixelY = targetY;
    }
    else if (player.pixelY > targetY)
    {
        player.pixelY -= 2;
        if (player.pixelY < targetY) player.pixelY = targetY;
    }
    if (player.pixelY == targetY)
    {
        player.floor = player.targetFloor;
        player.climbing = FALSE;
    }
}

/* A kick damages rather than instantly deleting a beetle.
   Two clean hits defeat it; the first hit gives visible knockback time. */
static void attack(void)
{
    s16 i;
    if (player.cooldown) return;
    attackFlash = 7;
    player.cooldown = 18;

    for (i = 0; i < ENEMY_COUNT; i++)
    {
        Enemy *e = &enemies[i];
        s16 delta;
        if (!e->alive || e->floor != player.floor || e->hurtTimer) continue;
        delta = e->x - player.x;
        if ((!facingLeft && delta >= 0 && delta <= 3) ||
            (facingLeft && delta <= 0 && delta >= -3))
        {
            if (e->hp) e->hp--;
            e->hurtTimer = 14;
            /* Push the beetle away from the tiger's facing direction. */
            e->knockback = facingLeft ? -1 : 1;
            /* A successful kick interrupts a beetle's pending attack. */
            e->attackWindup = 0;
            e->attackCooldown = 20;
            e->moveTimer = 0;
            score += 50;
            if (!e->hp)
            {
                e->alive = FALSE;
                score += 100;
            }
        }
    }
}

static void updateEnemies(void)
{
    s16 i;
    for (i = 0; i < ENEMY_COUNT; i++)
    {
        Enemy *e = &enemies[i];
        s16 gap;
        if (!e->alive) continue;

        if (e->attackCooldown) e->attackCooldown--;

        /* Enemies climb ladders in visible 2-pixel steps instead of
           teleporting between decks when they reach a ladder column. */
        if (e->climbing)
        {
            s16 targetY = (e->targetFloor == 0 ? FLOOR_0 :
                           (e->targetFloor == 1 ? FLOOR_1 : FLOOR_2)) * 8 - 24;
            if (e->pixelY < targetY)
            {
                e->pixelY += 2;
                if (e->pixelY > targetY) e->pixelY = targetY;
            }
            else if (e->pixelY > targetY)
            {
                e->pixelY -= 2;
                if (e->pixelY < targetY) e->pixelY = targetY;
            }
            if (e->pixelY == targetY)
            {
                e->floor = e->targetFloor;
                e->climbing = FALSE;
                e->moveTimer = 4;
            }
            continue;
        }

        /* A committed attack has a readable wind-up and can be dodged. */
        if (e->attackWindup)
        {
            gap = e->x - player.x;
            if (player.climbing || e->floor != player.floor || gap > 1 || gap < -1)
            {
                e->attackWindup = 0;
                e->attackCooldown = 10;
            }
            else
            {
                e->attackWindup--;
                if (!e->attackWindup && !player.invulnerable)
                {
                    if (lives) lives--;
                    player.invulnerable = 90;
                    player.knockback = (gap < 0) ? 1 : -1;
                    player.hitFlash = 12;
                    e->attackCooldown = 55;
                    if (!lives) gameOver = TRUE;
                }
                continue;
            }
        }

        if (e->hurtTimer)
        {
            e->hurtTimer--;
            if (!e->moveTimer)
            {
                e->x += e->knockback;
                e->moveTimer = 2;
                if (e->x < 2) e->x = 2;
                if (e->x > SCREEN_COLS - 3) e->x = SCREEN_COLS - 3;
            }
            else e->moveTimer--;
        }
        else if (e->moveTimer) e->moveTimer--;
        else
        {
            s16 distance = player.x - e->x;
            s16 alertRange = (i == 0) ? 8 : 5;

            /* Hunter beetle can change floors through a ladder. */
            if (i == 0 && e->floor != player.floor)
            {
                s16 ladderA, ladderB, targetLadder;
                s16 da, db;
                if (e->floor == 0) { ladderA = 8; ladderB = 32; }
                else if (e->floor == 1)
                {
                    if (player.floor > e->floor) { ladderA = 20; ladderB = 32; }
                    else { ladderA = 8; ladderB = 32; }
                }
                else { ladderA = 20; ladderB = 32; }

                da = e->x - ladderA; if (da < 0) da = -da;
                db = e->x - ladderB; if (db < 0) db = -db;
                targetLadder = (da <= db) ? ladderA : ladderB;

                if (e->x < targetLadder) e->direction = 1;
                else if (e->x > targetLadder) e->direction = -1;
                else
                {
                    e->targetFloor = (player.floor > e->floor) ? e->floor + 1 : e->floor - 1;
                    e->climbing = TRUE;
                    e->direction = 0;
                    e->moveTimer = 0;
                }
                if (!e->climbing) e->moveTimer = 7;
            }
            else if (e->floor == player.floor && distance >= -alertRange &&
                     distance <= alertRange && distance != 0)
            {
                e->direction = (distance > 0) ? 1 : -1;
                e->moveTimer = (i == 0) ? 5 : 3;
            }
            else
            {
                /* Both beetles return to their own patrol heading when
                   the player leaves their pursuit zone. */
                e->direction = e->patrolDirection;
                e->moveTimer = (i == 0) ? 9 : 13;
            }

            if (i != 0 || e->floor == player.floor)
            {
                e->x += e->direction;
                if (e->x < 2)
                {
                    e->x = 2;
                    e->direction = 1;
                    e->patrolDirection = 1;
                }
                if (e->x > SCREEN_COLS - 3)
                {
                    e->x = SCREEN_COLS - 3;
                    e->direction = -1;
                    e->patrolDirection = -1;
                }
            }
            else if (e->x != 8 && e->x != 20 && e->x != 32)
            {
                e->x += e->direction;
                if (e->x < 2) e->x = 2;
                if (e->x > SCREEN_COLS - 3) e->x = SCREEN_COLS - 3;
            }
        }

        /* Contact starts a telegraphed attack instead of dealing instant damage. */
        gap = e->x - player.x;
        if (!e->hurtTimer && !player.invulnerable && !e->attackCooldown &&
            !player.climbing && e->floor == player.floor && gap <= 1 && gap >= -1)
        {
            e->attackWindup = 14;
            e->direction = (gap < 0) ? 1 : -1;
            e->moveTimer = 0;
        }
    }
}

static void initInput(void)
{
    /* Avoid the full peripheral auto-detection path during startup.
       Configure port 1 as a standard TH-controlled pad and let SGDK's
       six-button reader gracefully fall back to a three-button pad. */
    vu8 *portControl = (vu8 *)0xA10009;
    vu8 *portData = (vu8 *)0xA10003;

    *portControl = 0x40;
    *portData = 0x40;
    JOY_setSupport(PORT_1, JOY_SUPPORT_6BTN);
}

int main(bool hardReset)
{
    u16 buttons, pressed;
    (void)hardReset;
    initInput();
    VDP_setScreenWidth320();
    VDP_setTextPlane(BG_A);
    initGraphics();
    resetGame();
    drawWorld();
    updateHud();

    while (TRUE)
    {
        JOY_update();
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
                shownScore = 0xFFFFFFFFUL; shownLives = 0xFF;
            }
        }
        else
        {
            /* Brief hit-stun prevents input from fighting the knockback. */
            if (player.invulnerable <= 72)
            {
                if (!player.climbing)
                {
                if (buttons & (BUTTON_LEFT | BUTTON_RIGHT))
                {
                    s16 oldPixelX = player.pixelX;
                    s16 step;
                    /* Left has priority if both directions are held. Keep
                       facing and movement direction tied to the same choice. */
                    if (buttons & BUTTON_LEFT)
                    {
                        step = -2;
                        facingLeft = TRUE;
                    }
                    else
                    {
                        step = 2;
                        facingLeft = FALSE;
                    }
                    player.pixelX += step;
                    if (player.pixelX < 8) player.pixelX = 8;
                    if (player.pixelX > (SCREEN_COLS - 2) * 8) player.pixelX = (SCREEN_COLS - 2) * 8;
                    player.x = (player.pixelX + 4) >> 3;
                    if (player.pixelX != oldPixelX)
                    {
                        /* Keep a non-zero 1..18 phase while moving. This avoids
                           the u8 wrap-to-zero frame that briefly forced idle. */
                        animationTick++;
                        if (animationTick > 18) animationTick = 1;
                    }
                    else animationTick = 0;
                }
                else animationTick = 0;
                if (pressed & BUTTON_UP) { movePlayer(BUTTON_UP); animationTick = 0; }
                if (pressed & BUTTON_DOWN) { movePlayer(BUTTON_DOWN); animationTick = 0; }
                if (pressed & BUTTON_A) attack();
                }
            }
            else
            {
                animationTick = 0;
            }

            updateClimb();
            updateEnemies();
            if (player.knockback && player.invulnerable > 72)
            {
                player.pixelX += (player.knockback * 2);
                if (player.pixelX < 8) player.pixelX = 8;
                if (player.pixelX > (SCREEN_COLS - 2) * 8) player.pixelX = (SCREEN_COLS - 2) * 8;
                player.x = (player.pixelX + 4) >> 3;
            }
            if (player.hitFlash) player.hitFlash--;
            if (player.cooldown) player.cooldown--;
            if (player.invulnerable) player.invulnerable--;
            else player.knockback = 0;
            if (attackFlash) attackFlash--;

            if (!enemies[0].alive && !enemies[1].alive)
            {
                score += 500;
                resetEnemy(&enemies[0], 27, 0, -1);
                resetEnemy(&enemies[1], 35, 1, -1);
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
