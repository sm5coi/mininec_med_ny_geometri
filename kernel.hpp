#ifndef KERNEL_HPP
#define KERNEL_HPP

#include <complex>
#include "geometry.hpp"
#include "frequency.hpp"

class Kernel
{
public:
    using Complex = std::complex<double>;

    Kernel(const Geometry& geom,
           const Frequency& freq,
           bool useGroundPlane);

    // huvudfunktion: bidrag till Z(i,j)
    Complex mutualImpedance(int i, int j) const;




private:
    Geometry::Segment imageOf(const Geometry::Segment& s) const;
    Complex selfImpedance(int i) const;
   // Complex mutualImpedanceRegular(int i, int j) const;
    Complex mutualImpedanceGaussian(int i, int j) const;
    Complex kernelExp(double R) const;
    Complex mutualImpedanceGaussian(
        const Geometry::Segment& si,
        const Geometry::Segment& sj
        ) const;

    Point mirrorZ(const Point& p) const;


    const Geometry& geom_;
    const Frequency& freq_;
     bool useGroundPlane_;

    // ---- MININEC-delar ----

    // PSI-funktion (kärnan)
    void computePsi(
        int segObs,
        int segSrc,
        double u,
        Complex& psiScalar,
        Complex& psiVector
        ) const;

    // Green-funktion
    Complex green(double R) const;

    // Gaussian quadrature (7-punkts, som MININEC)
    static constexpr int GQ = 7;
    static const double w_[GQ];
    static const double x_[GQ];
};


#endif // KERNEL_HPP
