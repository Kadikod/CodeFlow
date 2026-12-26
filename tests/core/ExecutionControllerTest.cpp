#include "core/ExecutionController.h"

#include <gtest/gtest.h>

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QTimer>

#include <string>

namespace {

codeflow::ExecutionTrace sampleTrace() {
    codeflow::ExecutionTrace trace;
    for (int value = 0; value < 3; ++value) {
        codeflow::ExecutionStep step;
        step.description = "state " + std::to_string(value);
        codeflow::ArrayState array;
        array.values = {value};
        step.array = array;
        trace.add(std::move(step));
    }
    return trace;
}

void waitUntilStopped(codeflow::ExecutionController& controller) {
    QElapsedTimer timer;
    timer.start();
    while (controller.playing() && timer.elapsed() < 2000) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    }
}

TEST(ExecutionControllerTest, PlaybackStopsAtTheFinalStep) {
    codeflow::ExecutionController controller;
    controller.setTrace(sampleTrace());
    controller.setIntervalMs(15);
    EXPECT_EQ(controller.player().index(), 0);

    controller.play();
    ASSERT_TRUE(controller.playing());
    waitUntilStopped(controller);

    EXPECT_FALSE(controller.playing());
    EXPECT_EQ(controller.player().index(), 2);
    ASSERT_NE(controller.player().current(), nullptr);
    EXPECT_EQ(controller.player().current()->description, "state 2");
}

TEST(ExecutionControllerTest, PauseKeepsTheCurrentStep) {
    codeflow::ExecutionController controller;
    controller.setTrace(sampleTrace());
    controller.setIntervalMs(5000);
    controller.play();
    ASSERT_TRUE(controller.playing());
    controller.pause();
    EXPECT_FALSE(controller.playing());
    const int pausedAt = controller.player().index();

    QEventLoop loop;
    QTimer::singleShot(40, &loop, &QEventLoop::quit);
    loop.exec();

    EXPECT_EQ(controller.player().index(), pausedAt);
    EXPECT_FALSE(controller.playing());
}

TEST(ExecutionControllerTest, PlayResumesAndReplacingTheTraceStopsPlayback) {
    codeflow::ExecutionController controller;
    controller.setTrace(sampleTrace());
    controller.setIntervalMs(5000);
    controller.play();
    controller.pause();
    controller.setIntervalMs(15);
    controller.play();
    ASSERT_TRUE(controller.playing());
    waitUntilStopped(controller);
    EXPECT_EQ(controller.player().index(), 2);

    controller.restart();
    EXPECT_EQ(controller.player().index(), 0);
    EXPECT_FALSE(controller.playing());

    controller.setIntervalMs(5000);
    controller.play();
    ASSERT_TRUE(controller.playing());

    codeflow::ExecutionTrace replacement;
    codeflow::ExecutionStep step;
    step.description = "replacement";
    replacement.add(std::move(step));
    controller.setTrace(std::move(replacement));

    EXPECT_FALSE(controller.playing());
    EXPECT_EQ(controller.player().size(), 1);
    EXPECT_EQ(controller.player().index(), 0);
    EXPECT_EQ(controller.player().current()->description, "replacement");
}

TEST(ExecutionControllerTest, EmptyTraceAndIgnoredIntervalAreSafe) {
    codeflow::ExecutionController controller;
    controller.play();
    controller.pause();
    controller.nextStep();
    controller.previousStep();
    controller.restart();
    EXPECT_FALSE(controller.playing());
    EXPECT_EQ(controller.player().current(), nullptr);

    EXPECT_EQ(controller.intervalMs(), 250);
    controller.setIntervalMs(0);
    controller.setIntervalMs(-5);
    EXPECT_EQ(controller.intervalMs(), 250);
    controller.setIntervalMs(25);
    EXPECT_EQ(controller.intervalMs(), 25);
}

}  // namespace
