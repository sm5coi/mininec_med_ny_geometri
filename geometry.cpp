#include <unordered_map>
#include "geometry.hpp"
#include <cmath>

void Geometry::debugPrintConnections(std::ostream& os) const
{
    os << "\n=== Geometry connection list ===\n";
    os << "Total segments: " << N_ << "\n\n";

    for (int s = 1; s <= N_; ++s) {
        int n1 = C_[s][0];
        int n2 = C_[s][1];

        os << "Segment " << s
           << " (nodes " << n1 << "–" << n2 << "): ";

        if (connections_[s].empty()) {
            os << "no connections";
        } else {
            os << "connected to segments ";
            for (int other : connections_[s]) {
                os << other << " ";
            }
        }
        os << "\n";
    }

    os << "================================\n";
}


Geometry Geometry::buildSimpleVerticalWire(int Nseg, double L, double a, int G)
{
    Geometry geom;

    // 1-baserad nodlista
    geom.X_ = {0.0, 0.0};
    geom.Y_ = {0.0, 0.0};
    geom.Z_ = {0.0, L};

    geom.wires_.push_back({1, 2, a, static_cast<int>(Nseg)});

    geom.buildSegments();
    return geom;
}

Geometry Geometry::buildMininecInpAntenna()
{
    Geometry geom;
     int Nseg = 10;
    double a = 0.004;

    // 1-baserad nodlista
    geom.X_ = {0.0, 0.0, 0.0};
    geom.Y_ = {0.0, 0.0, 0.309};
    geom.Z_ = {0.0, 0.191, 0.191};

    geom.wires_.push_back({ 1, 2, a, 4});
    geom.wires_.push_back({ 2, 3, a, 6});

    geom.buildSegments();

    return geom;
}

void Geometry::buildSegments()
{
    X_.clear(); Y_.clear(); Z_.clear();
    A_.clear(); S_.clear();
    CA_.clear(); CB_.clear(); CG_.clear();
    J2_.clear();
    C_.clear();
    W_.clear();

    N_ = 0;

    for (size_t w = 0; w < wires_.size(); ++w) {
        const Wire& wire = wires_[w];

        int n1 = wire.startNode - 1;
        int n2 = wire.endNode - 1;

        double x1 = X_[n1];
        double y1 = Y_[n1];
        double z1 = Z_[n1];

        double x2 = X_[n2];
        double y2 = Y_[n2];
        double z2 = Z_[n2];

        double dx = x2 - x1;
        double dy = y2 - y1;
        double dz = z2 - z1;

        double L = std::sqrt(dx*dx + dy*dy + dz*dz);
        double ux = dx / L;
        double uy = dy / L;
        double uz = dz / L;

        double segLen = L / wire.segments;

        int firstSeg = N_ + 1;

        for (int i = 0; i < wire.segments; ++i) {
            ++N_;

            X_.push_back(x1 + (i + 0.5) * segLen * ux);
            Y_.push_back(y1 + (i + 0.5) * segLen * uy);
            Z_.push_back(z1 + (i + 0.5) * segLen * uz);

            A_.push_back(wire.radius);
            S_.push_back(segLen);

            CA_.push_back(ux);
            CB_.push_back(uy);
            CG_.push_back(uz);

            W_.push_back(static_cast<int>(w) + 1);
            C_.push_back({0, 0});
        }

        J2_.push_back({ firstSeg, N_ });
    }

    buildConnections();
}

void Geometry::buildConnections()
{
    connections_.clear();
    connections_.resize(N_ + 1);

    std::unordered_map<int, std::vector<int>> nodeToSegments;

    for (int s = 1; s <= N_; ++s) {
        int w = segments_[s-1].wireIndex;
        nodeToSegments[w].push_back(s);
    }

    for (int s = 1; s <= N_; ++s) {
        int w = segments_[s-1].wireIndex;
        for (int other : nodeToSegments[w]) {
            if (other != s)
                connections_[s].push_back(other);
        }
    }
}

