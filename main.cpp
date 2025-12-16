#include "geometry.hpp"
#include "mininec.hpp"
#include "solveZmtx.hpp"
#include <iostream>
#include <iomanip>
#include <complex>
#include <vector>



int main()
{
    Geometry g;

    g.buildSegments();

    g.debugPrintConnections();

    const int N = g.segmentCount();
    const int feedSegment = 11;   // 1-baserat index, mittsegment i L-knät

    std::vector<std::complex<double>> RHS(N, {0.0, 0.0});
    RHS[feedSegment - 1] = {1.0, 0.0};   // 1 V excitation

    std::cout << "\n=== RHS (feed) ===\n";
    for (int i = 0; i < N; ++i) {
        if (std::abs(RHS[i]) > 0.0) {
            std::cout << "Segment " << (i+1)
            << " excited with V = "
            << RHS[i] << "\n";
        }
    }

    std::vector<std::vector<std::complex<double>>> Z(
        N, std::vector<std::complex<double>>(N, {0.0, 0.0})
        );

    for (int i = 0; i < N; ++i) {
        const auto& s = g.segments()[i];
        double L = s.length;
        double a = 0.001; // samma radie som i geometrin

        double real = (1.0 / (2.0 * M_PI)) * std::log(L / a);
        Z[i][i] = { real, 0.0 };
    }


    const double k = 2.0 * M_PI;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {

            if (i == j) continue;

            const auto& si = g.segments()[i];
            const auto& sj = g.segments()[j];

            double dx = si.center.x - sj.center.x;
            double dy = si.center.y - sj.center.y;
            double dz = si.center.z - sj.center.z;

            double R = std::sqrt(dx*dx + dy*dy + dz*dz);

            Z[i][j] = std::exp(std::complex<double>(0, -k*R)) / R;
        }
    }


    std::cout << "\nZ-matrix allocated: " << N << " x " << N << "\n";

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {

            if (i == j) continue;

            const auto& si = g.segments()[i];
            const auto& sj = g.segments()[j];

            double dx = si.center.x - sj.center.x;
            double dy = si.center.y - sj.center.y;
            double dz = si.center.z - sj.center.z;

            double Rij = std::sqrt(dx*dx + dy*dy + dz*dz);

            // DEBUG: kontrollera ett par värden
            if (i == 10 && j == 11) {
                std::cout << "R(11,12) = " << Rij << "\n";
            }
        }
    }

    //std::vector<std::complex<double>> I(N, {0.0, 0.0});

    // Lös Z * I = RHS med Gauss-eliminering
    std::vector<std::vector<std::complex<double>>> A = Z;
    std::vector<std::complex<double>> b = RHS;
    std::vector<std::complex<double>> I(N);

    for (int k = 0; k < N; ++k) {
        for (int i = k + 1; i < N; ++i) {
            auto f = A[i][k] / A[k][k];
            for (int j = k; j < N; ++j)
                A[i][j] -= f * A[k][j];
            b[i] -= f * b[k];
        }
    }

    for (int i = N - 1; i >= 0; --i) {
        std::complex<double> sum = b[i];
        for (int j = i + 1; j < N; ++j)
            sum -= A[i][j] * I[j];
        I[i] = sum / A[i][i];
    }


    std::cout << "\n=== Currents ===\n";
    for (int i = 0; i < N; ++i) {
        std::cout << "I[" << (i+1) << "] = " << I[i] << "\n";
    }


    std::cout << "\n=== Segment currents (placeholder solve) ===\n";
    for (int i = 0; i < N; ++i) {
        if (std::abs(I[i]) > 0.0) {
            std::cout << "I[" << (i+1) << "] = " << I[i] << "\n";
        }
    }


    for (int i = 0; i < g.segmentCount(); ++i) {
        const auto& s = g.segments()[i];
        std::cout << i+1
                  << " X=" << s.center.x
                  << " Y=" << s.center.y
                  << " Z=" << s.center.z
                  << " L=" << s.length
                  << " W=" << s.wire
                  << "\n";
    }


    return 0;
}
