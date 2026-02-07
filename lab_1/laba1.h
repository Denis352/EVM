#include <iostream.h>  // В Turbo C++ используем .h
#include <string.h>
#include <stdlib.h>
#include <mem.h>      // Для memcpy
#include <conio.h>    // Для getch

void printBinary(unsigned int num) {
    cout << "Dvoichnoe predstavlenie: ";
    for(int i = 31; i >= 0; i--) {
        cout << ((num >> i) & 1);
        if(i % 8 == 0 && i != 0) cout << " ";
    }
    cout << endl;
}

void printBinary(double num) {
    union {
        double d;
        struct {
            unsigned long low;
            unsigned long high;
        } parts;
    } converter;
    
    converter.d = num;
    
    cout << "Dvoichnoe predstavlenie (64 bit): ";
    
    // Выводим старшую часть (high)
    for(int i = 31; i >= 0; i--) {
        cout << ((converter.parts.high >> i) & 1);
        if(i == 31 || i == 20) cout << " ";
    }
    
    // Выводим младшую часть (low)
    for(int i = 31; i >= 0; i--) {
        cout << ((converter.parts.low >> i) & 1);
        if(i == 31 || i == 20) cout << " ";
    }
    cout << endl;
    
    int sign = (converter.parts.high >> 31) & 1;
    int exponent = (converter.parts.high >> 20) & 0x7FF;
    
    cout << "Znak: " << sign << " (" << (sign ? "otritsatelnoe" : "polozhitelnoe") << ")" << endl;
    cout << "Poryadok: " << exponent << " (smeshchenny)" << endl;
}

unsigned int setBit(unsigned int num, int position, int value) {
    if(value == 1) {
        return num | (1 << position);
    } else {
        return num & ~(1 << position);
    }
}

void main() {
    clrscr();
    
    cout << "=== LABORATORNAYA RABOTA №1 ===" << endl;
    cout << "=== RABOTA S UNSIGNED INT ===" << endl;
    
    unsigned int number;
    int choice;
    
    cout << "Vvedite chislo: ";
    cin >> number;
    
    cout << "\nIskhodnoe chislo: " << number << endl;
    printBinary(number);
    
    cout << "\nVibor operacii:" << endl;
    cout << "1 - Ustanovit bit v 1" << endl;
    cout << "2 - Ustanovit bit v 0" << endl;
    cout << "3 - Inversiya bita" << endl;
    cout << "Vash vibor: ";
    cin >> choice;
    
    int position;
    unsigned int result;
    
    switch(choice) {
        case 1:
            cout << "Vvedite nomer bita (0-31): ";
            cin >> position;
            result = setBit(number, position, 1);
            break;
        case 2:
            cout << "Vvedite nomer bita (0-31): ";
            cin >> position;
            result = setBit(number, position, 0);
            break;
        case 3:
            cout << "Vvedite nomer bita (0-31): ";
            cin >> position;
            result = number ^ (1 << position);
            break;
        default:
            result = number;
            cout << "Nepravilny vibor!" << endl;
    }
    
    cout << "\n=== REZULTAT ===" << endl;
    cout << "Iskhodnoe: " << number << endl;
    cout << "Posle preobrazovaniya: " << result << endl;
    
    cout << "\nIskhodnoe dvoichnoe: ";
    printBinary(number);
    
    cout << "Preobrazovannoe dvoichnoe: ";
    printBinary(result);
    
    cout << "\nNajmite lubuyu klavishu...";
    getch();
}