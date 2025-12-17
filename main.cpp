#include "frequency.hpp"
#include "geometry.hpp"

int main()
{
    Frequency freq;
    freq.set(14.0);   // exempel: 14 MHz

    // freq.k, freq.k2, freq.M används senare av Z-matrisen

    Geometry g;

    g.addWire({0,0,0}, {0,0,0.25}, 10, 0.001);
    g.addWire({0,0,0.25}, {0.25,0,0.25}, 10, 0.001);

    g.build();


    return 0;
}
