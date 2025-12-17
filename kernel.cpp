#include "kernel.hpp"
#include "geometry.hpp"
#include "frequency.hpp"

namespace {
constexpr int NG = 4;

constexpr double gaussX[NG] = {
    -0.8611363116,
    -0.3399810436,
    0.3399810436,
    0.8611363116
};

constexpr double gaussW[NG] = {
    0.3478548451,
    0.6521451549,
    0.6521451549,
    0.3478548451
};
}


namespace {
constexpr double Q[] = {
    0.0,                // dummy (1-baserad indexering)
    0.288675135,
    0.5,
    0.430568156,
    0.173927423,
    0.169990522,
    0.326072577,
    0.480144928
};
}

Point Kernel::mirrorZ(const Point& p) const
{
    return { p.x, p.y, -p.z };
}


// Kernel::Kernel(const Geometry& geom, const Frequency& freq)
//     : geom_(geom),
//     freq_(freq)
// {
// }

const double Kernel::w_[7] = {
    0.1294849661688697,
    0.2797053914892766,
    0.3818300505051189,
    0.3818300505051189,
    0.2797053914892766,
    0.1294849661688697,
    0.0
};

const double Kernel::x_[7] = {
    -0.9491079123427585,
    -0.7415311855993945,
    -0.4058451513773972,
    0.4058451513773972,
    0.7415311855993945,
    0.9491079123427585,
    0.0
};

Kernel::Complex Kernel::green(double R) const
{
    if (R < 1e-12)
        return {0.0, 0.0};

    double k = freq_.k();
    return std::exp(Complex{0.0, -k * R}) / R;
}

void Kernel::computePsi(
    int segObs,
    int segSrc,
    double u,
    Complex& psiScalar,
    Complex& psiVector
    ) const
{
    const auto& so = geom_.segments()[segObs];
    const auto& ss = geom_.segments()[segSrc];

    // positions längs segmentet
    auto ro = so.center;
    auto rs = ss.center + ss.direction * (u * ss.length * 0.5);

    Vector3 dr = ro - rs;
    double R = length(dr);

    Complex G = green(R);

    psiScalar = G;
    psiVector = G;
}

Kernel::Complex Kernel::mutualImpedance(int i, int j) const
{
    if (i == j)
        return selfImpedance(i);

    const auto& si = geom_.segments()[i];
    const auto& sj = geom_.segments()[j];

    Complex Z = mutualImpedanceGaussian(si, sj);

    if (useGroundPlane_) {
        Geometry::Segment img = imageOf(sj);
        Z -= mutualImpedanceGaussian(si, img);
    }

    return Z;
}




Kernel::Complex Kernel::selfImpedance(int i) const
{
    const auto& s = geom_.segments()[i];

    constexpr double eta0 = 376.730313668;
    const double L = s.length;
    const double a = s.radius;

    if (L <= 0.0 || a <= 0.0)
        return {0.0, 0.0};

    // Fri rymd self-impedans (MININEC approx)
    double Rself =
        (eta0 / (2.0 * M_PI)) *
        (std::log((2.0 * L) / a) - 1.0);

    Complex Z{Rself, 0.0};

    // Image-korrektion
    if (useGroundPlane_) {

        Geometry::Segment img = imageOf(s);

        // image räknas med samma kernel
        Z -= mutualImpedanceGaussian(s, img);
    }

    return Z;
}



Kernel::Complex Kernel::kernelExp(double R) const
{
    const double k = freq_.k();
    return std::exp(Complex(0, -k * R)) / R;
}

Kernel::Complex Kernel::mutualImpedanceGaussian(
    const Geometry::Segment& si,
    const Geometry::Segment& sj
    ) const
{
    Vector3 R = sj.center - si.center;
    double r = length(R);

    if (r < 1e-9)
        return {0.0, 0.0};

    double cos_ij =
        si.direction.x * sj.direction.x +
        si.direction.y * sj.direction.y +
        si.direction.z * sj.direction.z;

    double k = freq_.k();

    Complex phase = std::exp(Complex(0.0, -k * r));

    return phase * cos_ij * si.length * sj.length / r;
}

Kernel::Complex
Kernel::mutualImpedanceGaussian(int i, int j) const
{
    const auto& si = geom_.segments()[i];
    const auto& sj = geom_.segments()[j];

    const double k = freq_.k();     // vågtal
    const double M = freq_.M();   // MININEC:s M

    Complex Z{0.0, 0.0};

    const double Li2 = 0.5 * si.length;
    const double Lj2 = 0.5 * sj.length;

    const double dirDot =
        si.direction.x * sj.direction.x +
        si.direction.y * sj.direction.y +
        si.direction.z * sj.direction.z;

    for (int a = 0; a < NG; ++a) {
        double ua = gaussX[a];
        double wa = gaussW[a];

        Point ri{
            si.center.x + si.direction.x * ua * Li2,
            si.center.y + si.direction.y * ua * Li2,
            si.center.z + si.direction.z * ua * Li2
        };

        for (int b = 0; b < NG; ++b) {
            double ub = gaussX[b];
            double wb = gaussW[b];

            Point rj{
                sj.center.x + sj.direction.x * ub * Lj2,
                sj.center.y + sj.direction.y * ub * Lj2,
                sj.center.z + sj.direction.z * ub * Lj2
            };

            Vector3 Rv = ri - rj;
            double R = length(Rv);

            if (R < 1e-9)
                continue;

            Complex G = std::exp(Complex(0.0, -k * R)) / R;

            Z += wa * wb * G;
        }
    }

    Z *= (Li2 * Lj2);   // Jacobian
    Z *= Complex(0.0, M) * dirDot;

    return Z;
}





// Kernel::Complex Kernel::mutualImpedanceGaussian(int i, int j) const
// {
//     const auto& si = geom_.segments()[i];
//     const auto& sj = geom_.segments()[j];

//     constexpr double eta0 = 376.730313668;

//     Vector3 rij = si.center - sj.center;
//     double R0 = length(rij);

//     // Segment separation parameter (MININEC T)
//     double T = R0 / sj.length;

//     // Bestäm ordning (L)
//     int L = 7;
//     if (T > 6.0)  L = 3;
//     if (T > 10.0) L = 1;

//     Complex sum{0.0, 0.0};

//     for (int n = 1; n <= L; ++n) {
//         double t1 = ( Q[n] + 0.5 ) * sj.length;
//         double t2 = ( 0.5 - Q[n] ) * sj.length;

//         double R1 = std::abs(R0 + t1);
//         double R2 = std::abs(R0 + t2);

//         sum += kernelExp(R1);
//         sum += kernelExp(R2);
//     }

//     // Skalning enligt MININEC
//     double dot =
//         si.direction.x * sj.direction.x +
//         si.direction.y * sj.direction.y +
//         si.direction.z * sj.direction.z;

//     return (eta0 / (4.0 * M_PI)) *
//            dot *
//            si.length *
//            sj.length *
//            sum;
// }

Geometry::Segment Kernel::imageOf(const Geometry::Segment& s) const
{
    Geometry::Segment img = s;

    img.center = mirrorZ(s.center);

    // spegling i z → riktningsvektorn får z-komponenten inverterad
    img.direction.z = -s.direction.z;

    return img;
}

Kernel::Kernel(const Geometry& geom,
               const Frequency& freq,
               bool useGroundPlane)
    : geom_(geom),
    freq_(freq),
    useGroundPlane_(useGroundPlane)
{
}
