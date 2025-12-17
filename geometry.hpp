#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <vector>
#include <cmath>
#include "vector.hpp"

class Geometry
{
public:
    void addWire(
        const Point& p1,
        const Point& p2,
        int segments,
        double radius
        );

    void build();  // motsvarar hela blocket 1150–1362

    const std::vector<Segment>& segments() const { return segments_; }

    std::size_t segmentCount() const;

private:
    std::vector<Wire> wires_;
    std::vector<Segment> segments_;

    void computeDirections();
    void buildSegments();
    void buildConnections();
};

#endif // GEOMETRY_HPP
