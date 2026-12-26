#include "core/ExecutionTrace.h"

namespace codeflow {

void ExecutionTrace::clear() {
    steps_.clear();
}

void ExecutionTrace::add(ExecutionStep step) {
    step.stepNumber = size();
    steps_.push_back(std::move(step));
}

int ExecutionTrace::size() const noexcept {
    return static_cast<int>(steps_.size());
}

bool ExecutionTrace::empty() const noexcept {
    return steps_.empty();
}

const ExecutionStep* ExecutionTrace::tryAt(int index) const noexcept {
    if (index < 0 || index >= size()) {
        return nullptr;
    }
    return &steps_[static_cast<std::size_t>(index)];
}

const std::vector<ExecutionStep>& ExecutionTrace::steps() const noexcept {
    return steps_;
}

}  // namespace codeflow
