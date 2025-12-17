#include "ImpedanceMatrix.hpp"
#include "geometry.hpp"
#include "frequency.hpp"

ImpedanceMatrix::ImpedanceMatrix(const Geometry& geom,
                                 const Frequency& freq)
    : geom_(geom),
    freq_(freq),
    N_(geom.segmentCount())
{
    Z_.resize(N_, std::vector<Complex>(N_));
    RHS_.resize(N_);
    I_.resize(N_);
}

void ImpedanceMatrix::build()
{
    buildSelfImpedance();     // B.2
    buildMutualImpedance();   // B.3 (senare)
}


void ImpedanceMatrix::buildRHS(int feedSegment,
                               Complex voltage)
{
    // 1) Nollställ RHS
    for (int i = 0; i < N_; ++i) {
        RHS_[i] = Complex{0.0, 0.0};
    }

    // 2) Omvandla 1-baserat → 0-baserat index
    int idx = feedSegment - 1;

    if (idx < 0 || idx >= N_) {
        throw std::out_of_range("feedSegment out of range");
    }

    // 3) Enkel excitation (Steg B.1)
    // MININEC: CR(E) = F2 * M(J), CI(E) = -F2 * L(J)
    // Här: voltage = Vreal + j*Vimag
    RHS_[idx] = voltage;
}

void ImpedanceMatrix::buildSelfImpedance()
{
    constexpr double eta0 = 376.730313668; // vågimpedans fri rymd

    for (int i = 0; i < N_; ++i) {
        const auto& seg = geom_.segments()[i];

        double L = seg.length;   // segmentlängd
        double a = seg.radius;   // trådradie

        // Skydd mot nonsens
        if (a <= 0.0 || L <= 0.0) {
            Z_[i][i] = Complex{0.0, 0.0};
            continue;
        }

        double Rself =
            (eta0 / (2.0 * M_PI)) *
            (std::log((2.0 * L) / a) - 1.0);

        Z_[i][i] = Complex{Rself, 0.0};
    }
}

void ImpedanceMatrix::buildMutualImpedance()
{

}

void ImpedanceMatrix::solve()
{
    // placeholder: ingen riktig lösning ännu
    I_ = RHS_;
}
