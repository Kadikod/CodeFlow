#pragma once

#include "core/TracePlayer.h"

#include <QObject>
#include <QTimer>

namespace codeflow {

// Plays a trace on the GUI thread with QTimer.
// It does not know which algorithm produced the trace.
class ExecutionController : public QObject {
    Q_OBJECT

public:
    explicit ExecutionController(QObject* parent = nullptr);

    void setTrace(ExecutionTrace trace);
    void play();
    void pause();
    void nextStep();
    void previousStep();
    void restart();

    // Ignores non-positive values. The slider passes 1000, 500, 250, 100, or 25.
    void setIntervalMs(int intervalMs);

    bool playing() const;
    int intervalMs() const;
    const TracePlayer& player() const;

signals:
    void stateChanged();
    void playbackFinished();

private:
    void onTick();

    TracePlayer player_;
    QTimer timer_;
    int intervalMs_ = 250;
};

}  // namespace codeflow
