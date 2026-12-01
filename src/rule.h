#ifndef RULE_H
#define RULE_H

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

#endif 