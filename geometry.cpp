#include "geometry.hpp"


void Geometry::addWire(
    const Point& p1,
    const Point& p2,
    int segments,
    double radius
    )
{
    Wire w;
    w.p1 = p1;
    w.p2 = p2;
    w.segments = segments;
    w.radius = radius;
    wires_.push_back(w);
}

std::size_t Geometry::segmentCount() const
{
    return segments_.size();
}

void Geometry::computeDirections()
{
    for (auto& w : wires_) {
        Vector3 d {
            w.p2.x - w.p1.x,
            w.p2.y - w.p1.y,
            w.p2.z - w.p1.z
        };

        double L = std::sqrt(d.x*d.x + d.y*d.y + d.z*d.z);

        w.dir = { d.x / L, d.y / L, d.z / L };
        w.segLen = L / w.segments;
    }
}

void Geometry::buildSegments()
{
    int wireIndex = 1;

    for (const auto& w : wires_) {

        for (int i = 0; i < w.segments; ++i) {

            double t = (i + 0.5) * w.segLen;

            Point c {
                w.p1.x + w.dir.x * t,
                w.p1.y + w.dir.y * t,
                w.p1.z + w.dir.z * t
            };

            Segment s;
            s.center = c;
            s.direction = w.dir;
            s.length = w.segLen;
            s.radius = w.radius;
            s.wire = wireIndex;

            // connections fylls i senare
            s.n1 = 0;
            s.n2 = 0;

            segments_.push_back(s);
        }

        wireIndex++;
    }
}

void Geometry::buildConnections()
{
    const double eps = 1e-9;

    for (size_t i = 0; i < segments_.size(); ++i) {
        for (size_t j = 0; j < segments_.size(); ++j) {
            if (i == j) continue;

            Vector3 d {
                segments_[i].center.x - segments_[j].center.x,
                segments_[i].center.y - segments_[j].center.y,
                segments_[i].center.z - segments_[j].center.z
            };

            double R = std::sqrt(d.x*d.x + d.y*d.y + d.z*d.z);

            if (R < eps) {
                segments_[i].n1 = static_cast<int>(j) + 1;
            }
        }
    }
}

void Geometry::build()
{
    computeDirections();
    buildSegments();
    buildConnections();
}

const std::vector<int>& Geometry::connections(int segmentIndex) const
{
    return connections_[segmentIndex];
}
