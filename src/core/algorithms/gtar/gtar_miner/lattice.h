#pragma once

#include <unordered_map>
#include <vector>

#include "core/algorithms/gtar/graph_description.h"

namespace algos::gtar {

using Match = std::unordered_map<vertex_t, std::vector<TimeInterval>>;  // for a single vertex
using PatternMatches = std::vector<Match>;

struct Lattice {
    struct Node {
        unsigned level;
        graph_t pattern;
        PatternMatches matches;
        double support;

        std::vector<std::size_t> parents;
        std::vector<std::size_t> children;
    };

    std::vector<Node> nodes;
    std::vector<std::vector<std::size_t>>
            nodes_by_level;  // level -> nodes on this level (indecies in the field above)
};

}  // namespace algos::gtar