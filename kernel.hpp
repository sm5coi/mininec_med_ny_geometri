#ifndef KERNEL_HPP
#define KERNEL_HPP

#include <complex>
#include "geometry.hpp"
#include "frequency.hpp"

class Kernel
{
public:
    using Complex = std::complex<double>;

    Kernel(const Geometry& geom, const Frequency& freq);

    Complex mutualImpedance(int i, int j) const;
    Complex selfImpedance(int i) const;

private:
    const Geometry& geom_;
    const Frequency& freq_;
};

#endif
