#include "time_intervals.h"

#include <cassert>

namespace algos::gtar {

namespace {

void AppendInterval(std::vector<TimeInterval>& result, TimeInterval const& interval) {
    if (!result.empty() && result.back().end + 1 >= interval.start) {
        result.back().end = std::max(result.back().end, interval.end);
    } else {
        result.push_back(interval);
    }
}

}  // namespace

std::vector<TimeInterval> Union(std::vector<TimeInterval> const& lhs,
                                std::vector<TimeInterval> const& rhs) {
    std::vector<TimeInterval> result;

    std::size_t i = 0, j = 0;
    while (i < lhs.size() || j < rhs.size()) {
        if (i == lhs.size()) {
            AppendInterval(result, rhs[j]);
            j++;
        } else if (j == rhs.size()) {
            AppendInterval(result, lhs[i]);
            i++;
        } else {
            auto const& early = (lhs[i].start < rhs[j].start) ? lhs[i++] : rhs[j++];
            AppendInterval(result, early);
        }
    }

    return result;
}

std::vector<TimeInterval> Intersect(std::vector<TimeInterval> const& lhs,
                                    std::vector<TimeInterval> const& rhs) {
    std::vector<TimeInterval> result;

    std::size_t i = 0, j = 0;
    while (i < lhs.size() && j < rhs.size()) {
        auto const& cur_lhs = lhs[i];
        auto const& cur_rhs = rhs[j];

        auto start = std::max(cur_lhs.start, cur_rhs.start);
        auto end = std::min(cur_lhs.end, cur_rhs.end);
        if (start <= end) {
            AppendInterval(result, TimeInterval{start, end});
        }
        if (cur_lhs.end <= cur_rhs.end) i++;
        if (cur_rhs.end <= cur_lhs.end) j++;
    }

    return result;
}

std::size_t CountMinOccurrences(std::vector<TimeInterval> const& lhs,
                             std::vector<TimeInterval> const& rhs, std::size_t delta_t) {
    std::size_t count = 0;

    std::size_t i = 0, j = 0;
    while (i < lhs.size() && j < rhs.size()) {
        auto const& cur_lhs = lhs[i];
        auto const& cur_rhs = rhs[j];

        auto start = std::max(cur_lhs.start, cur_rhs.start);
        auto end = std::min(cur_lhs.end, cur_rhs.end);
        if (start <= end) {
            count += end - start + 1;
            if (cur_lhs.end <= cur_rhs.end) i++;
            if (cur_rhs.end <= cur_lhs.end) j++;
        } else if (cur_rhs.end < cur_lhs.start) {
            // consequent cannot precede antecedent
            j++;
        } else {
            bool within_delta = (cur_lhs.end + delta_t >= cur_rhs.start);
            bool no_closer_lhs = (i + 1 >= lhs.size()) || (lhs[i + 1].start > cur_rhs.start);
            if (within_delta && no_closer_lhs) {
                count++;
            }

            i++;
        }
    }

    return count;
}

}  // namespace algos::gtar