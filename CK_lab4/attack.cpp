#include "header.h"

std::vector<uint32_t> attack_L1(const std::vector<uint8_t>& z, int N, int C) {
    std::vector<uint32_t> candidates;
#pragma omp parallel for
    for (uint32_t state = 1; state < (1u << 30); ++state) {
        uint32_t s = state;
        int R = 0;
        for (int i = 0; i < N; ++i) {
            if (next_L1(s) != z[i]) R++;
            if (R >= C) break;
        }
        if (R < C) {
#pragma omp critical
            candidates.push_back(state);
        }
    }
    return candidates;
}

std::vector<uint32_t> attack_L2(const std::vector<uint8_t>& z, int N, int C) {
    std::vector<uint32_t> candidates;
#pragma omp parallel for
    for (uint32_t state = 1; state < (1u << 31); ++state) {
        uint32_t s = state;
        int R = 0;
        for (int i = 0; i < N; ++i) {
            if (next_L2(s) != z[i]) R++;
            if (R >= C) break;
        }
        if (R < C) {
#pragma omp critical
            candidates.push_back(state);
        }
    }
    return candidates;
}

uint32_t attack_L3(const std::vector<uint8_t>& z, uint32_t L1_state, uint32_t L2_state) {
    std::vector<uint8_t> x(z.size());
    std::vector<uint8_t> y(z.size());
    uint32_t s1 = L1_state;
    uint32_t s2 = L2_state;

    for (size_t i = 0; i < z.size(); ++i) {
        x[i] = next_L1(s1);
        y[i] = next_L2(s2);
        if (x[i] == y[i] && z[i] != x[i]) return 0;
    }

    uint32_t found_L3 = 0;
#pragma omp parallel for
    for (uint64_t state = 1; state < (1ULL << 32); ++state) {
        if (found_L3) continue;
        uint32_t s3 = state;
        bool valid = true;
        for (size_t i = 0; i < z.size(); ++i) {
            uint8_t s_bit = next_L3(s3);
            if (x[i] != y[i]) {
                uint8_t expected_s = (z[i] == x[i]) ? 1 : 0;
                if (s_bit != expected_s) {
                    valid = false;
                    break;
                }
            }
        }
        if (valid) {
#pragma omp critical
            found_L3 = state;
        }
    }
    return found_L3;
}