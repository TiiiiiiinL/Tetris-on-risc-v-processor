/*
#include "vga.h"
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
/*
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

void printCounters(char *function)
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

    asm("csrr %0, mcycle" : "=r"(time1));
    asm("csrr %0, minstret" : "=r"(time2));
    asm("csrr %0, mhpmcounter3" : "=r"(time3));
    asm("csrr %0, mhpmcounter4" : "=r"(time4));
    asm("csrr %0, mhpmcounter5" : "=r"(time5));
    asm("csrr %0, mhpmcounter6" : "=r"(time6));
    asm("csrr %0, mhpmcounter7" : "=r"(time7));
    asm("csrr %0, mhpmcounter8" : "=r"(time8));
    asm("csrr %0, mhpmcounter9" : "=r"(time9));

    print(function);

    print("Execution Time");
    print_dec(time1 / 30000000);

    print("CPI");
    print_dec(time1 / time2);

    print("IPC");
    print_dec(time2 / time1);

    print("D-cache miss ratio");
    print_dec(time5 / time3);

    print("D-cache hit ratio");
    print_dec(1 - (time5 / time3));

    print("I-cache miss ratio ");
    print_dec(time4 / time2);

    print("I-cache hit ratio ");
    print_dec(1 - (time4 / time2));

    print("ALU-stall ratio");
    print_dec(time9 / time1);

    print("Memory Intensity");
    print_dec(time3 / time2);

    print("Hazard-stall ratio");
    print_dec(time8 / time1);

    print("Cache misses");
    print_dec(time4 + time5);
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
*/