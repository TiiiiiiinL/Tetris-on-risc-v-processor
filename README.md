# IS1500 - mini project - Tetris on RISC-V
Zixuan Lin & Jonas Kvist

## Files
- main.c                    
    - include the main game logic and connects all the parts together: 
    read input, move blocks, draw screen, handle gameover...
- rule.c
    - game rule and logic such as block shapes, spawn and shuffle blocks, move and rotate,
    clearline
- vga.c
    - file for generate graphics, draws border, scores and tiles, we uses dubble buffering to show different frame
- hardwhareCounter.c
    - Reads the RISC-V hardware performance counters (mcycle, minstret, mhpmcounter3-9) for the performance analysis
- scoreSprites.c
    - Pixel patterns for the digits 0-9 and the text "SCORE"
- dtekv-lib.c
    - Helper functions for printing to the terminal and the exception handler
- boot.S
    - Assemblycode, sets up the stack pointer and global pointer and then jumps to main, Also contain interrupt routine 
- Makefile
    - Compiles and links all files into a program that can be run on the board

Note for all .c files exept 'main.c' have a .h file with the same file name. The .h file contains declarations that 
allow access to call a function in other file

## Controlls
- button(the one under reset):  start game/reset game/harddrop(while the game is on)
- switch0(far right):           move right
- switch1:                      move left
- switch2:                      rotate

Note all switches are egdecaptured so both move up and down triggers a move

## How to start
- Coonect the DTEK-V board via USB/Jtag
- Coonects the VGA to HDMI and USB for grafic and power
- open filder in terminal
- make
- dtekv-run main.bin

## rule
- The game starts by pressing button
- game logic works mostly like Tetris
- after clearing a row you get 5 point
- if a new block can not spawn, you lose
- wait until after the score shows in the middle, then you can press buttom to play again


