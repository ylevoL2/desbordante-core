#pragma once

#include "core/algorithms/gtar/graph_description.h"

namespace algos::gtar {

std::vector<TimeInterval> Union(std::vector<TimeInterval> const& lhs,
                                std::vector<TimeInterval> const& rhs);

std::vector<TimeInterval> Intersect(std::vector<TimeInterval> const& lhs,
                                    std::vector<TimeInterval> const& rhs);

std::size_t CountMinOccurrences(std::vector<TimeInterval> const& lhs,
                             std::vector<TimeInterval> const& rhs, std::size_t delta_t);

}  // namespace algos::gtar