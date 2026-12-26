#include "core/ExecutionController.h"

namespace codeflow {

ExecutionController::ExecutionController(QObject* parent)
    : QObject(parent) {
    timer_.setTimerType(Qt::PreciseTimer);
    connect(&timer_, &QTimer::timeout, this, &ExecutionController::onTick);
}

void ExecutionController::setTrace(ExecutionTrace trace) {
    timer_.stop();
    player_.reset(std::move(trace));
    emit stateChanged();
}

void ExecutionController::play() {
    if (timer_.isActive() || player_.size() <= 1 || player_.atEnd()) {
        return;
    }
    timer_.setInterval(intervalMs_);
    timer_.start();
    emit stateChanged();
}

void ExecutionController::pause() {
    if (!timer_.isActive()) {
        return;
    }
    timer_.stop();
    emit stateChanged();
}

void ExecutionController::nextStep() {
    if (!player_.next()) {
        return;
    }
    const bool done = player_.atEnd();
    if (done) {
        timer_.stop();
    }
    emit stateChanged();
    if (done) {
        emit playbackFinished();
    }
}

void ExecutionController::previousStep() {
    if (!player_.previous()) {
        return;
    }
    emit stateChanged();
}

void ExecutionController::restart() {
    timer_.stop();
    player_.restart();
    emit stateChanged();
}

void ExecutionController::setIntervalMs(int intervalMs) {
    if (intervalMs <= 0) {
        return;
    }
    intervalMs_ = intervalMs;
    if (timer_.isActive()) {
        timer_.setInterval(intervalMs_);
    }
}

bool ExecutionController::playing() const {
    return timer_.isActive();
}

int ExecutionController::intervalMs() const {
    return intervalMs_;
}

const TracePlayer& ExecutionController::player() const {
    return player_;
}

void ExecutionController::onTick() {
    if (!player_.next()) {
        timer_.stop();
        emit stateChanged();
        emit playbackFinished();
        return;
    }
    const bool done = player_.atEnd();
    if (done) {
        timer_.stop();
    }
    emit stateChanged();
    if (done) {
        emit playbackFinished();
    }
}

}  // namespace codeflow
