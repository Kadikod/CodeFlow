#include "ui/widgets/ExecutionToolbar.h"

#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QSlider>
#include <QHBoxLayout>

#include <algorithm>

namespace codeflow {
namespace {

struct SpeedChoice {
    int intervalMs;
    const char* label;
};

constexpr SpeedChoice kSpeeds[] = {
    {1000, "Very slow"},
    {500, "Slow"},
    {250, "Normal"},
    {100, "Fast"},
    {25, "Very fast"},
};

QPushButton* transportButton(const QString& label, const QString& tip, QWidget* parent) {
    auto* button = new QPushButton(label, parent);
    button->setToolTip(tip);
    button->setAccessibleName(label);
    button->setCursor(Qt::PointingHandCursor);
    return button;
}

}  // namespace

ExecutionToolbar::ExecutionToolbar(QWidget* parent)
    : QWidget(parent) {
    setObjectName(QStringLiteral("toolbar"));
    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(16, 10, 16, 10);
    layout->setSpacing(8);
    addButtons(layout);
    addSpeed(layout);
    layout->addStretch();
    addProgress(layout);
}

void ExecutionToolbar::addButtons(QHBoxLayout* layout) {
    auto* play = transportButton(tr("Play"), tr("Start playback (F5)"), this);
    auto* pause = transportButton(tr("Pause"), tr("Pause playback (F6)"), this);
    auto* previous = transportButton(tr("Previous"), tr("Move back one step (F7)"), this);
    auto* next = transportButton(tr("Next"), tr("Move forward one step (F8)"), this);
    auto* restart = transportButton(tr("Restart"), tr("Return to the original input (F9)"), this);
    layout->addWidget(play);
    layout->addWidget(pause);
    layout->addWidget(previous);
    layout->addWidget(next);
    layout->addWidget(restart);

    playbackText_ = new QLabel(tr("Paused"), this);
    playbackText_->setObjectName(QStringLiteral("muted"));
    layout->addWidget(playbackText_);

    connect(play, &QPushButton::clicked, this, &ExecutionToolbar::playRequested);
    connect(pause, &QPushButton::clicked, this, &ExecutionToolbar::pauseRequested);
    connect(previous, &QPushButton::clicked, this, &ExecutionToolbar::previousRequested);
    connect(next, &QPushButton::clicked, this, &ExecutionToolbar::nextRequested);
    connect(restart, &QPushButton::clicked, this, &ExecutionToolbar::restartRequested);
}

void ExecutionToolbar::addSpeed(QHBoxLayout* layout) {
    auto* speedLabel = new QLabel(tr("Speed"), this);
    speedLabel->setObjectName(QStringLiteral("muted"));
    layout->addWidget(speedLabel);

    speed_ = new QSlider(Qt::Horizontal, this);
    speed_->setRange(0, 4);
    speed_->setValue(2);
    speed_->setSingleStep(1);
    speed_->setPageStep(1);
    speed_->setTickPosition(QSlider::TicksBelow);
    speed_->setAccessibleName(tr("Playback speed"));
    speed_->setToolTip(tr("Delay between drawn steps. This is not the algorithm's own runtime."));
    speed_->setMinimumWidth(140);
    layout->addWidget(speed_);

    speedText_ = new QLabel(this);
    speedText_->setMinimumWidth(130);
    layout->addWidget(speedText_);
    connect(speed_, &QSlider::valueChanged, this, &ExecutionToolbar::emitSpeed);
    emitSpeed(speed_->value());
}

void ExecutionToolbar::addProgress(QHBoxLayout* layout) {
    stepText_ = new QLabel(tr("Step 0 / 0"), this);
    stepText_->setObjectName(QStringLiteral("stepLabel"));
    stepText_->setToolTip(tr("Step 0 is the original input. The second number is the final step index."));
    layout->addWidget(stepText_);

    progress_ = new QProgressBar(this);
    progress_->setTextVisible(false);
    progress_->setAccessibleName(tr("Execution progress"));
    progress_->setMinimumWidth(140);
    progress_->setMaximumWidth(220);
    layout->addWidget(progress_);
    setStepIndicator(0, 0);
}

void ExecutionToolbar::emitSpeed(int sliderIndex) {
    if (sliderIndex < 0 || sliderIndex >= 5) {
        sliderIndex = 2;
    }
    const SpeedChoice& choice = kSpeeds[sliderIndex];
    speedText_->setText(tr("%1 · %2 ms").arg(tr(choice.label)).arg(choice.intervalMs));
    emit intervalChanged(choice.intervalMs);
}

void ExecutionToolbar::setStepIndicator(int current, int last) {
    current = std::max(0, current);
    last = std::max(0, last);
    stepText_->setText(tr("Step %1 / %2").arg(current).arg(last));
    if (last <= 0) {
        progress_->setRange(0, 1);
        progress_->setValue(0);
        return;
    }
    progress_->setRange(0, last);
    progress_->setValue(std::min(current, last));
}

void ExecutionToolbar::setPlaybackText(const QString& text) {
    playbackText_->setText(text);
}

}  // namespace codeflow
