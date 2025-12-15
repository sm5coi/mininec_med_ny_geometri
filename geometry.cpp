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
    geom.G_ = G;

    // 1-baserad nodlista
    geom.X_ = {0.0, 0.0};
    geom.Y_ = {0.0, 0.0};
    geom.Z_ = {0.0, L};

    geom.wires_.push_back({
        1, 2, a, Nseg
    });

    geom.buildSegments();
    return geom;
}

Geometry Geometry::buildMininecInpAntenna()
{
    Geometry geom;
    geom.G_ = 1;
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
    N_ = 0;

    for (size_t w = 0; w < wires_.size(); ++w) {
        const Wire& wire = wires_[w];

        int n1 = wire.startNode - 1;
        int n2 = wire.endNode - 1;
        int ns = wire.segments;

        double dx = (X_[n2] - X_[n1]) / ns;
        double dy = (Y_[n2] - Y_[n1]) / ns;
        double dz = (Z_[n2] - Z_[n1]) / ns;

        J2_.push_back({N_ + 1, N_ + ns});

        for (int i = 0; i < ns; ++i) {
            ++N_;

            C_.push_back({n1, n2});
            W_.push_back(static_cast<int>(w) + 1);
            A_.push_back(wire.radius);

            double len = std::sqrt(dx*dx + dy*dy + dz*dz);
            S_.push_back(len);

            CA_.push_back(dx / len);
            CB_.push_back(dy / len);
            CG_.push_back(dz / len);
        }
    }

    buildConnections();
}

void Geometry::buildConnections()
{
    // connections_[0] ignoreras (1-baserad)
    connections_.clear();
    connections_.resize(N_ + 1);

    // För varje nod: lista av segment som använder noden
    std::unordered_map<int, std::vector<int>> nodeToSegments;

    for (int s = 1; s <= N_; ++s) {
        int n1 = C_[s][0];
        int n2 = C_[s][1];
        nodeToSegments[n1].push_back(s);
        nodeToSegments[n2].push_back(s);
    }

    // Bygg connections per segment
    for (int s = 1; s <= N_; ++s) {
        int n1 = C_[s][0];
        int n2 = C_[s][1];

        auto& list1 = nodeToSegments[n1];
        auto& list2 = nodeToSegments[n2];

        for (int other : list1) {
            if (other != s)
                connections_[s].push_back(other);
        }
        for (int other : list2) {
            if (other != s)
                connections_[s].push_back(other);
        }

        // Ta bort dubbletter
        std::sort(connections_[s].begin(), connections_[s].end());
        connections_[s].erase(
            std::unique(connections_[s].begin(), connections_[s].end()),
            connections_[s].end()
            );
    }
}

