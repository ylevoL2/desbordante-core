#pragma once

#include <string>
#include <vector>

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graph_selectors.hpp>

namespace algos::gtar {

struct TimeInterval {
    unsigned start;
    unsigned end;
};

struct VertexProperties {
    std::size_t id;
    std::string label;
};

struct EdgeProperties {
    std::string label;
    std::vector<TimeInterval> timestamps;
};

using graph_t = boost::adjacency_list<boost::vecS, boost::vecS, boost::bidirectionalS,
                                      VertexProperties, EdgeProperties>;
using vertex_t = boost::graph_traits<graph_t>::vertex_descriptor;
using edge_t = boost::graph_traits<graph_t>::edge_descriptor;

}  // namespace algos::gtar