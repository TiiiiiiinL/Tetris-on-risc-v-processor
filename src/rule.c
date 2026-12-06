#include <stdio.h>
#include <stdlib.h>
#include "vga.h"
#include "rule.h"
#include "hardwareCounter.h"

extern volatile int *snapl;

//by zixuan
int board[20][10];
int blockType;
int blockRotation;
int blockX;
int blockY;
int tetrisOrder = 0;
int point = 0;
int highScore = 0;
int gameCheck = 1;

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
                         {// 6, T
                          {{1, 0}, {0, 1}, {1, 1}, {2, 1}},
                          {{1, 0}, {1, 1}, {2, 1}, {1, 2}},
                          {{0, 1}, {1, 1}, {2, 1}, {1, 2}},
                          {{1, 0}, {0, 1}, {1, 1}, {1, 2}}}};

int tetrisShapes[7] = {0, 1, 2, 3, 4, 5, 6}; // se ovan för nummer motsvarar

void fisherYates() //randomiza tetris hsape listan som används för att spawna
{
    for (int i = 6; i > 0; i--)
    {
        int min = 0;
        int max = i;

        *snapl = 1;
        int x = *snapl % (max - min + 1) + min;

        int temp = tetrisShapes[i];
        tetrisShapes[i] = tetrisShapes[x];
        tetrisShapes[x] = temp;
    }
}

void spawn()// anropas efter vi starta spelet och efter den tidigare block har landats
{
    blockType = tetrisShapes[tetrisOrder];
    blockRotation = 0;
    blockX = 4;
    blockY = 0;
    tetrisOrder++;
    if (tetrisOrder == 7)
    {
        fisherYates();
        tetrisOrder = 0;
    }
}

int canPlace(int type, int rot, int px, int py) // ta in vilka värde för att kolla canPlace innan vi kör in riktiga värde
{
    int check = 1;

    for (int i = 0; i < 4; i++)
    {
        int x = forms[type][rot][i][0] + px;
        int y = forms[type][rot][i][1] + py;

        if (x > 9 || x < 0 || y > 19 || y < 0 || board[y][x] != 0)
        {
            check = 0; // om ngn av de e false så e det false
            return check;
        }
    }
    return check;
}

void lock()    // en block ska lock om block inte kan flyttas ner mer
{
    int bottomLineNr = 0;

    if (canPlace(blockType, blockRotation, blockX, blockY + 1) == 0)
    {
        int canLand = 0;

        for (int i = 0; i < 4; i++)
        {
            int y = forms[blockType][blockRotation][i][1] + blockY;
            int x = forms[blockType][blockRotation][i][0] + blockX;

            if (y == 19 || board[y + 1][x] != 0)
            {                // den kan inte placeras i luften
                canLand = 1; 
            }
            if (bottomLineNr < y)
            {
                bottomLineNr = y;
            }
        }

        for (int i = 0; i < 4; i++)
        {
            int y = forms[blockType][blockRotation][i][1] + blockY;
            int x = forms[blockType][blockRotation][i][0] + blockX;

            if (canLand == 1)
            {                  
                board[y][x] = 1; //  kan byta till olyka siffror om vi vill ha olika för olika block
            }
        }
        clearLine(bottomLineNr - 3);
        clearLine(bottomLineNr - 2);
        clearLine(bottomLineNr - 1);
        clearLine(bottomLineNr); // uppifrån ner så kan man undvika problem som att 2rad full efter varandra men faller ner och d blir vårt att kontrollera
        bottomLineNr = 0;
        spawn();
        if (canPlace(blockType, blockRotation, blockX + 1, blockY) == 0)
        {
            gameCheck = 0;
            if (point > highScore)
            {
                highScore = point;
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

void rotationEgdeCheck(int rot)    // kolla om vi har ngt block som e utanför gränsen
{
    for (int i = 0; i < 4; i++)
    {
        int x = forms[blockType][rot][i][0] + blockX;
        // jag tro lowk att vi inte kommer gå öer gränser på höger sidan
        if (x > 9 && canPlace(blockType, blockRotation, blockX - 1, blockY) == 1)
        {
            blockX--;
            rotationEgdeCheck(rot);
        }
        else if (x < 0 && canPlace(blockType, blockRotation, blockX + 1, blockY) == 1)
        {
            blockX++;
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

    if (canPlace(blockType, rot, blockX, blockY) == 1)
    {
        blockRotation = rot;
    }
}

void hardDrop()    // om y+1 canPlace så flytta ner en steg tills den inte canPlace och placera på den förra
{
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

void clearLine(int y)// inputta randen som ha landat för att kolla om den behöver clearas
{ 
    if (y < 0 || y > 19)
    {
        return;
    }

    int fullLine = 1;

    if (y < 0 || y >= 20)
    {
        return;
    }

    for (int x = 0; x < 10; x++)
    {
        if (board[y][x] == 0)
        { // om det nån gång finns en värde som är 0, då inte full
            fullLine = 0;
        }
    }

    if (fullLine == 1)
    {
        clearPlacedArray(0);
        clearPlacedArray(1);

        for (int i = y; i > 0; i--)
        {
            for (int j = 0; j < 10; j++)
            {
                board[i][j] = board[i - 1][j];
            }
        }
        for (int k = 0; k < 10; k++)
        {
            board[0][k] = 0;
        }
        point = point + 5;

        int onesPlace = point % 10;
        int tensPlace = (point / 10) % 10;
        int hundredsPlace = (point / 100) % 10;
        drawScoreValue(hundredsPlace, 0, 0);   //jonas
        drawScoreValue(tensPlace, 1, 0);
        drawScoreValue(onesPlace, 2, 0);
        drawScoreValue(hundredsPlace, 0, 240);
        drawScoreValue(tensPlace, 1, 240);
        drawScoreValue(onesPlace, 2, 240);     //jonas end

        clearLine(y);
    }
}

void clearBoardArray()
{
    for (int i = 19; i >= 0; i--)
    {
        for (int j = 0; j < 10; j++)
        {
            board[i][j] = 0;
        }
    }
}

void timeToMove()
{
    if (canPlace(blockType, blockRotation, blockX, blockY + 1) == 1)
    {
        blockY++;
    }
    else
    {
        lock();
    } 
}

int gameOverCheck()
{ // en restart funktion
    return gameCheck;
}
