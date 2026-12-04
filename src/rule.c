#include <stdio.h>
#include <stdlib.h>
#include "vga.h"
/*
TODO:
Blocks //
Rotation
CanPlace //kolla om den inuti board / på botten / träffa nåt
Lock
CheckFuLLRows
ClearLines
ShuffleBag
...

*/

int board[20][10];
// startpunkt för piece centrum börjar i (0,5)
//(y,x)
int blockType;
int blockRotation;
int blockX;
int blockY;
int tetrisOrder = 0;
int point = 0;

int forms[7][4][4][2] = { // blockType, blockrotation(moturs), blocktile, block coordinate
                         {// 0, O
                          {{0, 0}, {1, 0}, {0, 1}, {1, 1}},
                          {{0, 0}, {1, 0}, {0, 1}, {1, 1}},
                          {{0, 0}, {1, 0}, {0, 1}, {1, 1}},
                          {{0, 0}, {1, 0}, {0, 1}, {1, 1}}},
                         {// 1, I
                          {{0, 1}, {1, 1}, {2, 1}, {3, 1}},
                          {{2, 0}, {2, 1}, {2, 2}, {2, 3}},
                          {{0, 2}, {1, 2}, {2, 2}, {3, 2}},
                          {{1, 0}, {1, 1}, {1, 2}, {1, 3}}},
                         {// 2, S
                          {{1, 0}, {2, 0}, {0, 1}, {1, 1}},
                          {{1, 0}, {1, 1}, {2, 1}, {2, 2}},
                          {{1, 1}, {2, 1}, {0, 2}, {1, 2}},
                          {{0, 0}, {0, 1}, {1, 1}, {1, 2}}},
                         {// Z
                          {{0, 0}, {1, 0}, {1, 1}, {2, 1}},
                          {{2, 0}, {1, 1}, {2, 1}, {1, 2}},
                          {{0, 1}, {1, 1}, {1, 2}, {2, 2}},
                          {{1, 0}, {0, 1}, {1, 1}, {0, 2}}},
                         {// J
                          {{2, 0}, {0, 1}, {1, 1}, {2, 1}},
                          {{1, 0}, {1, 1}, {1, 2}, {2, 2}},
                          {{0, 1}, {1, 1}, {2, 1}, {0, 2}},
                          {{0, 0}, {1, 0}, {1, 1}, {1, 2}}},
                         {// L
                          {{0, 0}, {0, 1}, {1, 1}, {2, 1}},
                          {{1, 0}, {2, 0}, {1, 1}, {1, 2}},
                          {{0, 1}, {1, 1}, {2, 1}, {2, 2}},
                          {{1, 0}, {1, 1}, {0, 2}, {1, 2}}},
                         {// 7, T
                          {{1, 0}, {0, 1}, {1, 1}, {2, 1}},
                          {{1, 0}, {1, 1}, {2, 1}, {1, 2}},
                          {{0, 1}, {1, 1}, {2, 1}, {1, 2}},
                          {{1, 0}, {0, 1}, {1, 1}, {1, 2}}}};

int tetrisShapes[7] = {1, 2, 3, 4, 5, 6, 7}; // se nedan för nummer motsvarar
/*
void fisherYates(int tetrisShapes[])
{
    // bestämmer vilken ordning block landa
    // landa alla en gång och sen igen när vi är klar
    for (int i = 6; i > 0; i--)
    {
        // int min = 0;
        // int max = i;
        //  int x = rand() % (max - min + 1) + min;

        int temp = tetrisShapes[i];
        tetrisShapes[i] = tetrisShapes[x];
        tetrisShapes[x] = temp;
    }
}

void spawn()
{
    // anropas efter vi starta spelet och efter den tidigare block har landats
    // kolla vilken form, beroende på form kolla i forms och ta den med rotation 0
    if (tetrisOrder == 7)
    {
        fisherYates(tetrisShapes);
        tetrisOrder = 0;
    }

    if (tetrisOrder < 7)
    {
        blockType = tetrisShapes[tetrisOrder];
        blockRotation = 0;
        blockX = 4;
        blockY = 0;
        tetrisOrder++;
        // på nåt sätt vill vi koppla det här med forms[][][][]
        // ksk ba liksom basera på block X och Y och sedan plasera alla andra beroende på det
        // om den lika med 0, något lika med forms[0][0][k][] och för k går genom alla 4 och plussa på (0,4)på x och y lägga de???
    }
}
*/
int canPlace(int type, int rot, int px, int py)
{
    // ta in vilka värde för att kolla canPlace innan vi kör in riktiga värde
    int check = 1;

    for (int i = 0; i < 4; i++)
    {
        int x = forms[type - 1][rot][i][0] + px;
        int y = forms[type - 1][rot][i][1] + py;

        if (x > 9 || x < 0 || y > 19 || y < 0 || board[y][x] != 0)
        {
            check = 0; // om ngn av de e false så e det false
            return check;
        }
    }
    return check;
}

void lock()
{
    // det här ska kopplas med canPlace på nåt sätt
    // en block ska lock om block inte kan flyttas ner mer
    if (canPlace(blockType, blockRotation, blockX, blockY + 1) == 0)
    {
        int canLand = 0;

        for (int i = 0; i < 4; i++)
        {
            int y = forms[blockType - 1][blockRotation][i][1] + blockY;
            int x = forms[blockType - 1][blockRotation][i][0] + blockX;

            if (board[y + 1][x] != 0 || y == 19)
            {                // den kan inte placeras i luften
                canLand = 1; // rework eller att den landa på golvet
            }
        }

        for (int i = 0; i < 4; i++)
        {
            int y = forms[blockType - 1][blockRotation][i][1] + blockY;
            int x = forms[blockType - 1][blockRotation][i][0] + blockX;

            if (canLand == 1)
            {                    // den kan inte placeras i luften
                board[y][x] = 1; // behöver vi olika siffror? fråga jonas
            }
        }
    }
}

void moveLeft()
{
    if (canPlace(blockType, blockRotation, blockX - 1, blockY) == 1)
    {
        blockX--;
    }
}

void moveRight()
{
    if (canPlace(blockType, blockRotation, blockX + 1, blockY) == 1)
    {
        blockX++;
    }
}

void rotationEgdeCheck(int rot)
{
    // kolla om vi e på höger sidan eller vänster
    // kolla om vi har ngt block som e utanför gränsen
    for (int i = 0; i < 4; i++)
    {
        int x = forms[blockType][rot][i][0] + blockX;
        // jag tro lowk att vi inte kommer gå öer gränser på höger sidan
        if (x > 9)
        {
            blockX--;
            rotationEgdeCheck(rot);
        }
    }
}

void rotation()
{
    int rot = blockRotation;
    if (rot == 3)
    {
        rot = 0;
    }
    else
    {
        rot++;
    }
    rotationEgdeCheck(rot);

    // här placeras rotation check för att vi ska kolla om vi ska ändra X och Y
    if (canPlace(blockType, rot, blockX, blockY) == 1)
    {
        blockRotation = rot;
    }
}

void hardDrop()
{
    // för alla 4 blockpart
    // om y+1 canPlace så flytta ner en steg tills den inte canPlace och placera på den förra
    // hmmmmmmmmmm
    if (canPlace(blockType, blockRotation, blockX, blockY + 1) == 1)
    {
        blockY++;
        hardDrop();
    }
    else
    {
        lock();
    }
}

void clearLine(int y)
{ // inputta lägsta randen som ha landat typ
    // vi bechöver bara checka största Y värde blockY uppåt till mindre.
    // om en rad full ( inte finns board[a][b] =0)
    // då... flytta hela board[y-1][] till y.
    // gör så med alla rader och sätt rad[0][x] till alla nollor

    // kallas varje gång efter placerat en ruta
    int fullLine = 1;
    for (int x = 0; x < 10; x++)
    {
        if (board[y][x] == 0)
        { // om det nån gång finns en värde som är 0, då inte full
            fullLine = 0;
        }
    }

    if (fullLine == 1)
    {
        for (int i = y; i > 0; i--)
        {
            for (int j = 0; j < 10; j++)
            {
                board[i][j] = board[i - 1][j]; // en for loop
            }
        }
        for (int k = 0; k < 10; k++)
        {
            board[0][k] = 0;
        }
        point = point + 1;

        int onesPlace = point % 10;

        drawScoreValue(onesPlace, 0);
        if (point > 9)
        {
            int tensPlace = (point / 10) % 10;
            drawScoreValue(tensPlace, 0);
        }
        if (point > 99)
        {
            int hundredsPlace = (point / 100) % 10;
            drawScoreValue(hundredsPlace, 0);
        }
        clearLine(y);
    }
}

void timeToMove()
{
    blockY++;
    lock(); // kolla om den behöver låsas
}

int gameOverCheck()
{
    int gameCheck = 1;

    if (board[0][4] != 0 && board[0][5] != 0)
    {                  // skulle vara bättre om det gick typ try(spawn)??
        gameCheck = 0; // gameOver
        point = 0;
    }

    return gameCheck;
}
