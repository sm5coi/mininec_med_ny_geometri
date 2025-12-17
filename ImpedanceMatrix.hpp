#ifndef IMPEDANCEMATRIX_HPP
#define IMPEDANCEMATRIX_HPP

#include <vector>
#include <complex>
#include "frequency.hpp"

class Geometry;

class Frequency;

class ImpedanceMatrix
{
public:
    using Complex = std::complex<double>;

    explicit ImpedanceMatrix(const Geometry& geom);
    ImpedanceMatrix(const Geometry& geom, const Frequency& freq);

    // bygger hela Z-matrisen
    void build();

    // bygger högerled (excitation)
    void buildRHS(int feedSegment, Complex voltage);

    // löser Z·I = RHS
    void solve();

    // åtkomst
    const std::vector<Complex>& currents() const { return I_; }
    const std::vector<std::vector<Complex>>& Z() const { return Z_; }
    const std::vector<Complex>& RHS() const { return RHS_; }   // ← NY

private:
    const Geometry& geom_;
    const Frequency& freq_;

    int N_;

    // Z-matris
    std::vector<std::vector<Complex>> Z_;

    // RHS och lösning
    std::vector<Complex> RHS_;
    std::vector<Complex> I_;

    // interna hjälpmetoder
    void buildSelfImpedance();
    void buildMutualImpedance();
};



#endif // IMPEDANCEMATRIX_HPP
