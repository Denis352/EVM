#include <iostream.h>
#include <conio.h>
#include <dos.h>
#include <string.h>
#include <stdlib.h>

const char* colors[] = {
    "Cherniy", "Siniy", "Zeleniy", "Biryuzoviy",
    "Krasniy", "Fioletoviy", "Korichneviy", "Svetlo-seriy",
    "Temno-seriy", "Goluboy", "Svetlo-zeleniy", "Svetlo-biryuzoviy",
    "Svetlo-krasniy", "Svetlo-fioletoviy", "Zheltiy", "Beli"
};

void gotoxy(int x, int y) {
    union REGS regs;
    regs.h.ah = 0x02;
    regs.h.dh = y - 1;
    regs.h.dl = x - 1;
    regs.h.bh = 0;
    int86(0x10, &regs, &regs);
}

void setColor(int text, int bg) {
    text = text & 0x0F;
    bg = bg & 0x07;
    
    union REGS regs;
    regs.h.ah = 0x09;
    regs.h.bl = (bg << 4) | text;
    regs.h.bh = 0;
    regs.x.cx = 1;
    int86(0x10, &regs, &regs);
}

void clrscr() {
    union REGS regs;
    regs.h.ah = 0x06;
    regs.h.al = 0;
    regs.h.bh = 0x07;
    regs.h.ch = 0;
    regs.h.cl = 0;
    regs.h.dh = 24;
    regs.h.dl = 79;
    int86(0x10, &regs, &regs);
    
    gotoxy(1, 1);
}

void delay(unsigned ms) {
    // Простая задержка
    for(unsigned long i = 0; i < ms * 1000L; i++);
}

void drawBorder() {
    int x, y;
    
    // Верхняя и нижняя границы
    for(x = 24; x <= 56; x++) {
        gotoxy(x, 7);
        cout << (char)205;  // Горизонтальная линия
        gotoxy(x, 19);
        cout << (char)205;
    }
    
    // Боковые границы
    for(y = 7; y <= 19; y++) {
        gotoxy(24, y);
        cout << (char)186;  // Вертикальная линия
        gotoxy(56, y);
        cout << (char)186;
    }
    
    // Углы
    gotoxy(24, 7); cout << (char)201;
    gotoxy(56, 7); cout << (char)187;
    gotoxy(24, 19); cout << (char)200;
    gotoxy(56, 19); cout << (char)188;
}

void main() {
    clrscr();
    
    cout << "Laboratornaya rabota №2. Variant 8" << endl;
    cout << "Najmite lubuyu klavishu..." << endl;
    getch();
    
    clrscr();
    
    // Заголовок
    gotoxy(1, 1);
    cout << "Laboratornaya №2 - Variant 8 - Cvetovie kombinacii";
    
    // Рамка
    drawBorder();
    
    int combo = 1;
    int currentY = 8;
    int running = 1;
    
    while(running) {
        for(int bg = 0; bg < 8 && running; bg++) {
            for(int text = 0; text < 16 && running; text++) {
                if(bg == text && text < 8) continue;
                
                // Показать комбинацию
                gotoxy(25, currentY);
                setColor(text, bg);
                cout << " Fon: " << colors[bg] 
                     << " Text: " << colors[text]
                     << " [" << combo++ << "]        ";
                
                // Информационная строка
                setColor(7, 0);
                gotoxy(1, 2);
                cout << "Kombinacia: " << combo-1 
                     << " | Fon: " << bg 
                     << " | Text: " << text
                     << " | Stroka: " << currentY << "       ";
                
                delay(500);
                
                currentY++;
                if(currentY > 18) {
                    currentY = 8;
                }
                
                if(kbhit()) {
                    getch();
                    running = 0;
                    break;
                }
            }
        }
        
        if(running) {
            currentY = 8;
        }
    }
    
    setColor(7, 0);
    clrscr();
    gotoxy(1, 1);
    cout << "Programma zavershena!" << endl;
    cout << "Vsego cvetovih kombinaciy: " << combo-1 << endl;
    cout << "Najmite lubuyu klavishu...";
    getch();
}