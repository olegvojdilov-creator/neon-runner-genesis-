#include <genesis.h>
#include "forest_world.h"

void drawActors(const Player *player, const Enemy *enemies, u16 buttons, u8 facingLeft, u8 attackFlash, u8 animationTick)
{
    u16 frame = 0;
    const s16 floorRows[FLOOR_COUNT] = { FLOOR_0, FLOOR_1, FLOOR_2 };
    s16 px = player->pixelX - 16;
    s16 py = (floorRows[player->floor] - 1) * 8 - 24;
    u16 count = 0;
    u8 walking = (buttons & (BUTTON_LEFT | BUTTON_RIGHT)) && animationTick;
    s16 i;

    /* Six locomotion poses: 0-2 are the core stride, 3-5 add
       alternate leg phases for a fuller running cycle. */
    if (attackFlash) frame = 7;
    else if (buttons & (BUTTON_UP | BUTTON_DOWN)) frame = 6;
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
        ex = enemies[i].x * 8 - 4;
        ey = (floorRows[enemies[i].floor] - 1) * 8 - 8;
        VDP_setSprite(count++, ex, ey, SPRITE_SIZE(2, 2),
            TILE_ATTR_FULL(PAL1, TRUE, FALSE, enemies[i].direction > 0, ENEMY_GFX_BASE));
    }
    VDP_updateSprites(count, DMA);
}
