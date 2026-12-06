extern void print(const char *);
extern void enable_interrupt();
#include "vga.h"
#include "rule.h"
#include "hardwareCounter.h"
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
int reset = 0;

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
        if (startGame != 0)
        {

            timeToMove();

            frameNeedsToChange = 1;
        }
    }

    if (cause == 17) // behöver rising edge
    {
        int state = 0b1111111111 & *switchEdgecapture;
        // state blir alla switches oavsett just nu
        print("switch");
        if (state & 0b1)
        {
            print("1");
            moveRight();
            frameNeedsToChange = 1;
        } // right

        if (state & 0b10)
        {
            print("2");
            moveLeft();
            frameNeedsToChange = 1;
        } // left

        if (state & 0b100)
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
        *switchEdgecapture = 0b111;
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
        /*
        point = point + point + 3;
        int onesPlace = point % 10;
        int tensPlace = (point / 10) % 10;
        int hundredsPlace = (point / 100) % 10;
        if (point > 99)
        {
            drawScoreValue(hundredsPlace, 0);
            drawScoreValue(tensPlace, 1);
            drawScoreValue(onesPlace, 2);
        }
        else if (point > 9)
        {

            drawScoreValue(tensPlace, 0);
            drawScoreValue(onesPlace, 1);
        }
        else
        {
            drawScoreValue(onesPlace, 0);
        }
        */
        frameNeedsToChange = 1;
        // button
    }
}

void init() // behöver resättas ig maybe
{
    // period 30 miljoner tror jag det var i lab 3, 1 sek
    *control = 0;

    *periodl = 0b1100011010111111;
    *periodh = 0b11111111;

    *status = 0;
    *edgecapture = 0xFFFFFFFF;
    *switchEdgecapture = 0xFFFFFFFF;

    *control = 0b111;
    *interruptmask = 0b1;
    *switchInterruptmask = 0b111;

    enable_interrupt();
}

void startup()
{

    while (startGame == 0)
    {
        for (volatile int i = 0; i < 10; i++)
        {
            asm volatile("nop");
        }
    }
    clearPlacedArray(0);
    clearPlacedArray(1);
    clearBoardArray();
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
    coordsToNextSprite();
    // draw queue on first frame with sprite in it
    drawQueue(sprite, 0);
    drawScoreValue(0, 0, 0);
    drawScoreValue(0, 0, 240);
    if (reset == 1)
    {
        drawScoreValue(0, 1, 0);
        drawScoreValue(0, 2, 0);
        drawScoreValue(0, 1, 240);
        drawScoreValue(0, 2, 240);
        reset = 0;
    }

    frameNeedsToChange = 1;
    print("started");
}

// TODO
// fix y offset for frame 1 and 2
// add row clear animation

int main()
{
    print("main\n");

    print("lock air Test\n");
    initAirLockArray();
    testLock();
    clearBoardArray();

    print("lock place Test\n");
    initPlacmentLockArray();
    testLock();
    clearBoardArray();

    print("Draw empty test\n");
    testDrawBoard();

    print("Draw random test\n");
    initRandomBoardTest();
    testDrawBoard();
    clearPlacedArray(0);

    print("Draw full test\n");
    initFullBoardTest();
    testDrawBoard();
    clearPlacedArray(0);

    // star spel, fisheryates, spawn, (actions som triggrar annat i rule ),  lock, clearLine, gameOverCheck, spawn, repeat
    init();
    print("init klar\n");

    // clear both frames
    clearBuffer();
    print("clear klar\n");
    drawScoreText(1, 1, score, 0);
    drawScoreText(1, 1, score, 1);

    // draw border on first frame
    drawBorder(0);
    drawBorder(240);
    print("ritat klart\n");

    // waits for startbutton
    startup();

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
                coordsToNextSprite();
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
                clearQueue(0);
                drawQueue(nextSprite, 0); // ksk ändras till att göra det efter varje spawn bara

                // byt frame/ render nya frame
                renderFrame();
                drawPlacedArray(0);

                currentFrame++;
            }
            else
            {

                clearSprite(currentSpriteLastX, currentSpriteLastY + tileFrameOffset, lastSprite1);

                currentSpriteLastX = currentSpriteX;
                currentSpriteLastY = currentSpriteY;
                currentSpriteX = blockX;
                currentSpriteY = blockY;
                coordsToSprite();
                coordsToNextSprite();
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
                clearQueue(1);
                drawQueue(nextSprite, 1);
                renderFrame();
                drawPlacedArray(1);

                currentFrame--;
            }

            if (gameOverCheck() == 0)
            {
                *interruptmask = 0b0;
                *switchInterruptmask = 0b000;
                startGame = 0;
                animatedLoss();

                clearBoardArray();
                clearPlacedArray(0);
                clearPlacedArray(1);

                gameCheck = 1;
                buttonPressed = 0;
                point = 0;
                currentFrame = 0;
                y_ofs = 0;
                tetrisOrder = 0;
                *interruptmask = 0b1;
                *edgecapture = 0b1;
                *switchInterruptmask = 0b111;
                *switchEdgecapture = 0b111;
                point = 0;
                reset = 1;

                startup();

                // confusing naming but above is drawings
                //  below is the logic array
            }
        }
    }
}

// https://faculty-web.msoe.edu/johnsontimoj/EE3921/files3921/ug_m10_ufm.pdf