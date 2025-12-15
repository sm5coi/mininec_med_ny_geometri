#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <vector>
#include <array>
#include <iostream>
#include <cmath>

// ================= Math types =================

struct Point {
    double x, y, z;
};

struct Vector3 {
    double x, y, z;

    Vector3& operator/=(double s)
    {
        x /= s; y /= s; z /= s;
        return *this;
    }
};

inline Vector3 operator-(const Point& a, const Point& b)
{
    return { a.x - b.x, a.y - b.y, a.z - b.z };
}

inline Point operator+(const Point& p, const Vector3& v)
{
    return { p.x + v.x, p.y + v.y, p.z + v.z };
}

inline Vector3 operator/(Vector3 v, double s)
{
    return v /= s;
}

inline double length(const Vector3& v)
{
    return std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
}

inline Vector3 operator*(Vector3 v, double s)
{
    return { v.x * s, v.y * s, v.z * s };
}

inline Vector3 operator*(double s, Vector3 v)
{
    return v * s;
}


// ================= Geometry =================

struct Wire {
    int startNode;
    int endNode;
    double radius;
    int segments;
};

struct Segment {
    Point start;
    Point end;
    Vector3 direction;   // normaliserad
    double length;
    int wireIndex;
};

class Geometry
{
public:
    // ... annat ...

    void debugPrintConnections(std::ostream& os = std::cout) const;

    static Geometry buildSimpleVerticalWire(
        int Nseg,
        double L,
        double a,
        int G = 1
        );

    static Geometry buildMininecInpAntenna();

    int segmentCount() const { return N_; }
    const std::vector<int>& W() const { return W_; }

    // ---- accessorer som EM-kärnan kräver ----
    const std::vector<double>& X() const { return X_; }
    const std::vector<double>& Y() const { return Y_; }
    const std::vector<double>& Z() const { return Z_; }

    const std::vector<double>& A() const { return A_; }
    const std::vector<double>& S() const { return S_; }

    const std::vector<std::array<int,2>>& J2() const { return J2_; }
private:
    Geometry() = default;

    void buildSegments();
    void buildConnections();

    int N_ = 0;

    std::vector<Point> points_;     // ersätter X_,Y_,Z_
    std::vector<Wire> wires_;
    std::vector<Segment> segments_;

    std::vector<std::array<int,2>> C_;
    std::vector<int> W_;

    std::vector<double> X_, Y_, Z_;
    std::vector<double> A_;
    std::vector<double> S_;
    std::vector<double> CA_, CB_, CG_;
    std::vector<std::array<int,2>> J2_;
    std::vector<std::vector<int>> connections_;


};

static Geometry buildSimpleVerticalWire(
    int Nseg,
    double L,
    double a,
    int G = 1
    );

static Geometry buildMininecInpAntenna();


#endif
