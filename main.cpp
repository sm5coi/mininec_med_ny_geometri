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

    g.addWire( {0, 0, -5.135}, {0, 0, +5.135}, 40, 0.001);

    g.build();

    ImpedanceMatrix Z(g, freq);
    Z.build();

    // for (int i = 0; i < N; ++i)
    //     for (int j = 0; j < N; ++j)
    //         assert( std::abs(Z(i,j) - Z(j,i)) < 1e-9 );


    int feed = g.segmentCount() / 2;

    Z.buildRHS(feed, {1.0, 0.0});
    Z.solve();

    const auto& I = Z.currents();

    std::complex<double> Zin = 1.0 / I[feed];

    for (size_t i = 0; i < I.size(); ++i)
        std::cout << "I[" << i+1 << "] = " << I[i] << "\n";
}
