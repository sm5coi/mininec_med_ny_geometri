#include <iostream>
#include "frequency.hpp"
#include "geometry.hpp"
#include "impedancematrix.hpp"

int main()
{
    Frequency freq;
    freq.set(14.0);   // MHz

    Geometry g;
    g.addWire({0,0,0}, {0,0,0.25}, 10, 0.001);
    g.addWire({0,0,0.25}, {0.25,0,0.25}, 10, 0.001);
    g.build();

    ImpedanceMatrix Z(g, freq);
    Z.build();

    int feedIndex = g.segmentCount() / 2;
    Z.buildRHS(feedIndex, {1.0, 0.0});
    Z.solve();

    const auto& I = Z.currents();
    for (size_t i = 0; i < I.size(); ++i)
        std::cout << "I[" << i+1 << "] = " << I[i] << "\n";
}
