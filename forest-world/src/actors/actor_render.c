#include <genesis.h>
#include "forest_world.h"

/* Sprite presentation only: actor state and gameplay remain in main for now. */
void drawActors(const Player *player, const Enemy *enemies, u16 buttons, u8 facingLeft, u8 attackFlash, u8 animationTick)
{
    u16 frame = 0;
    const s16 floorRows[FLOOR_COUNT] = { FLOOR_0, FLOOR_1, FLOOR_2 };
    s16 px = player->pixelX - 16;
    s16 py = (floorRows[player->floor] - 1) * 8 - 24;
    u16 count = 0;
    u8 walking = (buttons & (BUTTON_LEFT | BUTTON_RIGHT)) && animationTick;
    s16 i;

    if (attackFlash) frame = 3;
    else if (buttons & (BUTTON_UP | BUTTON_DOWN)) frame = 2;
    else if (walking)
    {
        /* Two authored run poses are paced to the actual 2px/frame movement.
           A one-pixel body lift on the passing phase softens the old rigid stride. */
        u8 gait = animationTick & 15;
        frame = (gait < 8) ? 0 : 1;
        if ((gait & 7) >= 4) py--;
    }

    VDP_clearSprites();
    if (px > -32 && px < 320 && py > -32 && py < 224 &&
        (!player->invulnerable || (player->hitFlash ? ((player->hitFlash & 2) == 0) : ((player->invulnerable & 4) == 0))))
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

