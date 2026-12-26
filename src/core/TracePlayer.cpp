#include "core/TracePlayer.h"

namespace codeflow {

TracePlayer::TracePlayer(ExecutionTrace trace) {
    reset(std::move(trace));
}

void TracePlayer::reset(ExecutionTrace trace) {
    trace_ = std::move(trace);
    index_ = 0;
}

void TracePlayer::restart() noexcept {
    index_ = 0;
}

bool TracePlayer::next() {
    if (empty() || atEnd()) {
        return false;
    }
    ++index_;
    return true;
}

bool TracePlayer::previous() {
    if (index_ <= 0) {
        return false;
    }
    --index_;
    return true;
}

int TracePlayer::index() const noexcept {
    return index_;
}

int TracePlayer::size() const noexcept {
    return trace_.size();
}

bool TracePlayer::empty() const noexcept {
    return trace_.empty();
}

bool TracePlayer::atEnd() const noexcept {
    return empty() || index_ >= size() - 1;
}

const ExecutionStep* TracePlayer::current() const noexcept {
    return trace_.tryAt(index_);
}

const ExecutionTrace& TracePlayer::trace() const noexcept {
    return trace_;
}

}  // namespace codeflow
