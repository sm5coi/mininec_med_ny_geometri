#ifndef FREQUENCY_HPP
#define FREQUENCY_HPP

#include <cmath>

class Frequency
{
public:
    double f_MHz = 0.0;   // INPUT F
    double lambda = 0.0;  // wavelength (m)
    double k = 0.0;       // wave number = 2*pi/lambda
    double k2 = 0.0;      // k^2 / 2
    double M = 0.0;       // 1/(4*pi*omega*epsilon)
    double SRM = 0.0;     // small radius modification
    double S0 = 0.0;      // virtual dipole length

    void set(double freq_MHz);
};

#endif
