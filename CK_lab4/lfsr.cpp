#include "header.h"

uint8_t next_L1(uint32_t& state) {
    uint8_t out = state & 1;
    uint8_t bit = (state ^ (state >> 1) ^ (state >> 4) ^ (state >> 6)) & 1;
    state = (state >> 1) | (bit << 29);
    return out;
}

uint8_t next_L2(uint32_t& state) {
    uint8_t out = state & 1;
    uint8_t bit = (state ^ (state >> 3)) & 1;
    state = (state >> 1) | (bit << 30);
    return out;
}

uint8_t next_L3(uint32_t& state) {
    uint8_t out = state & 1;
    uint8_t bit = (state ^ (state >> 1) ^ (state >> 2) ^ (state >> 3) ^ (state >> 5) ^ (state >> 7)) & 1;
    state = (state >> 1) | (bit << 31);
    return out;
}

uint8_t geffe(uint8_t x, uint8_t y, uint8_t s) {
    return (s & x) ^ ((1 ^ s) & y);
}