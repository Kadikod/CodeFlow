#pragma once

#include <QWidget>

class QHBoxLayout;
class QLabel;
class QProgressBar;
class QSlider;

namespace codeflow {

// Transport controls shared by every future visualization.
class ExecutionToolbar : public QWidget {
    Q_OBJECT

public:
    explicit ExecutionToolbar(QWidget* parent = nullptr);

    void setStepIndicator(int current, int last);
    void setPlaybackText(const QString& text);

signals:
    void playRequested();
    void pauseRequested();
    void previousRequested();
    void nextRequested();
    void restartRequested();
    void intervalChanged(int intervalMs);

private:
    void addButtons(QHBoxLayout* layout);
    void addSpeed(QHBoxLayout* layout);
    void addProgress(QHBoxLayout* layout);
    void emitSpeed(int sliderIndex);

    QLabel* playbackText_ = nullptr;
    QLabel* speedText_ = nullptr;
    QLabel* stepText_ = nullptr;
    QSlider* speed_ = nullptr;
    QProgressBar* progress_ = nullptr;
};

}  // namespace codeflow
