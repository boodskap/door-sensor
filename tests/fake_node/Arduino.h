// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN, D0 = 0, D6 = 6, D7 = 7 };
extern uint32_t fakeMs;
extern bool fakePullUp;
bool fakeMagnetNear();  // asked at every reading, so that a test can make the contact chatter
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void delayMicroseconds(uint32_t) {}
inline void pinMode(uint8_t pin, uint8_t mode) { if (pin == D7) fakePullUp = mode == INPUT_PULLUP; }
inline int digitalRead(uint8_t pin) { return pin == D7 && fakePullUp && !fakeMagnetNear() ? HIGH : LOW; }
