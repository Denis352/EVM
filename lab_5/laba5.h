#include <dos.h>
#include <stdio.h>
#include <conio.h>

#define FLOPPY_INT 0x0E

void interrupt(*old_handler)();
void interrupt new_handler();

int count = 0;

void interrupt new_handler()
{
    count++;
    printf(">>> [IRQ6] INTERRUPT #%d DETECTED!\n", count);
    old_handler();
    outportb(0x20, 0x20);
}

void main()
{
    unsigned char mask;
    int i;

    clrscr();
    printf("/---------------------------------------\\\n");
    printf("|      INTERRUPT HANDLER DEMO          |\n");
    printf("|      Floppy Controller (IRQ6)        |\n");
    printf("\\---------------------------------------/\n\n");

    printf("Status: Installing custom handler...\n");
    old_handler = getvect(FLOPPY_INT);
    setvect(FLOPPY_INT, new_handler);

    mask = inportb(0x21);
    mask = mask & 0xBF;
    outportb(0x21, mask);

    printf("Status: Handler installed successfully!\n\n");
    printf("Starting simulation...\n");
    printf("----------------------\n");

    for (i = 1; i <= 6; i++) {
        printf("Step %d: Executing [outportb(0x3F2, 0x1C)]... ", i);

        outportb(0x3F2, 0x1C);

        delay(300);
        printf("Command sent\n");
        delay(800);
    }

    printf("\n----------------------\n");
    printf("Simulation complete.\n");
    printf("Press any key to uninstall handler...");
    getch();

    mask = inportb(0x21);
    mask = mask | 0x40;
    outportb(0x21, mask);
    setvect(FLOPPY_INT, old_handler);

    printf("\n\n=== FINAL RESULTS ===\n");
    printf("Total interrupts: %d\n", count);
    printf("Interrupt command: outportb(0x3F2, 0x1C)\n");
    printf("System: RESTORED\n");
    printf("====================\n");

    getch();
}