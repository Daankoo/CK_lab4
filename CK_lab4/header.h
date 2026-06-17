#pragma once
#include <cstdint>
#include <vector>

using namespace std;

uint8_t next_L1(uint32_t& state);
uint8_t next_L2(uint32_t& state);
uint8_t next_L3(uint32_t& state);
uint8_t geffe(uint8_t x, uint8_t y, uint8_t s);

void calc_stats(int n, int& N, int& C);

vector<uint32_t> attack_L1(const vector<uint8_t>& z, int N, int C);
vector<uint32_t> attack_L2(const vector<uint8_t>& z, int N, int C);
uint32_t attack_L3(const vector<uint8_t>& z, uint32_t L1_state, uint32_t L2_state);