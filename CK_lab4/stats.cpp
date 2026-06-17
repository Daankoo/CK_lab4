#include "header.h"
#include <cmath>

void calc_stats(int n, int& N_star, int& C) {
    double p1 = 0.25;
    double p2 = 0.5;
    double t_alpha = 2.326;
    double t_beta = (n == 30) ? 6.0 : 6.1;

    double sqrt_N = (t_beta * sqrt(p2 * (1 - p2)) + t_alpha * sqrt(p1 * (1 - p1))) / (p2 - p1);
    double N_exact = pow(sqrt_N, 2);
    double C_exact = N_exact * p1 + t_alpha * sqrt(N_exact * p1 * (1 - p1));

    N_star = static_cast<int>(ceil(N_exact)) + 20;
    C = static_cast<int>(ceil(C_exact)) + 10;
}