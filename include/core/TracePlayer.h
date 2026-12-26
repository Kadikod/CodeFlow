#pragma once

#include "core/ExecutionTrace.h"

namespace codeflow {

// Qt-free cursor over a trace.
// Index 0 is the original input. The final index equals the operation count
// when algorithms follow that convention. Pointers from current() are valid
// until the next reset().
class TracePlayer {
public:
    TracePlayer() = default;
    explicit TracePlayer(ExecutionTrace trace);

    void reset(ExecutionTrace trace);
    void restart() noexcept;

    bool next();
    bool previous();

    int index() const noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    bool atEnd() const noexcept;

    const ExecutionStep* current() const noexcept;
    const ExecutionTrace& trace() const noexcept;

private:
    ExecutionTrace trace_;
    int index_ = 0;
};

}  // namespace codeflow
