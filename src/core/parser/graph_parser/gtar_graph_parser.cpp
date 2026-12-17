#include <cctype>
#include <charconv>
#include <fstream>
#include <stdexcept>
#include <unordered_map>

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graphviz.hpp>

#include "core/algorithms/gtar/graph_description.h"
#include "core/parser/graph_parser/graph_parser.h"

using namespace algos::gtar;

namespace parser::graph_parser::gtar {

namespace {

std::vector<unsigned> ParseTimestamps(std::string const& string) {
    std::vector<unsigned> result;
    auto cur = string.data();
    auto const end = string.data() + string.size();

    auto skip_spaces = [&] {
        while (cur < end && std::isspace(static_cast<unsigned char>(*cur))) {
            ++cur;
        }
    };

    skip_spaces();
    while (cur < end) {
        unsigned timestamp = 0;
        auto [next, ec] = std::from_chars(cur, end, timestamp);
        if (ec != std::errc{}) {
            throw std::runtime_error("DOT parser: timestamp is not a valid unsigned integer: " +
                                     string);
        }
        result.push_back(timestamp);
        cur = next;
        skip_spaces();
    }

    return result;
}

}  // namespace

graph_t ReadGraph(std::istream& stream) {
    graph_t result;

    std::unordered_map<vertex_t, std::string> node_ids;
    auto const node_id_pm = boost::make_assoc_property_map(node_ids);

    std::map<edge_t, std::string> edge_timestamps;
    auto const edge_timestamps_pm = boost::make_assoc_property_map(edge_timestamps);

    boost::dynamic_properties dp(boost::ignore_other_properties);
    dp.property("node_id", node_id_pm);
    dp.property("label", boost::get(&VertexProperties::label, result));
    dp.property("label", boost::get(&EdgeProperties::label, result));
    dp.property("timestamps", edge_timestamps_pm);

    boost::read_graphviz(stream, result, dp, "node_id");

    for (auto vertex : boost::make_iterator_range(boost::vertices(result))) {
        // TODO: check for empty labels ??
        auto it = node_ids.find(vertex);
        if (it == node_ids.end()) {
            throw std::runtime_error("DOT parser: missing node_id for a vertex");
        }

        std::size_t parsed_id = 0;
        std::string const& raw_id = it->second;
        auto [ptr, ec] = std::from_chars(raw_id.data(), raw_id.data() + raw_id.size(), parsed_id);
        if (ec != std::errc{} || ptr != raw_id.data() + raw_id.size()) {
            throw std::runtime_error("DOT parser: node_id is not a valid unsigned integer: " +
                                     raw_id);
        }
        result[vertex].id = parsed_id;
    }

    for (auto edge : boost::make_iterator_range(boost::edges(result))) {
        // TODO: check for empty labels ??
        auto it = edge_timestamps.find(edge);
        if (it == edge_timestamps.end()) {
            throw std::runtime_error("DOT parser: missing timestamps for an edge");
        }

        std::string const& raw_timestamps = it->second;
        std::vector<unsigned> timestamps = ParseTimestamps(raw_timestamps);
        if (timestamps.size() % 2 != 0 || timestamps.empty()) {
            throw std::runtime_error("DOT parser: uneven or zero number of timestamps: " +
                                     raw_timestamps);
        }

        auto& intervals = result[edge].timestamps;
        intervals.reserve(timestamps.size() / 2);
        for (std::size_t i = 0; i < timestamps.size(); i += 2) {
            TimeInterval interval{.start = timestamps[i], .end = timestamps[i + 1]};
            if (interval.start > interval.end ||
                (!intervals.empty() &&
                 intervals.back().end >= interval.start)) {  // TODO:  допустимы ли стыкующиеся
                                                             // интервалы типа [1, 5] [5, 10] ??
                throw std::runtime_error("DOT parser: incorrect timestamps order: " +
                                         raw_timestamps);
            }

            result[edge].timestamps.push_back(interval);
        }
    }

    return result;
}

graph_t ReadGraph(std::filesystem::path const& path) {
    std::ifstream f(path);
    return ReadGraph(f);
}

}  // namespace parser::graph_parser::gtar