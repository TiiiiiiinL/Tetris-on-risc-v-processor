#ifndef VGA_H
#define VGA_H
#include <stdint.h>

// jonas
extern int sprite[4][4];
// zixuan
extern int nextSprite[4][4];
// jonas
extern unsigned int y_ofs;

// jonas
uint8_t colorMapper(int r, int g, int b);
void putPixel(int x, int y, uint8_t color);
int getPixel(int x, int y);
void scroll(void);
void clearBuffer(void);
void drawRect(int x0, int y0, int width, int heigth, uint8_t color);
void drawBorder(int yOffset);
void drawTileOnGame(int horizontalTile, int verticaltile, int tileColor);
void drawPlacedArray(int yOffset);
void clearPlacedArray(int yOffset);
void drawQueue(int sprite[4][4], int yOffset);
void drawScoreText(int x0, int y0, int sprite[24][8], int yOffset);
void drawScoreValue(int singlePoint, int xOfsset, int yOffset);
void drawHiScore(int x0, int y0, int sprite[33][8], int yOffset);
void clearQueue(int yOffset);
void drawSprite(int x0, int y0, int sprite[4][4], uint8_t color);
void clearSprite(int x0, int y0, int sprite[4][4]);
void renderFrame(void);
// zixuan
void coordsToSprite(void);
void coordsToNextSprite();
// jonas
void animatedLoss();

#endif