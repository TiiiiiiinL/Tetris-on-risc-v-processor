extern void print(const char *);
extern void enable_interrupt();
#include "vga.h"
#include "rule.h"
#include <stdio.h>
#include <stdlib.h>
#include "scoreSprites.h"

// zixuan n jonas
volatile int *status = (volatile int *)0x04000020; // timeout
volatile int *control = (volatile int *)0x04000024;
volatile int *periodl = (volatile int *)0x04000028;
volatile int *periodh = (volatile int *)0x0400002C;
volatile int *snapl = (volatile int *)0x04000030;

// button #0
// jonas
volatile int *button = (volatile int *)0x040000d0;
volatile int *interruptmask = (volatile int *)0x040000d8; // 2offset
volatile int *edgecapture = (volatile int *)0x040000dc;

// jonas, same as lab3 but switches
volatile int *switches = (volatile int *)0x04000010;
volatile int *switchInterruptmask = (volatile int *)0x04000018;
volatile int *switchEdgecapture = (volatile int *)0x0400001c;

volatile int frameNeedsToChange = 0;

int timerColor = 0;
int blockSwitchInterrupt = 0;
int buttonPressed = 0;
int startGame = 0;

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
        timerColor = (timerColor + 1) % 3;

        // anropa en funktion som gör att blockY + 1
        timeToMove();
        frameNeedsToChange = 1;
    }

    if (cause == 17) // behöver rising edge
    {
        int state = 0b1111111111 & *switchEdgecapture;
        // state blir alla switches oavsett just nu

        if ((state & 0b1) && (*switches & 0b1))
        {
            print("1");
            moveRight();
            frameNeedsToChange = 1;
        } // right

        if ((state & 0b10) && (*switches & 0b10))
        {
            print("2");
            moveLeft();
            frameNeedsToChange = 1;
        } // left

        if ((state & 0b100) && (*switches & 0b100))
        {
            print("3");
            rotation();
            frameNeedsToChange = 1;
        } // rotate

        for (volatile int i = 0; i < 100000; i++)
        {
            asm volatile("nop");
        }

        // is the switch rising or falling edge?? or both?
        *switchEdgecapture = state;
        // reset bit
    }

    if (cause == 18) // hard drop, se till att den bara ska va rising egde
    {
        *edgecapture = *edgecapture & 0b1;
        if (startGame == 0)
        {
            buttonPressed = 1;
            startGame = 1;
            return;
        }

        if (buttonPressed == 1)
        {
            buttonPressed = 0;
            return;
        }
        else if (buttonPressed == 0)
        {
            buttonPressed = 1;
        }
        print("button");
        hardDrop();
        frameNeedsToChange = 1;
        // button
    }
}

void init() // behöver resättas ig maybe
{
    // period 30 miljoner tror jag det var i lab 3, 1 sek
    *periodl = 0b1100011010111111;
    *periodh = 0b11111111;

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
    // start interuppts
    init();
    // setup drawing variables

    // how far between the two frames in tiles (30 * 8 = 240px)
    int tileFrameOffset = 30;

    // x axis of sprite
    int currentSpriteX;
    int currentSpriteLastX;

    // y axis of sprite
    int currentSpriteY;
    int currentSpriteLastY;

    // current drawing frame
    int currentFrame = 0;

    int lastSprite0[4][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
    int lastSprite1[4][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};

    // star spel, fisheryates, spawn, (actions som triggrar annat i rule ),  lock, clearLine, gameOverCheck, spawn, repeat

    // clear both frames
    clearBuffer();
    drawScoreText(1, 1, score, 0);
    drawScoreText(1, 1, score, 1);
    drawScoreValue(0, 0);
    /*
    drawScoreValue(1, 1);
    drawScoreValue(2, 2);
    drawScoreValue(3, 3);
    drawScoreValue(4, 4);
    drawScoreValue(5, 5);
    drawScoreValue(6, 6);
    drawScoreValue(7, 7);
    drawScoreValue(8, 8);
    drawScoreValue(9, 9);
    */
    // draw border on first frame
    drawBorder(0);
    drawBorder(240);

    // func wait for start button
    while (startGame == 0)
    {
        for (volatile int i = 0; i < 10; i++)
        {
            asm volatile("nop");
        }
    }

    // randomize bag
    fisherYates();
    // put a block into sprite arrays
    spawn();
    // take the block positions to sprite arrays
    currentSpriteX = blockX;
    currentSpriteY = blockY;
    currentSpriteLastX = currentSpriteX;
    currentSpriteLastY = currentSpriteY;

    // convert block coordinates to a 2d sprite array for drawing
    coordsToSprite();

    // draw queue on first frame with sprite in it
    drawQueue(sprite, 0);
    frameNeedsToChange = 1;
    int whileLoop = 1;
    // hela tiden
    while (whileLoop)
    {
        if (frameNeedsToChange == 1)
        {
            frameNeedsToChange = 0;

            // kolla vilken frame att rita på.
            if (currentFrame == 0)
            {

                // ta bort gammal sprite
                clearSprite(currentSpriteLastX, currentSpriteLastY, lastSprite0);

                // upddatera sprite postition
                currentSpriteLastX = currentSpriteX;
                currentSpriteLastY = currentSpriteY;
                currentSpriteX = blockX;
                currentSpriteY = blockY;
                coordsToSprite();
                for (int i = 0; i < 4; i++)
                {
                    for (int j = 0; j < 4; j++)
                    {
                        lastSprite0[i][j] = sprite[i][j];
                    }
                }
                /*
                currentSpriteX = currentSpriteX + 1;
                currentSpriteLastX = currentSpriteLastX + 1;
                */
                // rita nya sprite
                drawSprite(currentSpriteX, currentSpriteY, sprite, timerColor);
                // rita om border, queue TEMPORÄRT
                // drawBorder(0);
                clearQueue(0);
                drawQueue(sprite, 0); // ksk ändras till att göra det efter varje spawn bara

                // byt frame/ render nya frame
                renderFrame();
                drawPlacedArray(0);
                // uppdatera frame variable till andra
                currentFrame++;
                /*
                // delay i typ 1-2 sekunder
                for (int i = 0; i < 10000000; i++) {
                    asm volatile("nop");
                }*/
            }
            else
            {

                clearSprite(currentSpriteLastX, currentSpriteLastY + tileFrameOffset, lastSprite1);

                currentSpriteLastX = currentSpriteX;
                currentSpriteLastY = currentSpriteY;
                currentSpriteX = blockX;
                currentSpriteY = blockY;
                coordsToSprite();
                for (int i = 0; i < 4; i++)
                {
                    for (int j = 0; j < 4; j++)
                    {
                        lastSprite1[i][j] = sprite[i][j];
                    }
                }
                /*
                currentSpriteX = currentSpriteX + 1;
                currentSpriteLastX = currentSpriteLastX + 1;
                */
                drawSprite(currentSpriteX, currentSpriteY + tileFrameOffset, sprite, timerColor);
                // drawBorder(240);
                clearQueue(1);
                drawQueue(sprite, 1);
                renderFrame();
                drawPlacedArray(1);

                currentFrame--;
                /*
                for (int i = 0; i < 10000000; i++) {
                    asm volatile("nop");
                }*/
            }
            
            if (gameOverCheck() == 0)
            {
                startGame = 0;

                // add print gameover and score

                while (startGame == 0)
                {
                    for (volatile int i = 0; i < 10; i++)
                    {
                        asm volatile("nop");
                    }
                }
                clearPlacedArray(0);
                clearPlacedArray(1);
                // confusing naming but above is drawings
                //  below is the logic array
                clearBoardArray();
            }
        }
    }
}
