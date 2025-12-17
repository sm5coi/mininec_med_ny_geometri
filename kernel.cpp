#include "kernel.hpp"
#include <cmath>

Kernel::Kernel(const Geometry& geom, const Frequency& freq)
    : geom_(geom), freq_(freq)
{}

static double distance(const Point& a, const Point& b)
{
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    const double dz = a.z - b.z;
    return std::sqrt(dx*dx + dy*dy + dz*dz);
}

Kernel::Complex Kernel::selfImpedance(int i) const
{
    constexpr double eta0 = 376.730313668;

    const auto& seg = geom_.segments()[i];

    const double L = seg.length;
    const double a = 1e-3; // TEMP: trådradie (ersätt senare)

    const double R =
        (eta0 / (2.0 * M_PI)) *
        (std::log((2.0 * L) / a) - 1.0);

    return {R, 0.0};
}

Kernel::Complex Kernel::mutualImpedance(int i, int j) const
{
    if (i == j)
        return selfImpedance(i);

    const auto& si = geom_.segments()[i];
    const auto& sj = geom_.segments()[j];

    const double r = distance(si.center, sj.center);
    if (r <= 0.0)
        return {0.0, 0.0};

    const double k = freq_.k();   // korrekt
    const double M = freq_.M();   // korrekt

    const std::complex<double> I(0.0, 1.0);

    const std::complex<double> G =
        std::exp(-I * k * r) / r;

    return M * si.length * sj.length * G;
}

