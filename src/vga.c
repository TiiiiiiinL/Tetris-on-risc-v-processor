/*
putPixel() / getPixel(): routines used to write a pixel to the VGA or retrieve a pixel from the VGA buffer.
scroll(): a routine that changes from which line in the buffer the VGA starts drawing
(check lecture 6 for more details)
clearScreen(): a routine that sets the screen to black (=0)
drawSprite(): a routine that draws a sprite to the screen at some location
(what is a sprite? Check hereLinks to an external site.)
*/
extern void print_dec(unsigned int x);

#include <stdint.h>
#include <stdlib.h>
#include "scoreSprites.h"
#include "rule.h"
#include "vga.h"

// #include "altera_up_avalon_character_buffer.h"
//  Documentation talks about this on page 17 but i need the header file somehow

extern int point;
extern int highScore;

const int screenWidth = 320;
const int screenHeigth = 240;
const int bufferHeigth = 480;

const int tileSize = 8;

const int borderLength = tileSize * 10;
const int borderHeigth = tileSize * 20;
const int borderThickness = 2;
const int horizontalPadding = (screenWidth - borderLength) / 2;
const int verticalPadding = (screenHeigth - borderHeigth) / 2;

// add variables for background, border, tiles etc. colors

const int colorWhite = 255;
const int colorDarkGrey = 36;

volatile char *VGA = (volatile char *)0x08000000;
volatile int *VGACTRl = (volatile int *)0x04000100;

int sprite[4][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
int nextSprite[4][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};

// change name?
unsigned int y_ofs = 0;

// need a color maker
// 8 bits of color gives 256 colors including black and white
// https://en.wikipedia.org/wiki/List_of_monochrome_and_RGB_color_formats
// According to wikipedia a popular 8 bit way is 3 red 3 green 2 blue
// and is used for VGA built-in output of the Digilent Inc. NEXYS 2, NEXYS 3 and BASYS2 FPGA boards

uint8_t colorMapper(int r, int g, int b)
{
    uint8_t color = 0b00000000;
    if (r >= 0 && r <= 7 && g >= 0 && g <= 7 && b >= 0 && b <= 3)
    {
        r = r << 5;
        g = g << 2;
        color = r + g + b;
        return color;
    }
    return 0;
}

void putPixel(int x, int y, uint8_t color)
{
    // Check that x and y are not too big
    if (x < screenWidth && y < bufferHeigth)
    {
        VGA[y * screenWidth + x] = color;
    }
}

// kolla return typ
int getPixel(int x, int y)
{
    return VGA[y * screenWidth + x];
}

void scroll()
{
    return;
}

void clearBuffer()
{
    for (int i = 0; i < screenWidth; i++)
    {
        for (int j = 0; j < bufferHeigth; j++)
        {
            putPixel(i, j, 0);
        }
    }
}

void drawRect(int x0, int y0, int width, int heigth, uint8_t color)
{
    for (int i = x0; i < x0 + width; i++)
    {
        for (int j = y0; j < y0 + heigth; j++)
        {
            putPixel(i, j, color);
        }
    }
}

void drawBorder(int yOffset)
{
    // horizontal
    drawRect(horizontalPadding, verticalPadding - borderThickness + yOffset, borderLength, borderThickness, 255);
    drawRect(horizontalPadding, verticalPadding + borderHeigth + yOffset, borderLength, borderThickness, 255);

    // vertical
    drawRect(horizontalPadding - borderThickness, verticalPadding - borderThickness + yOffset, borderThickness, borderHeigth + 4, 255);
    drawRect(horizontalPadding + borderLength, verticalPadding - borderThickness + yOffset, borderThickness, borderHeigth + 4, 255);
}

void drawTileOnGame(int horizontalTile, int verticalTile, int tileColor)
{
    int x = (horizontalTile * tileSize) + horizontalPadding;
    int y = (verticalTile * tileSize) + verticalPadding;

    // refactor color code
    switch (tileColor)
    {
    case 0:
        // inner square
        drawRect(x + 1, y + 1, tileSize - 2, tileSize - 2, 0xf6);
        // highlight
        putPixel(x + 1, y + 1, 255);
        putPixel(x + 2, y + 2, 255);
        putPixel(x + 2, y + 3, 255);
        putPixel(x + 3, y + 2, 255);
        // horizontal border
        drawRect(x, y, tileSize, 1, colorDarkGrey);
        drawRect(x, y + tileSize - 1, tileSize, 1, colorDarkGrey);
        // vertical border
        drawRect(x, y, 1, tileSize, colorDarkGrey);
        drawRect(x + tileSize - 1, y, 1, tileSize, colorDarkGrey);
        break;
    case 1:
        // inner square
        drawRect(x + 1, y + 1, tileSize - 2, tileSize - 2, 0xf4);
        // highligth
        putPixel(x + 1, y + 1, 255);
        putPixel(x + 2, y + 2, 255);
        putPixel(x + 2, y + 3, 255);
        putPixel(x + 3, y + 2, 255);
        // horizontal border
        drawRect(x, y, tileSize, 1, colorDarkGrey);
        drawRect(x, y + tileSize - 1, tileSize, 1, colorDarkGrey);
        // vertical border
        drawRect(x, y, 1, tileSize, colorDarkGrey);
        drawRect(x + tileSize - 1, y, 1, tileSize, colorDarkGrey);
        break;
    case 2:
        // inner square
        drawRect(x + 1, y + 1, tileSize - 2, tileSize - 2, 0x9e);
        // inner edge
        drawRect(x + 1, y + 1, tileSize - 2, 1, 0x72);
        drawRect(x + 1, y + tileSize - 2, tileSize - 2, 1, 0x72);
        drawRect(x + 1, y + 1, 1, tileSize - 2, 0x72);
        drawRect(x + tileSize - 2, y + 1, 1, tileSize - 2, 0x72);
        // horizontal border
        drawRect(x, y, tileSize, 1, colorDarkGrey);
        drawRect(x, y + tileSize - 1, tileSize, 1, colorDarkGrey);
        // vertical border
        drawRect(x, y, 1, tileSize, colorDarkGrey);
        drawRect(x + tileSize - 1, y, 1, tileSize, colorDarkGrey);
        // highligth
        putPixel(x + 1, y + 1, 255);
        break;
    default:
        break;
    }
}

void clearTileOnGame(int horizontalTile, int verticalTile)
{
    int x = (horizontalTile * tileSize) + horizontalPadding;
    int y = (verticalTile * tileSize) + verticalPadding;
    drawRect(x, y, tileSize, tileSize, 0);
}

// fix color
void drawPlacedArray(int yOffset)
{
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (board[i][j] == 1)
            {
                drawTileOnGame(j, i + (30 * yOffset), 1);
            }
        }
    }
}

void clearPlacedArray(int yOffset)
{
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            clearTileOnGame(j, i + (30 * yOffset));
        }
    }
}

void drawSprite(int x0, int y0, int sprite[4][4], uint8_t color)
{

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (sprite[i][j] > 0)
            {
                drawTileOnGame(i + x0, j + y0, color % 3);
            }
        }
    }
}

void drawScoreText(int x0, int y0, int sprite[24][8], int yOffset)
{
    // this does not check edgecollision yet
    for (int i = 0; i < 24; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (sprite[i][j] > 0)
            {
                putPixel(i + x0, j + y0 + (240 * yOffset), 255);
            }
        }
    }
}

// this should be refactored but i need to finish for now
void drawScoreValue(int singlePoint, int xOffset, int yOffset)
{
    // clear first
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 0);
            putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 0);
        }
    }

    switch (singlePoint)
    {
    case 0:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (zero[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    case 1:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (one[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    case 2:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (two[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    case 3:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (three[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    case 4:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (four[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    case 5:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (five[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    case 6:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (six[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    case 7:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (seven[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    case 8:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (eigth[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    case 9:
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (nine[i][j] > 0)
                {
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                    putPixel(i + 32 + (5 * xOffset), j + 1 + (yOffset), 255);
                }
            }
        }
        break;
    default:
        break;
    }
}

void drawHiScore(int x0, int y0, int sprite[33][8], int yOffset)
{
    // this does not check edgecollision yet
    for (int i = 0; i < 33; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (sprite[i][j] > 0)
            {
                putPixel(i + x0, j + y0 + (240 * yOffset), 255);
            }
        }
    }

    int onesPlace = highScore % 10;
    int tensPlace = (highScore / 10) % 10;
    int hundredsPlace = (highScore / 100) % 10;
    drawScoreValue(hundredsPlace, 1, 10);
    drawScoreValue(tensPlace, 2, 10);
    drawScoreValue(onesPlace, 3, 10);
    drawScoreValue(hundredsPlace, 1, 250);
    drawScoreValue(tensPlace, 2, 250);
    drawScoreValue(onesPlace, 3, 250);
}

void drawPressBtn()
{
    
}

void clearSprite(int x0, int y0, int sprite[4][4])
{
    // this does not check edgecollision yet
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (sprite[i][j] > 0)
            {
                clearTileOnGame(i + x0, j + y0);
            }
        }
    }
}

// take in the current bag and show index to show?
void drawQueue(int sprite[4][4], int yOffset)
{
    drawRect(horizontalPadding + borderLength + 10, screenHeigth / 2 - 20 + (yOffset * 240), 44, 2, colorWhite);
    drawRect(horizontalPadding + borderLength + 10, screenHeigth / 2 + 22 + (yOffset * 240), 44, 2, colorWhite);

    drawRect(horizontalPadding + borderLength + 10, screenHeigth / 2 - 20 + (yOffset * 240), 2, 44, colorWhite);
    drawRect(horizontalPadding + borderLength + 52, screenHeigth / 2 - 20 + (yOffset * 240), 2, 44, colorWhite);

    // split funciton
    drawSprite(12, 8 + (yOffset * 30), sprite, 0xe9);
}

void clearQueue(int yOffset)
{
    drawRect(horizontalPadding + borderLength + 12, (screenHeigth / 2) - 18 + (yOffset * 240), 40, 40, 0);
}

void drawHold()
{
    return;
}

// wrtie to the backbuffer control to swap the fram being shown.
void renderFrame()
{
    *(VGACTRl + 1) = (unsigned int)(VGA + (y_ofs * 240) * 320);
    *(VGACTRl) = 0;
    if (y_ofs == 0)
    {
        y_ofs = 1;
    }
    else
    {
        y_ofs = 0;
    }
}

void coordsToSprite()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            sprite[i][j] = 0;
        }
    }
    for (int i = 0; i < 4; i++)
    {
        int x = forms[blockType][blockRotation][i][0];
        int y = forms[blockType][blockRotation][i][1];
        sprite[x][y] = 1;
    }
}

void coordsToNextSprite()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            nextSprite[i][j] = 0;
        }
    }

    for (int i = 0; i < 4; i++)
    {
        int x = forms[tetrisShapes[tetrisOrder]][0][i][0];
        int y = forms[tetrisShapes[tetrisOrder]][0][i][1];
        nextSprite[x][y] = 1;
    }
}

int jonasX = 20;
int jonasY = 80;
void picJonas()
{
    putPixel(jonasX + 8, jonasY, 2);
    drawRect(jonasX + 8, jonasY, 10, 10, 2);
}

void drawRow(int y)
{
    for (int i = 0; i < 10; i++)
    {
        drawTileOnGame(i, y, 2);
        drawTileOnGame(i, y + 30, 2);
    }
    for (volatile int i = 0; i < 1000000; i++)
    {
        asm volatile("nop");
    }
}

void animatedLoss()
{
    clearQueue(0);
    clearQueue(1);
    for (int i = 19; i >= 0; i--)
    {
        drawRow(i);
    }

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            clearTileOnGame(2 + i, 9 + j);
        }
    }

    drawScoreText(140, 116, score, 0);

    int onesPlace = point % 10;
    int tensPlace = (point / 10) % 10;
    int hundredsPlace = (point / 100) % 10;
    drawScoreValue(hundredsPlace, 27, 115);
    drawScoreValue(tensPlace, 28, 115);
    drawScoreValue(onesPlace, 29, 115);

    for (int i = 0; i < 10; i++)
    {
        renderFrame();
        for (volatile int i = 0; i < 5000000; i++)
        {
            asm volatile("nop");
        }
    }
}