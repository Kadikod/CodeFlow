#include "core/ExecutionController.h"

#include <gtest/gtest.h>

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QEventLoop>

#include <string>

namespace {

codeflow::ExecutionTrace sampleTrace() {
    codeflow::ExecutionTrace trace;
    for (int value = 0; value < 4; ++value) {
        codeflow::ExecutionStep step;
        step.operation = value == 0 ? codeflow::OperationType::Initial : codeflow::OperationType::Compare;
        step.description = "snapshot " + std::to_string(value);
        codeflow::ArrayState array;
        array.values = {value, 4 - value};
        step.array = array;
        step.comparisons = value;
        trace.add(std::move(step));
    }
    return trace;
}

void playToEnd(codeflow::ExecutionController& controller) {
    controller.setIntervalMs(15);
    controller.play();
    QElapsedTimer timer;
    timer.start();
    while (controller.playing() && timer.elapsed() < 2000) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    }
}

TEST(PlaybackFlowTest, ManualAndAutomaticPlaybackReadTheSameSnapshots) {
    codeflow::ExecutionController controller;
    controller.setTrace(sampleTrace());
    ASSERT_EQ(controller.player().current()->array->values.at(0), 0);

    controller.nextStep();
    EXPECT_EQ(controller.player().index(), 1);
    EXPECT_EQ(controller.player().current()->comparisons, 1);

    controller.nextStep();
    controller.previousStep();
    EXPECT_EQ(controller.player().index(), 1);
    EXPECT_EQ(controller.player().current()->array->values, (std::vector<std::int32_t>{1, 3}));

    controller.restart();
    EXPECT_EQ(controller.player().current()->description, "snapshot 0");

    playToEnd(controller);
    EXPECT_FALSE(controller.playing());
    EXPECT_EQ(controller.player().index(), 3);
    EXPECT_EQ(controller.player().current()->array->values.at(0), 3);

    controller.restart();
    playToEnd(controller);
    EXPECT_EQ(controller.player().index(), 3);
    EXPECT_EQ(controller.player().current()->description, "snapshot 3");
    EXPECT_EQ(controller.player().trace().tryAt(0)->description, "snapshot 0");
}

}  // namespace
