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

    /* Frame 0 is the planted idle stance, not the first running pose. */
    if (attackFlash) frame = 7;
    else if (buttons & (BUTTON_UP | BUTTON_DOWN)) frame = 6;
    else if (walking)
    {
        /* Five distinct run poses: contact, passing, lift, contact, passing. */
        frame = 1 + ((animationTick >> 1) % 5);
        /* A restrained one-pixel body bounce follows the airborne phases. */
        if (frame == 2 || frame == 5) py--;
        else if (frame == 3) py++;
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
