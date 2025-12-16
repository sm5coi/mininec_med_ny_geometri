#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#pragma once

#include <iostream>
#include <vector>
#include <array>
#include <ostream>

struct Point {
    double x, y, z;
};

struct Segment {
    Point center;     // mittpunkt
    double length;    // segmentlängd
    int wire;         // wire-index (1-baserad)
    int n1, n2;       // nodindex (1-baserade)
};

class Geometry
{
public:
    Geometry() = default;

    void buildLAntenna();   // du har redan denna
    void buildSegments();   // Steg 1 + 2
    void buildConnections();

    int segmentCount() const { return static_cast<int>(segments_.size()); }

    void debugPrintConnections(std::ostream& os = std::cout) const;

    const std::vector<Segment>& segments() const { return segments_; }

private:
    std::vector<Segment> segments_;

    // connections_[s] = lista av segment som är kopplade till s
    // 1-baserad indexering: connections_[0] oanvänd
    std::vector<std::vector<int>> connections_;
};


#endif // GEOMETRY_HPP
