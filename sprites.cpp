#include "raylib.h"

#define MAX_INPUTS 64
#define MOTION_WINDOW 0.6f
#define SPRITE_SIZE 8

#ifndef CHAR_NOLAN_DEFINED
#define CHAR_NOLAN_DEFINED
enum {
    CHAR_NOLAN = 0,
    CHAR_JACKY,
    CHAR_PHOENIX,
    CHAR_THUNDERCONTROLLER
};
#endif

static const unsigned char NOLAN_GRID[SPRITE_SIZE][SPRITE_SIZE] = {
    { 0, 0, 1, 1, 1, 1, 0, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 2, 3, 2, 2, 3, 2, 0 },
    { 0, 2, 2, 2, 2, 2, 2, 0 },
    { 1, 2, 2, 3, 3, 2, 2, 1 },
    { 0, 2, 2, 2, 2, 2, 2, 0 },
    { 0, 2, 0, 0, 0, 0, 2, 0 },
    { 1, 1, 0, 0, 0, 0, 1, 1 }
};

static const unsigned char JACKY_GRID[SPRITE_SIZE][SPRITE_SIZE] = {
    { 0, 0, 1, 1, 1, 1, 0, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 2, 3, 2, 2, 3, 2, 0 },
    { 0, 2, 2, 2, 2, 2, 2, 0 },
    { 1, 2, 2, 3, 3, 2, 2, 1 },
    { 0, 2, 2, 2, 2, 2, 2, 0 },
    { 0, 2, 0, 0, 0, 0, 2, 0 }
};

void DrawMultiColorOutlined8x8(const unsigned char grid[SPRITE_SIZE][SPRITE_SIZE],
                               int x, int y, int scale,
                               Color color1, Color color2, Color color3,
                               Color outlineColor)
{
    const int offsets[4][2] = {
        { -1,  0 }, { 1,  0 }, { 0, -1 }, { 0,  1 }
    };

    for (int o = 0; o < 4; o++)
    {
        int ox = offsets[o][0] * scale;
        int oy = offsets[o][1] * scale;

        for (int row = 0; row < SPRITE_SIZE; row++)
        {
            for (int col = 0; col < SPRITE_SIZE; col++)
            {
                if (grid[row][col] != 0)
                {
                    DrawRectangle(x + ox + col * scale,
                                  y + oy + row * scale,
                                  scale, scale, outlineColor);
                }
            }
        }
    }

    for (int row = 0; row < SPRITE_SIZE; row++)
    {
        for (int col = 0; col < SPRITE_SIZE; col++)
        {
            unsigned char code = grid[row][col];
            Color pixelColor;

            if (code == 1)      pixelColor = color1;
            else if (code == 2) pixelColor = color2;
            else if (code == 3) pixelColor = color3;
            else continue;

            DrawRectangle(x + col * scale,
                          y + row * scale,
                          scale, scale, pixelColor);
        }
    }
}

void NS(int x, int y, int scale, Color color1, Color color2, Color color3, Color outlineColor)
{
    DrawMultiColorOutlined8x8(NOLAN_GRID, x, y, scale, color1, color2, color3, outlineColor);
}

void JS(int x, int y, int scale, Color color1, Color color2, Color color3, Color outlineColor)
{
    DrawMultiColorOutlined8x8(JACKY_GRID, x, y, scale, color1, color2, color3, outlineColor);
}

// Fist of Fury (Nolan & Jacky)
void FOF(int player, float motionTimer, int *energy, int *targetHealth)
{
    if ((player == CHAR_NOLAN || player == CHAR_JACKY) &&
        motionTimer <= MOTION_WINDOW &&
        *energy >= 100)
    {
        *energy -= 100;
        *targetHealth -= 25;
        if (*targetHealth < 0) *targetHealth = 0;
    }
}

// Iron Fist of Fury (Nolan only)
void IFOF(int player, float motionTimer, int *energy, int *targetHealth)
{
    if (player == CHAR_NOLAN &&
        motionTimer <= MOTION_WINDOW &&
        *energy >= 150)
    {
        *energy -= 150;
        *targetHealth -= 40;
        if (*targetHealth < 0) *targetHealth = 0;
    }
}

void RecordDirectionalInput(int *inputs, int *inputCount, float *motionTimer, int key)
{
    if (IsKeyPressed(key))
    {
        if (*inputCount == 0 && key == KEY_LEFT)
        {
            *motionTimer = 0.0f;
        }

        if (*inputCount < MAX_INPUTS)
        {
            inputs[(*inputCount)++] = key;
        }
        else
        {
            for (int i = 0; i < MAX_INPUTS - 1; i++)
            {
                inputs[i] = inputs[i + 1];
            }
            inputs[MAX_INPUTS - 1] = key;
        }
    }
}