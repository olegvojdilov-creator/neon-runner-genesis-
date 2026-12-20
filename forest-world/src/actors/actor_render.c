#include <genesis.h>
#include "forest_world.h"

void drawActors(const Player *player, const Enemy *enemies, u16 buttons, u8 facingLeft, u8 attackFlash, u8 animationTick)
{
    u16 frame = 0;
    const s16 floorRows[FLOOR_COUNT] = { FLOOR_0, FLOOR_1, FLOOR_2 };
    s16 px = player->pixelX - 16;
    s16 py = player->pixelY;
    u16 count = 0;
    u8 walking = (buttons & (BUTTON_LEFT | BUTTON_RIGHT)) && animationTick;
    s16 i;

    /* Six locomotion poses: 0-2 are the core stride, 3-5 add
       alternate leg phases for a fuller running cycle. */
    if (attackFlash) frame = 7;
    else if (player->climbing) frame = 6;
    else if (walking)
    {
        /* Six poses, each held for three movement ticks: a complete stride
           takes 18 movement ticks and avoids the old three-pose shuffle. */
        frame = ((animationTick - 1) / 3) % 6;
        /* Follow the stride with a six-step body arc: push-off, rise,
           airborne peak, descent, contact and recovery. */
        /* Keep the body arc compact so the paws remain readable:
           push-off, lift, peak, descent, contact, recovery. */
        if (frame == 1 || frame == 2) py--;
        else if (frame == 4) py++;
    }

    VDP_clearSprites();
    if (px > -32 && px < 320 && py > -32 && py < 224 &&
        (!player->invulnerable || (player->hitFlash ? ((player->hitFlash & 2) == 0) : ((player->invulnerable & 4) == 0))))
    {
        VDP_setSprite(count++, px, py, SPRITE_SIZE(4, 4),
            TILE_ATTR_FULL(PAL0, TRUE, FALSE, facingLeft, TIGER_GFX_BASE + frame * 16));
    }
    for (i = 0; i < ENEMY_COUNT; i++)
    {
        s16 ex, ey;
        if (!enemies[i].alive) continue;
        ex = enemies[i].x * 8 - 8;
        ey = enemies[i].pixelY;
        VDP_setSprite(count++, ex, ey, SPRITE_SIZE(3, 3),
            TILE_ATTR_FULL(PAL1, TRUE, FALSE, enemies[i].direction > 0, ENEMY_GFX_BASE));

        /* A visible wind-up marker lets the player read and dodge a beetle
           attack before contact. Reuse the existing 8x8 star tile: no new
           VRAM allocation and no extra graphics upload are required. */
        if (enemies[i].attackWindup)
        {
            s16 markerX = ex + 8;
            s16 markerY = ey - 8;
            if (markerY >= 0 && markerX >= 0 && markerX < 312)
                VDP_setSprite(count++, markerX, markerY, SPRITE_SIZE(1, 1),
                    TILE_ATTR_FULL(PAL0, TRUE, FALSE, FALSE, GFX_BASE + T_STAR));
        }
    }
    VDP_updateSprites(count, DMA);
}
