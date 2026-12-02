extern void print(const char *);
extern void enable_interrupt();
#include "vga.h"
#include "rule.h"
#include <stdio.h>
#include <stdlib.h>

// star spel, fisheryates, spawn, (actions som triggrar annat i rule ),  lock, clearLine, gameOverCheck, spawn, repeat

// zixuan n jonas
volatile int *status = (volatile int *)0x04000020; // timeout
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

int currentSpriteX = 0;
int currentSpriteLastX = -1;

int score[24][8] = {

    {0, 1, 1, 0, 0, 1, 1, 0},

    {1, 0, 0, 1, 0, 0, 0, 1},

    {1, 0, 0, 0, 1, 0, 0, 1},

    {0, 1, 1, 0, 0, 1, 1, 0},

    {0, 0, 0, 0, 0, 0, 0, 0},

    {0, 1, 1, 1, 1, 1, 1, 0},

    {1, 0, 0, 0, 0, 0, 0, 1},

    {1, 0, 0, 0, 0, 0, 0, 1},

    {1, 0, 0, 0, 0, 0, 0, 1},

    {0, 0, 0, 0, 0, 0, 0, 0},

    {0, 1, 1, 1, 1, 1, 1, 0},

    {1, 0, 0, 0, 0, 0, 0, 1},

    {1, 0, 0, 0, 0, 0, 0, 1},

    {0, 1, 1, 1, 1, 1, 1, 0},

    {0, 0, 0, 0, 0, 0, 0, 0},

    {0, 1, 1, 1, 1, 1, 1, 1},

    {1, 0, 0, 0, 1, 0, 0, 0},

    {1, 0, 0, 0, 1, 1, 0, 0},

    {0, 1, 1, 1, 0, 0, 1, 1},

    {0, 0, 0, 0, 0, 0, 0, 0},

    {0, 1, 1, 1, 1, 1, 1, 0},

    {1, 0, 0, 1, 0, 0, 0, 1},

    {1, 0, 0, 1, 0, 0, 0, 1},

    {1, 0, 0, 1, 0, 0, 0, 1}

};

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
        // anropa en funktion som gör att blockY + 1
        timeToMove();
    }

    if (cause == 17) // behöver rising edge
    {
        int state = 0b1111111111 & *switchEdgecapture;
        *switchEdgecapture = state;

        // state blir alla switches oavsett just nu

        switch (state)
        {
        case 1: // right
            print("1");
            moveRight();
            break;
        case 2: // left
            print("2");
            moveLeft();
            break;
        case 4: // rotate
            print("3");
            rotation();
            break;
        default:
            print("no");
            break;
        }

        // is the switch rising or falling edge?? or both?

        // reset bit
    }

    if (cause == 18) // hard drop, se till att den bara ska va rising egde
    {
        *edgecapture = *edgecapture & 0b1;
        print("button");
        currentSpriteLastX--;
        currentSpriteX--;
        // button
    }
}

void init()
{
    // period 30 miljoner tror jag det var i lab 3, 1 sek
    *periodl = 0b1100011010111111;
    *periodh = 0b101101;

    *control = 0b111;

    *interruptmask = 0b1;
    *switchInterruptmask = 0b111;
    enable_interrupt();
}

// TODO
// fix y offset for frame 1 and 2
// add edge collision
// add draw 2darray (placed blocks)
// add row clear animation

int main()
{
    // start interuppt
    init();

    // setup drawing variables

    // how far between the two frames in tiles (30 * 8 = 240px)
    int tileFrameOffset = 30;

    // x axis of sprite

    // y axis of sprite
    int currentSpriteY = 0;

    // current drawing frame
    int currentFrame = 0;

    // a random sprite which is a t piece in this case, used to test drawing
    int sprite[4][4] = {{0, 1, 0, 0}, {1, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}};

    // clear screen
    clearBuffer();
    drawScore(1, 1, score, 0);
    drawScore(1, 1, score, 1);
    // draw border on first frame
    drawBorder(0);
    // draw queue on first frame with sprite in it
    drawQueue(sprite, 0);

    // draw TEMPORARY random filled in tiles on frame 1
    for (int i = 0; i < 10; i++)
    {
        for (int j = 5; j < 20; j++)
        {
            drawTileOnGame(i, j, i % 3);
        }
    }

    // draw TEMPORARY filled in tiles on frame two
    for (int i = 0; i < 10; i++)
    {
        for (int j = 5; j < 20; j++)
        {
            drawTileOnGame(i, j + tileFrameOffset, i % 3);
        }
    }

    // hela tiden
    while (1)
    {
        // kolla vilken frame att rita på.
        if (currentFrame == 0)
        {
            // ta bort gammal sprite
            clearSprite(currentSpriteLastX, currentSpriteY, sprite);
            // upddatera sprite postition
            currentSpriteX = currentSpriteX + 1;
            currentSpriteLastX = currentSpriteLastX + 1;
            // rita nya sprite
            drawSprite(currentSpriteX, currentSpriteY, sprite);
            // rita om border, queue TEMPORÄRT
            drawBorder(0);
            drawQueue(sprite, 0);

            // byt frame/ render nya frame
            renderFrame();
            // uppdatera frame variable till andra
            currentFrame++;
            // delay i typ 1-2 sekunder
            for (int i = 0; i < 10000000; i++)
            {
                asm volatile("nop");
            }
        }
        else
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
