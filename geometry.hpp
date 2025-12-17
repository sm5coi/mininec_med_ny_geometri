#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <vector>
#include <cmath>
#include "vector.hpp"

class Geometry
{
public:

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

    void addWire(
        const Point& p1,
        const Point& p2,
        int segments,
        double radius
        );

    void build();  // motsvarar hela blocket 1150–1362

    const std::vector<Segment>& segments() const { return segments_; }

    const std::vector<int>& connections(int segmentIndex) const;

    std::size_t segmentCount() const;

private:
    std::vector<Wire> wires_;
    std::vector<Segment> segments_;

    void computeDirections();
    void buildSegments();
    void buildConnections();

    std::vector<std::vector<int>> connections_;
};

#endif // GEOMETRY_HPP
