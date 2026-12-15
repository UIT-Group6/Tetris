// Platform.h - cac ham phu thuoc he dieu hanh (Windows). Cac module khac chi goi
// cac ham o day, khong include <conio.h> / <windows.h> truc tiep.
#pragma once

#include <cstdlib>

#if defined(TETRIS_FAKE_PLATFORM)
    // Chi dung khi kiem thu: ban phim va dong ho gia lap (xem tests/FakePlatform.h).
    #include "../tests/FakePlatform.h"
#elif defined(_WIN32)
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <conio.h>
    #include <windows.h>

    inline bool keyPressed()      { return _kbhit() != 0; }
    inline char readKey()         { return static_cast<char>(_getch()); }
    inline void flushInput()      { while (_kbhit()) _getch(); }   // bo cac phim con trong bo dem
    inline void sleepMs(int ms)   { Sleep(ms); }
    inline void clearScreen()     { std::system("cls"); }

    inline WORD defaultConsoleAttr() {
        static WORD attr = []() {
            CONSOLE_SCREEN_BUFFER_INFO info;
            if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
                return info.wAttributes;
            return static_cast<WORD>(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        }();
        return attr;
    }

    inline void setColorForSymbol(char symbol) {
        WORD attr = defaultConsoleAttr();
        switch (symbol) {
            case 'I': attr = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY; break; // Cyan
            case 'O': attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY; break;  // Yellow
            case 'T': attr = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY; break;   // Magenta
            case 'S': attr = FOREGROUND_GREEN | FOREGROUND_INTENSITY; break;                   // Green
            case 'Z': attr = FOREGROUND_RED | FOREGROUND_INTENSITY; break;                     // Red
            case 'J': attr = FOREGROUND_BLUE | FOREGROUND_INTENSITY; break;                    // Blue
            case 'L': attr = FOREGROUND_RED | FOREGROUND_GREEN; break;                         // Orange/Dark Yellow
            case '#': attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE; break;       // Gray wall
            default: break;
        }
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), attr);
    }

    inline void resetColor() {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), defaultConsoleAttr());
    }

    inline void playClearSound(int lines) {
        int freq = 600 + lines * 150;
        Beep(freq, 80);
    }

    inline void playGameOverSound() {
        Beep(400, 120);
        Beep(300, 180);
    }

    inline int readMenuKey() {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            int ext = _getch();
            if (ext == 72) return 'U'; // Up arrow
            if (ext == 80) return 'D'; // Down arrow
            return 0;
        }
        return ch;
    }
#else
    // Ban rut gon de co the bien dich/kiem tra logic tren he dieu hanh khac.
    #include <chrono>
    #include <thread>

    inline bool keyPressed()      { return false; }
    inline char readKey()         { return 0; }
    inline void flushInput()      {}
    inline void sleepMs(int ms)   { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
    inline void clearScreen()     { std::system("clear"); }
    inline void setColorForSymbol(char) {}
    inline void resetColor()      {}
    inline void playClearSound(int) {}
    inline void playGameOverSound() {}
    inline int readMenuKey()      { return 0; }
#endif
