#pragma once

#include "core/ExecutionTrace.h"

#include <cstdint>
#include <string_view>
#include <vector>

namespace codeflow {

struct SearchOutput {
    bool found = false;
    int index = -1;
    ExecutionTrace trace;
};

// Strategy interface for Linear Search and Binary Search.
// Binary Search must not sort the caller's array inside run().
class ISearchAlgorithm {
public:
    virtual ~ISearchAlgorithm() = default;

    virtual std::string_view name() const = 0;
    virtual SearchOutput run(const std::vector<std::int32_t>& input, std::int32_t target) const = 0;
};

}  // namespace codeflow
