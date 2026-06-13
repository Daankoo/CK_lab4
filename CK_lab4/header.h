#pragma once

#include <cstdint>
#include <vector>
#include <string>

using namespace std;

struct LFSR {
    uint32_t state;
    uint32_t mask;
    int length;

    uint8_t next() {
        uint8_t out = state & 1;
        uint8_t bit = __builtin_popcount(state & mask) & 1;
        state = (state >> 1) | (bit << (length - 1));
        return out;
    }
};

uint8_t geffe(uint8_t x, uint8_t y, uint8_t s);