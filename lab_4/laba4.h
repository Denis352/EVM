#include <dos.h>
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

void set_cursor(int x, int y) {
    union REGS regs;
    regs.h.ah = 2;
    regs.h.dh = y;
    regs.h.dl = x;
    regs.h.bh = 0;
    int86(0x10, &regs, &regs);
}

void draw_border(int x1, int y1, int x2, int y2) {
    int i, j;

    for (i = x1; i <= x2; i++) {
        for (j = y1; j <= y2; j++) {
            if (i == x1 || i == x2 || j == y1 || j == y2) {
                set_cursor(i, j);
                printf("#");
            }
        }
    }
}

int check_key_int21() {
    union REGS regs;

    regs.h.ah = 0x0B;
    int86(0x21, &regs, &regs);

    return regs.h.al;
}

int read_key_int21() {
    union REGS regs;

    regs.h.ah = 0x07;
    int86(0x21, &regs, &regs);

    return regs.h.al;
}

int main() {
    const int X1 = 20, Y1 = 10, X2 = 60, Y2 = 20;

    int x = (X1 + X2) / 2;
    int y = (Y1 + Y2) / 2;
    int direction = 1;

    system("cls");

    draw_border(X1, Y1, X2, Y2);

    printf("\n\nManagement: F3-left, F4-right, ESC-exit");

    while (1) {
        set_cursor(x, y);
        printf("*");

        delay(100);

        set_cursor(x, y);
        printf(" ");

        if (check_key_int21() == 0xFF) {
            int key = read_key_int21();
            if (key == 61) {
                direction = -1;
            }
            else if (key == 62) {
                direction = 1;
            }
            else if (key == 27) {
                break;
            }
        }
       
        x += direction;

        if (x <= X1 + 1) {
            x = X1 + 1;
            direction = 1;
        }
        if (x >= X2 - 1) {
            x = X2 - 1;
            direction = -1;
        }
    }

    system("cls");
    printf("Ending the programm.\n");

    return 0;
}