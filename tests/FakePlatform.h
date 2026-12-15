// tests/FakePlatform.h - ban gia cua src/Platform.h, dung khi bien dich test voi
// -DTETRIS_FAKE_PLATFORM. Gia lap ban phim theo kich ban (phim + thoi diem bam) va
// dong ho ao, de kiem thu lop Game ma khong can console Windows.
#pragma once

#include <deque>
#include <utility>
#include <vector>

namespace fake {

struct State {
    long clockMs = 0;                              // dong ho ao, chi tang qua sleepMs()
    std::deque<std::pair<long, int>> pending;      // (thoi diem bam, phim), tang dan theo thoi gian
    std::vector<std::pair<long, int>> readLog;     // (thoi diem doc, phim) da duoc game doc
    std::vector<long> screenClears;                // thoi diem moi lan xoa man hinh (= moi lan ve)
    int clearSounds    = 0;
    int gameOverSounds = 0;
};

inline State& state() { static State s; return s; }
inline void   reset() { state() = State(); }
inline void   pressAt(long timeMs, int key) { state().pending.push_back(std::make_pair(timeMs, key)); }

// Giong _getch(): cho toi phim ke tiep (day dong ho toi luc bam). Het kich ban thi tra 0.
inline int nextKey() {
    State& s = state();
    if (s.pending.empty()) return 0;
    if (s.pending.front().first > s.clockMs) s.clockMs = s.pending.front().first;
    int key = s.pending.front().second;
    s.pending.pop_front();
    s.readLog.push_back(std::make_pair(s.clockMs, key));
    return key;
}

} // namespace fake

inline bool keyPressed() {
    const fake::State& s = fake::state();
    return !s.pending.empty() && s.pending.front().first <= s.clockMs;
}
inline char readKey()                  { return static_cast<char>(fake::nextKey()); }
inline int  readMenuKey()              { int k = fake::nextKey(); return k ? k : '3'; }  // het kich ban -> Thoat
inline void flushInput() {                     // bo cac phim da bam tinh den hien tai
    fake::State& s = fake::state();
    while (!s.pending.empty() && s.pending.front().first <= s.clockMs) s.pending.pop_front();
}
inline void sleepMs(int ms)            { fake::state().clockMs += ms; }
inline void clearScreen()              { fake::state().screenClears.push_back(fake::state().clockMs); }
inline void setColorForSymbol(char)    {}
inline void resetColor()               {}
inline void playClearSound(int)        { fake::state().clearSounds++; }
inline void playGameOverSound()        { fake::state().gameOverSounds++; }
