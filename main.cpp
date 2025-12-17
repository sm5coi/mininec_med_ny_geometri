#include <iostream>
#include "frequency.hpp"
#include "geometry.hpp"
#include "impedancematrix.hpp"

int main()
{
    Frequency freq;
    freq.set(14.0);   // MHz

    Geometry g;
    // g.addWire({0,0,0}, {0,0,0.25}, 10, 0.001);
    // g.addWire({0,0,0.25}, {0.25,0,0.25}, 10, 0.001);

    // g.addWire( {0, 0, -5.135}, {0, 0, +5.135}, 40, 0.001);

    double L = 0.5 * (299.8 / 14.0);   // halvvågsdipol vid 14 MHz

    g.addWire( {0, 0, -L/2}, {0, 0,  L/2}, 21, 0.001);

    g.build();

    ImpedanceMatrix Z(g, freq);
    Z.build();

    int feed = g.segmentCount() / 2;

    for (int i = 0; i < g.segmentCount(); ++i) {
        std::cout << "Z[" << i << "][" << i << "] = "
                  << Z.Z()[i][i] << "\n";
    }

    std::cout << "Z[feed][feed+1] = "
              << Z.Z()[feed][feed+1] << "\n";




    for (int i = 0; i < g.segmentCount(); ++i) {
        for (int j = i+1; j < g.segmentCount(); ++j) {
            if (std::abs(Z.Z()[i][j] - Z.Z()[j][i]) > 1e-9) {
                std::cout << "Asymmetry at (" << i << "," << j << ")\n";
            }
        }
    }



    Z.buildRHS(feed, {1.0, 0.0});
    for (int i = 0; i < g.segmentCount(); ++i) {
        std::cout << "RHS[" << i << "] = " << Z.RHS()[i] << "\n";
    }


    Z.solve();

    auto I = Z.currents()[feed];

    std::complex<double> Zin = 1.0 / I;

    std::cout << "Z(0,0) = " << Z.Z()[10][10] << "\n";
    std::cout << "I_feed = " << Z.currents()[10] << "\n";
    std::cout << "Zin = " << (1.0 / Z.currents()[10]) << "\n";


}
