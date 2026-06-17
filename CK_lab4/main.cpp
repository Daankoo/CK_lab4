#include "header.h"
#include <iostream>
#include <fstream>
#include <string>

    int main() {
        std::ifstream fin("SCrypto_CP4_variants_2018.txt");
        std::string line, z_str;
        while (std::getline(fin, line)) {
            if (line.find("Variant 3") != std::string::npos) {
                std::getline(fin, z_str);
                break;
            }
        }

        if (z_str.empty()) {
            std::cerr << "Variant 3 not found." << std::endl;
            return 1;
        }

        std::vector<uint8_t> z(z_str.length());
        for (size_t i = 0; i < z_str.length(); ++i) {
            z[i] = z_str[i] - '0';
        }

        int N_L1, C_L1, N_L2, C_L2;
        calc_stats(30, N_L1, C_L1);
        calc_stats(31, N_L2, C_L2);

        std::cout << "L1: N* = " << N_L1 << ", C = " << C_L1 << std::endl;
        std::cout << "L2: N* = " << N_L2 << ", C = " << C_L2 << std::endl;

        auto L1_cands = attack_L1(z, N_L1, C_L1);
        std::cout << "L1 candidates: " << L1_cands.size() << std::endl;

        auto L2_cands = attack_L2(z, N_L2, C_L2);
        std::cout << "L2 candidates: " << L2_cands.size() << std::endl;

        for (uint32_t s1 : L1_cands) {
            for (uint32_t s2 : L2_cands) {
                uint32_t s3 = attack_L3(z, s1, s2);
                if (s3 != 0) {
                    std::cout << "Keys found:\nL1: " << s1 << "\nL2: " << s2 << "\nL3: " << s3 << std::endl;
                    return 0;
                }
            }
        }

        std::cout << "Keys not found." << std::endl;
        return 0;
    }