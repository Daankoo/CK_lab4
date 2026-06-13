#include "header.h"

uint8_t geffe(uint8_t x, uint8_t y, uint8_t s) {
    return (s & x) ^ ((1 ^ s) & y);
}

int main() {
    
    return 0;
}