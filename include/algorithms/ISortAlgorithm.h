#pragma once

#include "core/ExecutionTrace.h"

#include <cstdint>
#include <string_view>
#include <vector>

namespace codeflow {

enum class SortOrder {
    Ascending,
    Descending
};

// Strategy interface for every sorting algorithm.
// Implementations return a trace. They do not draw widgets or sleep.
class ISortAlgorithm {
public:
    virtual ~ISortAlgorithm() = default;

    virtual std::string_view name() const = 0;
    virtual ExecutionTrace run(const std::vector<std::int32_t>& input, SortOrder order) const = 0;
};

}  // namespace codeflow
