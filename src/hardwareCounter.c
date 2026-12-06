
#include "vga.h"
#include "rule.h"
extern void print(const char *);
extern void print_dec(unsigned int x);
extern void printc(char s);
extern void print_hex32(unsigned int x);
/*
unsigned int foo_time; // Create a variable called foo_time
// Clear the mcycle CSR by writing 0 to it
asm volatile(“csrw mcycle, x0”);
// Call the foo function
foo();
// Read the mcycle value into foo_time
asm("csrr %0, mcycle" : "=r"(foo_time));
// Print out the value of foo_time (requires print_dec in time4riscv.zip)
print(“\nTimeforfoo() was :“);
print_dec(foo_time);
print(“\n”);
*/

void clearCounters()
{
    asm volatile("csrw mcycle, x0");
    asm volatile("csrw minstret, x0");
    asm volatile("csrw mhpmcounter3, x0");
    asm volatile("csrw mhpmcounter4, x0");
    asm volatile("csrw mhpmcounter5, x0");
    asm volatile("csrw mhpmcounter6, x0");
    asm volatile("csrw mhpmcounter7, x0");
    asm volatile("csrw mhpmcounter8, x0");
    asm volatile("csrw mhpmcounter9, x0");
}

void printCounters()
{
    unsigned int time1;
    unsigned int time2;
    unsigned int time3;
    unsigned int time4;
    unsigned int time5;
    unsigned int time6;
    unsigned int time7;
    unsigned int time8;
    unsigned int time9;

    asm volatile("csrr %0, mcycle" : "=r"(time1));
    asm volatile("csrr %0, minstret" : "=r"(time2));
    asm volatile("csrr %0, mhpmcounter3" : "=r"(time3));
    asm volatile("csrr %0, mhpmcounter4" : "=r"(time4));
    asm volatile("csrr %0, mhpmcounter5" : "=r"(time5));
    asm volatile("csrr %0, mhpmcounter6" : "=r"(time6));
    asm volatile("csrr %0, mhpmcounter7" : "=r"(time7));
    asm volatile("csrr %0, mhpmcounter8" : "=r"(time8));
    asm volatile("csrr %0, mhpmcounter9" : "=r"(time9));

    print_dec(time1);
    print("|||");
    print_dec(time2);
    print("|||");
    print_dec(time3);
    print("|||");
    print_dec(time4);
    print("|||");
    print_dec(time5);
    print("|||");
    print_dec(time6);
    print("|||");
    print_dec(time7);
    print("|||");
    print_dec(time8);
    print("|||");
    print_dec(time9);
    print("\n");
}

void initRandomBoardTest()
{
    for (int i = 0; i < 20; i = (2 * i) + 1)
    {
        for (int j = 0; j < 10; j++)
        {
            board[i][j] = 1;
        }
    }
}

void initFullBoardTest()
{
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            board[i][j] = 1;
        }
    }
}

void initAirLockArray()
{
    spawn();
}

void initPlacmentLockArray()
{
    // place a blocking block
    board[19][4] = 1;
    // choose i piece
    blockType = tetrisShapes[1];
    // flat
    blockRotation = 0;
    // place i piece just above blocking block
    blockX = 3;
    blockY = 18;
}

void testLock()
{
    clearCounters();
    lock();
    printCounters();
}

void testDrawBoard()
{
    clearCounters();
    drawPlacedArray(0);
    printCounters();
}

// graphics

// timing
//  such as delay
//  timeout?
//  maybe we need to have increasing speed aswell

// input
//  should we time buttons? since we have a delay on all of them...

// game
// timing lock
// timing spawn, move rotate
// clear line
