#include "core/TracePlayer.h"

#include <gtest/gtest.h>

#include <string>

namespace {

codeflow::ExecutionTrace sampleTrace() {
    codeflow::ExecutionTrace trace;
    for (int value = 0; value < 3; ++value) {
        codeflow::ExecutionStep step;
        step.operation = value == 0 ? codeflow::OperationType::Initial : codeflow::OperationType::Swap;
        step.title = "Recorded step";
        step.description = "state " + std::to_string(value);
        codeflow::ArrayState array;
        array.values = {value, 10 + value};
        step.array = array;
        step.comparisons = value;
        trace.add(std::move(step));
    }
    return trace;
}

TEST(TracePlayerTest, EmptyTraceDoesNotTouchAnInvalidIndex) {
    codeflow::TracePlayer player;
    EXPECT_TRUE(player.empty());
    EXPECT_EQ(player.current(), nullptr);
    EXPECT_EQ(player.trace().tryAt(0), nullptr);
    EXPECT_EQ(player.trace().tryAt(-1), nullptr);
    EXPECT_FALSE(player.next());
    EXPECT_FALSE(player.previous());
    player.restart();
    EXPECT_EQ(player.index(), 0);
    EXPECT_EQ(player.current(), nullptr);
}

TEST(TracePlayerTest, NextAndPreviousMoveOneSnapshot) {
    codeflow::TracePlayer player(sampleTrace());
    ASSERT_NE(player.current(), nullptr);
    EXPECT_EQ(player.index(), 0);
    EXPECT_EQ(player.current()->stepNumber, 0);
    EXPECT_EQ(player.current()->description, "state 0");
    EXPECT_EQ(player.current()->array->values.at(0), 0);

    ASSERT_TRUE(player.next());
    EXPECT_EQ(player.index(), 1);
    EXPECT_EQ(player.current()->description, "state 1");
    EXPECT_EQ(player.current()->array->values.at(0), 1);

    ASSERT_TRUE(player.next());
    EXPECT_TRUE(player.atEnd());
    EXPECT_FALSE(player.next());
    EXPECT_EQ(player.index(), 2);

    ASSERT_TRUE(player.previous());
    EXPECT_EQ(player.index(), 1);
    EXPECT_EQ(player.current()->description, "state 1");
    EXPECT_EQ(player.current()->comparisons, 1);

    player.restart();
    EXPECT_EQ(player.index(), 0);
    EXPECT_EQ(player.current()->description, "state 0");
    EXPECT_FALSE(player.previous());
}

}  // namespace
