#include <dos.h>
#include <conio.h>
#include <iostream.h>

void draw_borders() {
    union REGS in, out;
    int i;
    
    // Верхняя и нижняя границы
    for(i = 25; i <= 55; i++) {
        // Верхняя граница
        in.h.ah = 0x02;
        in.h.dh = 8;
        in.h.dl = i;
        in.h.bh = 0;
        int86(0x10, &in, &out);
        
        in.h.ah = 0x09;
        in.h.al = 205; 
        in.h.bl = 0x07;
        in.h.bh = 0;
        in.x.cx = 1;
        int86(0x10, &in, &out);

        // Нижняя граница
        in.h.ah = 0x02;
        in.h.dh = 18;
        in.h.dl = i;
        in.h.bh = 0;
        int86(0x10, &in, &out);
        
        in.h.ah = 0x09;
        in.h.al = 205;
        in.h.bl = 0x07;
        in.h.bh = 0;
        in.x.cx = 1;
        int86(0x10, &in, &out);
    }

    // Боковые границы
    for(i = 8; i <= 18; i++) {
        // Левая граница
        in.h.ah = 0x02;
        in.h.dh = i;
        in.h.dl = 25;
        in.h.bh = 0;
        int86(0x10, &in, &out);
        
        in.h.ah = 0x09;
        in.h.al = 186; 
        in.h.bl = 0x07;
        in.h.bh = 0;
        in.x.cx = 1;
        int86(0x10, &in, &out);
        
        // Правая граница
        in.h.ah = 0x02;
        in.h.dh = i;
        in.h.dl = 55;
        in.h.bh = 0;
        int86(0x10, &in, &out);
        
        in.h.ah = 0x09;
        in.h.al = 186;
        in.h.bl = 0x07;
        in.h.bh = 0;
        in.x.cx = 1;
        int86(0x10, &in, &out);
    }

    // Углы
    in.h.ah = 0x02;
    in.h.dh = 8;
    in.h.dl = 25;
    in.h.bh = 0;
    int86(0x10, &in, &out);
    in.h.ah = 0x09;
    in.h.al = 201; 
    int86(0x10, &in, &out);
    
    in.h.ah = 0x02;
    in.h.dh = 8;
    in.h.dl = 55;
    in.h.bh = 0;
    int86(0x10, &in, &out);
    in.h.ah = 0x09;
    in.h.al = 187; 
    int86(0x10, &in, &out);
    
    in.h.ah = 0x02;
    in.h.dh = 18;
    in.h.dl = 25;
    in.h.bh = 0;
    int86(0x10, &in, &out);
    in.h.ah = 0x09;
    in.h.al = 200; 
    int86(0x10, &in, &out);
    
    in.h.ah = 0x02;
    in.h.dh = 18;
    in.h.dl = 55;
    in.h.bh = 0;
    int86(0x10, &in, &out);
    in.h.ah = 0x09;
    in.h.al = 188;
    int86(0x10, &in, &out);
}

void main() {
    int x = 40, y = 13;
    union REGS in, out;
    char ch;
    int r = 1;  // Исправлено: объявлена переменная r

    // Очистка экрана
    in.h.ah = 0x06;
    in.h.al = 0;
    in.h.bh = 0x07;
    in.h.ch = 0;
    in.h.cl = 0;
    in.h.dh = 24;
    in.h.dl = 79;
    int86(0x10, &in, &out);
    
    draw_borders();

    // Начальная позиция курсора
    in.h.ah = 0x02;
    in.h.dh = y;
    in.h.dl = x;
    in.h.bh = 0;
    int86(0x10, &in, &out);
    
    // Вывод символа
    in.h.ah = 0x09;
    in.h.al = '*';
    in.h.bl = 0x07;
    in.h.bh = 0;
    in.x.cx = 1;
    int86(0x10, &in, &out);
    
    while(r) {
        ch = getch();
        if (ch == 0) {
            ch = getch(); 

            // Стереть старую позицию
            in.h.ah = 0x02;
            in.h.dh = y;
            in.h.dl = x;
            in.h.bh = 0;
            int86(0x10, &in, &out);
            
            in.h.ah = 0x09;
            in.h.al = ' ';
            in.h.bl = 0x07;
            in.h.bh = 0;
            in.x.cx = 1;
            int86(0x10, &in, &out);
            
            if(ch == 75) {  // Стрелка влево
                if (x > 26) x--; 
            }
            if(ch == 77) {  // Стрелка вправо
                if (x < 54) x++; 
            }
            
            // Новая позиция
            in.h.ah = 0x02;
            in.h.dh = y;
            in.h.dl = x;
            in.h.bh = 0;
            int86(0x10, &in, &out);
            
            // Вывод символа
            in.h.ah = 0x09;
            in.h.al = '*';
            in.h.bl = 0x07;
            in.h.bh = 0;
            in.x.cx = 1;
            int86(0x10, &in, &out);
            
            // Исправление: убрано r=0
        }
        
        // Выход по клавише ESC
        if(ch == 27) {
            r = 0;
        }
    }
    
    // Восстановление текстового режима
    in.h.ah = 0x06;
    in.h.al = 0;
    in.h.bh = 0x07;
    in.h.ch = 0;
    in.h.cl = 0;
    in.h.dh = 24;
    in.h.dl = 79;
    int86(0x10, &in, &out);
    
    gotoxy(1, 1);
    cout << "Programma zavershena. Najmite lubuyu klavishu...";
    getch();
}