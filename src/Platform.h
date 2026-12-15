// Platform.h - cac ham phu thuoc he dieu hanh (Windows). Cac module khac chi goi
// cac ham o day, khong include <conio.h> / <windows.h> truc tiep.
#pragma once

#include <cstdlib>

#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <conio.h>
    #include <windows.h>

    inline bool keyPressed()      { return _kbhit() != 0; }
    inline char readKey()         { return static_cast<char>(_getch()); }
    inline void sleepMs(int ms)   { Sleep(ms); }
    inline void clearScreen()     { std::system("cls"); }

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
    inline void sleepMs(int ms)   { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
    inline void clearScreen()     { std::system("clear"); }
    inline int readMenuKey()      { return 0; }
#endif
