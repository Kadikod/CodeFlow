#pragma once

#include "core/ExecutionStep.h"

#include <vector>

namespace codeflow {

// Ordered snapshots produced by an algorithm. The UI only reads this object.
class ExecutionTrace {
public:
    void clear();
    void add(ExecutionStep step);

    int size() const noexcept;
    bool empty() const noexcept;

    // Returns nullptr when `index` is outside [0, size()). Never throws.
    const ExecutionStep* tryAt(int index) const noexcept;
    const std::vector<ExecutionStep>& steps() const noexcept;

private:
    std::vector<ExecutionStep> steps_;
};

}  // namespace codeflow
