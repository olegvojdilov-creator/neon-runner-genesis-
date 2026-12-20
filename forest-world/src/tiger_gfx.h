#ifndef FOREST_WORLD_TIGER_GFX_H
#define FOREST_WORLD_TIGER_GFX_H

/* Tiger v4: six hand-shaped stride poses plus climb and kick, 32x32 4bpp tiles.
   Palette 0: 0 transparent, 6 orange, 7 charcoal, 8 cream, 9 nose,
   10 amber eye, 11 coat highlight. Frames 0-5 run, 6 climb, 7 kick. */
static u32 forestTigerAnimTiles[8 * 16 * 8];
static u8 tigerPixels[8][32][32];

static void tigerPut(u8 f, s16 x, s16 y, u8 c)
{
    if (x >= 0 && x < 32 && y >= 0 && y < 32) tigerPixels[f][y][x] = c;
}
static void tigerLine(u8 f, s16 x0, s16 y0, s16 x1, s16 y1, u8 c, u8 thick)
{
    s16 dx = (x1 > x0) ? x1 - x0 : x0 - x1;
    s16 sx = (x0 < x1) ? 1 : -1;
    s16 dy = (y1 > y0) ? y0 - y1 : y1 - y0;
    s16 sy = (y0 < y1) ? 1 : -1;
    s16 err = dx + dy;
    while (TRUE)
    {
        s16 ox, oy;
        for (oy = -(thick >> 1); oy <= (thick >> 1); oy++)
            for (ox = -(thick >> 1); ox <= (thick >> 1); ox++)
                tigerPut(f, x0 + ox, y0 + oy, c);
        if (x0 == x1 && y0 == y1) break;
        {
            s16 e2 = err << 1;
            if (e2 >= dy) { err += dy; x0 += sx; }
            if (e2 <= dx) { err += dx; y0 += sy; }
        }
    }
}
static void tigerEllipse(u8 f, s16 cx, s16 cy, s16 rx, s16 ry, u8 c)
{
    s16 x, y;
    for (y = -ry; y <= ry; y++)
        for (x = -rx; x <= rx; x++)
            if ((x*x*ry*ry + y*y*rx*rx) <= (rx*rx*ry*ry))
                tigerPut(f, cx+x, cy+y, c);
}
static void tigerLimb(u8 f, s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2)
{
    tigerLine(f,x0,y0,x1,y1,7,5); tigerLine(f,x0,y0,x1,y1,6,3);
    tigerLine(f,x1,y1,x2,y2,7,5); tigerLine(f,x1,y1,x2,y2,6,3);
    tigerEllipse(f,x2,y2,2,1,8);
}
static void tigerBuildFrame(u8 f)
{
    s16 bounce = (f==1 || f==2) ? -1 : (f==4 ? 1 : 0);
    s16 y = 19 + bounce;
    s16 phase = f % 6;
    if (f == 6)
    {
        /* Upright climbing pose with reaching forelegs and split hind paws. */
        tigerLine(f,10,22,5,19,7,4); tigerLine(f,10,22,5,19,6,2);
        tigerLine(f,5,19,4,14,7,4); tigerLine(f,5,19,4,14,6,2);
        tigerEllipse(f,16,18,7,10,7); tigerEllipse(f,16,18,6,9,6);
        tigerLimb(f,12,14,8,10,7,7); tigerLimb(f,20,14,24,10,26,8);
        tigerLimb(f,13,24,10,28,8,29); tigerLimb(f,19,24,22,27,24,29);
        tigerEllipse(f,22,8,6,6,7); tigerEllipse(f,22,8,5,5,6);
        /* Climbing pose keeps the same unmistakable tiger markings. */
        tigerLine(f,12,12,14,18,7,2); tigerLine(f,17,10,17,17,7,2);
        tigerLine(f,20,13,19,19,7,2);
        tigerLine(f,18,5,17,1,7,3); tigerLine(f,17,1,22,4,7,3);
        tigerLine(f,25,4,29,1,7,3); tigerLine(f,29,1,29,6,7,3);
        tigerLine(f,20,6,22,9,7,1); tigerLine(f,24,5,24,8,7,1);
        tigerEllipse(f,26,11,4,2,8); tigerPut(f,29,10,9);
        tigerPut(f,23,7,10); tigerPut(f,24,7,7);
        tigerPut(f,19,11,8); tigerPut(f,21,12,8);
        tigerLine(f,8,11,10,13,7,1); tigerLine(f,26,14,28,13,7,1);
    }
    else
    {
        /* The tail counter-swings through the stride; its dark bands stay
           attached to the orange tail rather than becoming floating pixels. */
        if (phase == 0 || phase == 1)
        {
            tigerLine(f,9,y,5,y-1,7,4); tigerLine(f,5,y-1,2,y-4,7,4);
            tigerLine(f,2,y-4,3,y-8,7,4); tigerPut(f,3,y-8,8);
        }
        else if (phase == 2 || phase == 3)
        {
            tigerLine(f,9,y,5,y-3,7,4); tigerLine(f,5,y-3,4,y-7,7,4);
            tigerLine(f,4,y-7,7,y-9,7,4); tigerPut(f,7,y-9,8);
        }
        else
        {
            tigerLine(f,9,y,6,y-1,7,4); tigerLine(f,6,y-1,5,y-5,7,4);
            tigerLine(f,5,y-5,2,y-7,7,4); tigerPut(f,2,y-7,8);
        }
        /* Six genuinely different contact, compression, flight and
           recovery poses. Forelegs and hindlegs exchange lead positions. */
        if (f == 7)
        {
            tigerLimb(f,11,22,9,26,7,29);
            tigerLimb(f,16,22,17,26,15,29);
            tigerLimb(f,21,21,27,19,30,18);
            tigerLimb(f,19,22,22,26,24,29);
        }
        else if (phase == 0) /* front reach / rear push-off */
        {
            tigerLimb(f,11,22,13,24,16,27);
            tigerLimb(f,15,22,18,24,21,27);
            tigerLimb(f,20,21,25,23,29,25);
            tigerLimb(f,19,22,15,25,11,28);
        }
        else if (phase == 1) /* compression under the body */
        {
            tigerLimb(f,11,22,10,25,12,28);
            tigerLimb(f,15,22,14,25,15,28);
            tigerLimb(f,20,21,19,24,17,27);
            tigerLimb(f,19,22,22,24,25,27);
        }
        else if (phase == 2) /* airborne extension */
        {
            tigerLimb(f,11,21,8,23,5,25);
            tigerLimb(f,15,21,12,23,9,25);
            tigerLimb(f,20,20,24,21,28,22);
            tigerLimb(f,19,21,23,23,27,25);
        }
        else if (phase == 3) /* forepaw landing */
        {
            tigerLimb(f,11,22,8,25,6,29);
            tigerLimb(f,15,22,13,25,12,29);
            tigerLimb(f,20,21,24,23,28,25);
            tigerLimb(f,19,22,18,26,17,29);
        }
        else if (phase == 4) /* weight transfer */
        {
            tigerLimb(f,11,22,13,25,15,28);
            tigerLimb(f,15,22,18,25,20,28);
            tigerLimb(f,20,21,17,24,14,27);
            tigerLimb(f,19,22,22,25,26,28);
        }
        else /* phase 5: rear push and stride reset */
        {
            tigerLimb(f,11,22,8,24,5,27);
            tigerLimb(f,15,22,12,25,9,28);
            tigerLimb(f,20,21,23,24,26,28);
            tigerLimb(f,19,22,22,24,25,26);
        }
        /* Broad torso, belly and unmistakable tiger stripes. */
        tigerEllipse(f,15,y,9,7,7); tigerEllipse(f,15,y,8,6,6);
        tigerEllipse(f,18,y+4,5,2,8);
        tigerLine(f,10,y-5,12,y+1,7,2);
        tigerLine(f,15,y-6,14,y+1,7,2);
        tigerLine(f,20,y-5,18,y+1,7,2);
        tigerLine(f,12,y-5,15,y-6,11,1);
        /* Large head, ears, cheeks and muzzle. */
        tigerEllipse(f,23,11+bounce,6,6,7);
        tigerEllipse(f,23,11+bounce,5,5,6);
        tigerLine(f,19,8+bounce,18,3+bounce,7,3);
        tigerLine(f,18,3+bounce,23,7+bounce,7,3);
        tigerLine(f,25,7+bounce,29,3+bounce,7,3);
        tigerLine(f,29,3+bounce,29,9+bounce,7,3);
        tigerPut(f,19,5+bounce,8); tigerPut(f,27,5+bounce,8);
        tigerLine(f,22,8+bounce,24,11+bounce,7,1);
        tigerLine(f,26,8+bounce,28,11+bounce,7,1);
        tigerEllipse(f,27,14+bounce,4,2,8);
        tigerPut(f,30,13+bounce,9);
        tigerPut(f,24,10+bounce,10); tigerPut(f,25,10+bounce,7);
        tigerPut(f,28,15+bounce,7); tigerPut(f,30,15+bounce,7);
        /* Brow, cheek and shoulder stripes make the face read as a tiger
           at native 32x32 resolution, not just an orange animal. */
        tigerLine(f,20,7+bounce,21,10+bounce,7,1);
        tigerLine(f,25,6+bounce,24,9+bounce,7,1);
        tigerLine(f,19,12+bounce,21,13+bounce,7,1);
        tigerLine(f,27,12+bounce,29,11+bounce,7,1);
        tigerLine(f,8,y-2,10,y+2,7,2);
        tigerLine(f,13,y-6,13,y-2,7,1);
        tigerLine(f,18,y-6,17,y-2,7,1);
        tigerPut(f,25,14+bounce,8);
        tigerPut(f,27,14+bounce,8);
        tigerLine(f,9,y-4,6,y-5,11,1);
    }
}
static void buildForestTigerFrames(void)
{
    u8 f;
    u16 tile, row;
    for (f=0; f<8; f++) tigerBuildFrame(f);
    for (f=0; f<8; f++)
        for (tile=0; tile<16; tile++)
            for (row=0; row<8; row++)
            {
                u16 tx = (tile & 3) * 8;
                u16 ty = (tile >> 2) * 8 + row;
                u32 packed = 0;
                u8 x;
                for (x=0; x<8; x++) packed = (packed << 4) | tigerPixels[f][ty][tx+x];
                forestTigerAnimTiles[f*128 + tile*8 + row] = packed;
            }
}
#endif
