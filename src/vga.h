#ifndef VGA_H
#define VGA_H

extern int sprite[4][4];
extern int nextSprite[4][4];


int colorMapper(int r, int g, int b);
void putPixel(int x, int y, int color);
int getPixel(int x, int y);
void scroll(void);
void clearBuffer(void);
void drawRect(int x0, int y0, int width, int heigth, int color);
void drawBorder(int yOffset);
void drawTileOnGame(int horizontalTile, int verticaltile, int tileColor);
void drawPlacedArray(int yOffset);
void clearPlacedArray(int yOffset);
void drawQueue(int sprite[4][4], int yOffset);
void drawScoreText(int x0, int y0, int sprite[24][8], int yOffset);
void drawScoreValue(int point, int xOfsset, int yOffset);
void clearQueue(int yOffset);
void drawSprite(int x0, int y0, int sprite[4][4], int color);
void clearSprite(int x0, int y0, int sprite[4][4]);
void renderFrame(void);
void coordsToSprite(void);
void coordsToNextSprite();
void animatedLoss(void);

#endif