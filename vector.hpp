#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <cmath>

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

struct Wire
{
    Point p1;        // X1,Y1,Z1
    Point p2;        // X2,Y2,Z2
    int segments;    // S1
    double radius;   // A(I)

    Vector3 dir;     // (CA,CB,CG)
    double segLen;   // S(I)
};

struct Segment {
    Point center;
    double length;
    double radius;    // <-- behövs här
    int wire;
    int n1, n2;
    Vector3 direction;
};



#endif // VECTOR_HPP
