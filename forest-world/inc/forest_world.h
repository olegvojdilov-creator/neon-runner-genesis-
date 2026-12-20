#ifndef FOREST_WORLD_H
#define FOREST_WORLD_H

#include <genesis.h>

#define SCREEN_COLS 40
#define SCREEN_ROWS 28
#define FLOOR_COUNT 3
#define ENEMY_COUNT 2
#define GFX_BASE TILE_USER_INDEX
#define TIGER_GFX_BASE (GFX_BASE + 32)
#define TIGER_FRAME_COUNT 8
#define ENEMY_GFX_BASE (TIGER_GFX_BASE + (TIGER_FRAME_COUNT * 16))
#define FLOOR_0 22
#define FLOOR_1 15
#define FLOOR_2 8

enum { T_SKY, T_CLOUD, T_LEAF, T_TRUNK, T_GRASS, T_SOIL, T_LADDER,
       T_ENEMY, T_ORB, T_GLOW, T_STONE, T_STAR,
       T_SKY_SHADE, T_LEAF_SHADE, T_TRUNK_SHADE, T_GRASS_ALT, T_SOIL_ALT, T_LADDER_SHADE, T_ROOT, T_MOSS,
       T_COUNT };

typedef struct { s16 x; s16 pixelX; s16 pixelY; s16 floor; s16 targetFloor; u8 climbing; u8 cooldown; u8 invulnerable; s8 knockback; u8 hitFlash; } Player;
typedef struct {
    s16 x;
    s16 floor;
    s16 pixelY;
    s16 targetFloor;
    u8 climbing;
    s8 direction;
    s8 patrolDirection;
    u8 alive;
    u8 moveTimer;
    u8 hp;
    u8 hurtTimer;
    s8 knockback;
    u8 attackWindup;
    u8 attackCooldown;
} Enemy;

void drawActors(const Player *player, const Enemy *enemies, u16 buttons, u8 facingLeft, u8 attackFlash, u8 animationTick);
void initGraphics(void);
void drawWorld(void);

#endif
