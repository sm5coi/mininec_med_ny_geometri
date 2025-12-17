#include "ImpedanceMatrix.hpp"
#include "geometry.hpp"
#include "frequency.hpp"
#include "kernel.hpp"

#include <cmath>
#include <complex>

ImpedanceMatrix::ImpedanceMatrix(const Geometry& geom,
                                 const Frequency& freq)
    : geom_(geom),
    freq_(freq),
    N_(geom.segmentCount()),
    Z_(N_, std::vector<Complex>(N_)),
    RHS_(N_),
    I_(N_)
{
}


void ImpedanceMatrix::build()
{
    buildSelfImpedance();     // B.2
    buildMutualImpedance();   // B.3 (senare)
}


// void ImpedanceMatrix::buildRHS(int feedIndex, Complex voltage)
// {
//     RHS_.assign(N_, Complex{0.0, 0.0});

//     if (feedIndex < 0 || feedIndex >= N_)
//         return;

//     // MININEC: F2 = 1 / M
//     double F2 = 1.0 / freq_.M();

//     // Om ändsegment → F2 = 2 / M
//     const auto& conn = geom_.connections(feedIndex);
//     if (conn.size() == 1) {
//         F2 = 2.0 / freq_.M();
//     }

//     // MININEC: CR =  F2 * imag(V)
//     //          CI = -F2 * real(V)
//     RHS_[feedIndex] =
//         Complex{
//             F2 * voltage.imag(),
//             -F2 * voltage.real()
//         };
// }

void ImpedanceMatrix::buildRHS(int feedIndex, Complex voltage)
{
    std::fill(RHS_.begin(), RHS_.end(), Complex{0.0, 0.0});

    //const double M = freq_.M();   // OBS: M()

    // MININEC: RHS är ström-normaliserad
    RHS_[feedIndex] = voltage;
}




void ImpedanceMatrix::buildSelfImpedance()
{
    constexpr double eta0 = 376.730313668;
    constexpr double pi = M_PI;

    const double k = freq_.k();
    const double factor = eta0 / (2.0 * pi);

    for (int i = 0; i < N_; ++i) {
        const auto& seg = geom_.segments()[i];

        const double L = seg.length;
        const double a = seg.radius;

        if (L <= 0.0 || a <= 0.0) {
            Z_[i][i] = {0.0, 0.0};
            continue;
        }

        // MININEC self-term (segment-scaled)
        double R = factor * L * (std::log(2.0 * L / a) - 1.0);
        double X = factor * k * L * L * 0.5;

        Z_[i][i] = { R, X };
    }
}




void ImpedanceMatrix::buildMutualImpedance()
{
    //Kernel kernel(geom_, freq_);

    bool useGroundPlane = true;   // motsvarar G = -1

    Kernel kernel(geom_, freq_);

    for (int i = 0; i < N_; ++i) {
        for (int j = 0; j < N_; ++j) {
            if (i == j)
                continue;

            Z_[i][j] = kernel.mutualImpedance(i, j);
        }
    }

    const double k = freq_.k();
    const double inv4pi = 1.0 / (4.0 * M_PI);

    const auto& segs = geom_.segments();
    const int N = static_cast<int>(segs.size());

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {

            if (i == j) {
                if (i == j) continue;
                Z_[i][j] = kernel.mutualImpedance(i, j);
            }

            Vector3 rij = {
                segs[i].center.x - segs[j].center.x,
                segs[i].center.y - segs[j].center.y,
                segs[i].center.z - segs[j].center.z
            };

            const double R = length(rij);
            if (R < 1e-9) {
                Z_[i][j] = Complex(0, 0);
                continue;
            }

            Complex green = inv4pi * std::exp(Complex(0, -k * R)) / R;

            const auto& si = segs[i];
            const auto& sj = segs[j];

            const double cos_ij =
                si.direction.x * sj.direction.x +
                si.direction.y * sj.direction.y +
                si.direction.z * sj.direction.z;

            const double weight = cos_ij * si.length * sj.length;

            Z_[i][j] = weight * green;
        }
    }
}


void ImpedanceMatrix::solve()
{
    I_ = RHS_;               // lösningen hamnar här
    auto A = Z_;             // kopia av Z

    for (int k = 0; k < N_; ++k) {
        Complex pivot = A[k][k];

        if (std::abs(pivot) < 1e-12)
            continue;

        for (int j = k; j < N_; ++j)
            A[k][j] /= pivot;
        I_[k] /= pivot;

        for (int i = k + 1; i < N_; ++i) {
            Complex factor = A[i][k];
            for (int j = k; j < N_; ++j)
                A[i][j] -= factor * A[k][j];
            I_[i] -= factor * I_[k];
        }
    }

    for (int k = N_ - 1; k >= 0; --k) {
        for (int i = 0; i < k; ++i) {
            I_[i] -= A[i][k] * I_[k];
        }
    }
}

