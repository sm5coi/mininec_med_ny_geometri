#include "geometry.hpp"
#include <unordered_map>
#include <algorithm>
#include <iostream>

void Geometry::buildSegments()
{
    segments_.clear();

    // ===== Wire 1: vertikal =====
    {
        int wire = 1;
        int N = 10;
        double dz = 0.25 / N;

        int prevNode = 1;
        int nextNode = 2;

        for (int i = 0; i < N; ++i) {
            double z = (i + 0.5) * dz;

            Segment s;
            s.center = {0.0, 0.0, z};
            s.length = dz;
            s.wire   = wire;
            s.n1     = prevNode;
            s.n2     = nextNode;

            segments_.push_back(s);

            prevNode = nextNode;
            ++nextNode;
        }
    }

    // ===== Wire 2: horisontell =====
    {
        int wire = 2;
        int N = 10;
        double dx = 0.25 / N;

        // 🔴 VIKTIGT: dela nod med sista segmentet i wire 1
        int prevNode = segments_.back().n2;
        int nextNode = prevNode + 1;

        for (int i = 0; i < N; ++i) {
            double x = (i + 0.5) * dx;

            Segment s;
            s.center = {x, 0.0, 0.25};
            s.length = dx;
            s.wire   = wire;
            s.n1     = prevNode;
            s.n2     = nextNode;

            segments_.push_back(s);

            prevNode = nextNode;
            ++nextNode;
        }
    }

    buildConnections();
}


void Geometry::buildConnections()
{
    const int N = segmentCount();

    connections_.clear();
    connections_.resize(N + 1);

    // nod → segmentlista
    std::unordered_map<int, std::vector<int>> nodeToSegments;

    for (int s = 1; s <= N; ++s) {
        const Segment& seg = segments_[s - 1];
        nodeToSegments[seg.n1].push_back(s);
        nodeToSegments[seg.n2].push_back(s);
    }

    for (int s = 1; s <= N; ++s) {
        const Segment& seg = segments_[s - 1];

        for (int n : {seg.n1, seg.n2}) {
            for (int other : nodeToSegments[n]) {
                if (other != s)
                    connections_[s].push_back(other);
            }
        }

        std::sort(connections_[s].begin(), connections_[s].end());
        connections_[s].erase(
            std::unique(connections_[s].begin(), connections_[s].end()),
            connections_[s].end()
            );
    }
}

void Geometry::debugPrintConnections(std::ostream& os) const
{
    os << "\n=== Geometry connection list ===\n";
    os << "Total segments: " << segmentCount() << "\n\n";

    for (int s = 1; s <= segmentCount(); ++s) {
        os << "Segment " << s << ": ";

        if (connections_[s].empty()) {
            os << "no connections";
        } else {
            os << "connected to ";
            for (int c : connections_[s])
                os << c << " ";
        }
        os << "\n";
    }
    os << "================================\n";
}

