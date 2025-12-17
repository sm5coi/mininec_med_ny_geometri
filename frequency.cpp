#include "frequency.hpp"

// void Frequency::set(double freq_MHz)
// {
//     // BASIC: IF F = 0 THEN F = 299.8
//     if (freq_MHz == 0.0)
//         freq_MHz = 299.8;

//     f_MHz = freq_MHz;

//     // BASIC: W = 299.8 / F   (wavelength)
//     lambda = 299.8 / f_MHz;

//     // BASIC: S0 = .001 * W
//     S0 = 0.001 * lambda;

//     // BASIC: M = 4.77783352# * W
//     M = 4.77783352 * lambda;

//     // BASIC: SRM = .0001 * W
//     SRM = 0.0001 * lambda;

//     // BASIC: W = 2 * P / W   (wave number)
//     k = 2.0 * M_PI / lambda;

//     // BASIC: W2 = W * W / 2
//     k2 = (k * k) / 2.0;
// }

void Frequency::set(double MHz)
{
    double lambda = 299.8 / MHz;
    k_  = 2.0 * M_PI / lambda;
    k2_ = k_ * k_ / 2.0;
    M_  = 4.77783352 * lambda;
}

