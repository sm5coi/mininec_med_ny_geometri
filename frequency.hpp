#ifndef FREQUENCY_HPP
#define FREQUENCY_HPP

#include <cmath>

class Frequency
{
public:
    void set(double MHz);

    double k() const  { return k_; }
    double k2() const { return k2_; }
    double M() const  { return M_; }

private:
    double k_;
    double k2_;
    double M_;
};


#endif
