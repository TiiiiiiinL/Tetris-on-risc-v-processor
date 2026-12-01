extern void print(const char *);
extern void enable_interrupt();
#include "vga.h"
#include "rule.h"
#include <stdio.h>
#include <stdlib.h>

// star spel, fisheryates, spawn, (actions som triggrar annat i rule ),  lock, clearLine, gameOverCheck, spawn, repeat

// zixuan n jonas
volatile int *status = (volatile int *)0x04000020;  //timeout
volatile int *control = (volatile int *)0x04000024;
volatile int *periodl = (volatile int *)0x04000028;
volatile int *periodh = (volatile int *)0x0400002C;

// button #0
// jonas
volatile int *button = (volatile int *)0x040000d0;
volatile int *interruptmask = (volatile int *)0x040000d8; // 2offset
volatile int *edgecapture = (volatile int *)0x040000dc;

// jonas, same as lab3 but switches
volatile int *switches = (volatile int *)0x04000010;
volatile int *switchInterruptmask = (volatile int *)0x04000018;
volatile int *switchEdgecapture = (volatile int *)0x0400001c;

// cause 16 and 18 from lab 3
// zixuan
/* Below is the function that will be called when an interrupt is triggered. */
void handle_interrupt(unsigned cause)
{
    // acknowledge sä att vi hantera
    // om 16 så gör vi det
    if (cause == 16)
    { // jonas
        // timer
        *status = 0;
        //anropa en funktion som gör att blockY + 1
        timeToMove();
    }

    if (cause == 17) //behöver rising edge
    {
        int state = 0b1111111111 & *switchEdgecapture;

        // state blir alla switches oavsett just nu

        switch (state)
        {
        case 1://right
            print("1");
            moveRight();
            break;
        case 2: //left
            print("2");
            moveLeft();
            break;
        case 4: //rotate
            print("3");
            rotation();
            break;
        default:
            print("no");
            break;
        }

        // is the switch rising or falling edge?? or both?

        // reset bit
        *switchEdgecapture = state;
    }

    if (cause == 18) //hard drop, se till att den bara ska va rising egde
    {
        *edgecapture = *edgecapture & 0b1;
        print("button");
        hardDrop();
        // button
    }
}

void init()
{
    *interruptmask = 0b1;
    *switchInterruptmask = 0b1111111111;
    enable_interrupt();
}

// TODO
// fix y offset for frame 1 and 2
// add edge collision
// add draw 2darray (placed blocks)
// add row clear animation

int main()
{
    init();
    int tileFrameOffset = 30;
    int currentSpriteX = 0;
    int currentSpriteLastX = -1;
    int currentSpriteY = 0;
    int currentFrame = 0;
    int sprite[4][4] = {{0, 1, 0, 0}, {1, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}};
    clearBuffer();
    drawBorder(0);
    drawQueue(sprite, 0);
    for (int i = 0; i < 10; i++)
    {
        for (int j = 5; j < 20; j++)
        {
            drawTileOnGame(i, j, i % 3);
        }
    }

    for (int i = 0; i < 10; i++)
    {
        for (int j = 5; j < 20; j++)
        {
            drawTileOnGame(i, j + tileFrameOffset, i % 3);
        }
    }

    while (1)
    {
        if (currentFrame == 0)
        {
            clearSprite(currentSpriteLastX, currentSpriteY, sprite);
            currentSpriteX = currentSpriteX + 1;
            currentSpriteLastX = currentSpriteLastX + 1;
            drawSprite(currentSpriteX, currentSpriteY, sprite);
            drawBorder(0);
            drawQueue(sprite, 0);
            renderFrame();
            currentFrame++;
            for (int i = 0; i < 10000000; i++)
            {
                asm volatile("nop");
            }
        }
        // else
        {

            clearSprite(currentSpriteLastX, currentSpriteY + tileFrameOffset, sprite);
            currentSpriteX = currentSpriteX + 1;
            currentSpriteLastX = currentSpriteLastX + 1;
            drawSprite(currentSpriteX, currentSpriteY + tileFrameOffset, sprite);
            drawBorder(240);
            drawQueue(sprite, 1);
            renderFrame();
            currentFrame--;
            for (int i = 0; i < 10000000; i++)
            {
                asm volatile("nop");
            }
        }
    }
}
