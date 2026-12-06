#ifndef RULE_H
#define RULE_H

extern int board[20][10];
extern int blockType;
extern int blockRotation;
extern int blockX;
extern int blockY;
extern int tetrisOrder;
extern int point;
extern int highScore;
extern int forms[7][4][4][2];
extern int tetrisShapes[7];
extern int gameCheck;

void fisherYates();
void spawn();
int canPlace(int type, int rot, int px, int py);
void lock();
void moveLeft();
void moveRight();
void hardDrop();
void rotation();
int gameOverCheck();
void timeToMove();
void clearLine(int y);
void clearBoardArray(void);

#endif