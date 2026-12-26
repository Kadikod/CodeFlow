#include "core/ArrayInput.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <string>

namespace {

TEST(ArrayInputTest, ParsesTheAssignmentExampleAndDuplicates) {
    const codeflow::ArrayParseResult example = codeflow::parseArrayInput("42, 17, 8, 99, 31, 54, 12");
    ASSERT_TRUE(example.ok) << example.error;
    EXPECT_EQ(example.values, (std::vector<std::int32_t>{42, 17, 8, 99, 31, 54, 12}));

    const codeflow::ArrayParseResult duplicates = codeflow::parseArrayInput("5, 2, 5, 1, 2");
    ASSERT_TRUE(duplicates.ok) << duplicates.error;
    EXPECT_EQ(duplicates.values, (std::vector<std::int32_t>{5, 2, 5, 1, 2}));
}

TEST(ArrayInputTest, TrimsWhitespaceAndAcceptsInt32Limits) {
    const codeflow::ArrayParseResult trimmed = codeflow::parseArrayInput("  -4 ,  2 , -1 , 0  ");
    ASSERT_TRUE(trimmed.ok) << trimmed.error;
    EXPECT_EQ(trimmed.values, (std::vector<std::int32_t>{-4, 2, -1, 0}));

    const codeflow::ArrayParseResult limits = codeflow::parseArrayInput("-2147483648, 2147483647");
    ASSERT_TRUE(limits.ok) << limits.error;
    EXPECT_EQ(limits.values, (std::vector<std::int32_t>{-2147483648, 2147483647}));
}

TEST(ArrayInputTest, RejectsEmptyNonNumericAndOutOfRangeTokens) {
    EXPECT_FALSE(codeflow::parseArrayInput("").ok);
    EXPECT_FALSE(codeflow::parseArrayInput("   ").ok);
    EXPECT_FALSE(codeflow::parseArrayInput("1,,2").ok);
    EXPECT_FALSE(codeflow::parseArrayInput("1, 2,").ok);

    const codeflow::ArrayParseResult word = codeflow::parseArrayInput("1, two");
    EXPECT_FALSE(word.ok);
    EXPECT_NE(word.error.find("two"), std::string::npos);

    const codeflow::ArrayParseResult high = codeflow::parseArrayInput("1, 2147483648");
    EXPECT_FALSE(high.ok);
    EXPECT_NE(high.error.find("32-bit"), std::string::npos);

    const codeflow::ArrayParseResult low = codeflow::parseArrayInput("-2147483649, 1");
    EXPECT_FALSE(low.ok);
    EXPECT_NE(low.error.find("32-bit"), std::string::npos);
}

TEST(ArrayInputTest, RejectsTooFewAndTooManyValues) {
    const codeflow::ArrayParseResult one = codeflow::parseArrayInput("5");
    EXPECT_FALSE(one.ok);
    EXPECT_NE(one.error.find("at least 2"), std::string::npos);

    std::string hundred;
    std::string tooMany;
    for (int i = 0; i < 101; ++i) {
        if (i > 0) {
            tooMany += ", ";
        }
        tooMany += "1";
        if (i < 100) {
            if (i > 0) {
                hundred += ", ";
            }
            hundred += "1";
        }
    }
    const codeflow::ArrayParseResult accepted = codeflow::parseArrayInput(hundred);
    ASSERT_TRUE(accepted.ok) << accepted.error;
    EXPECT_EQ(accepted.values.size(), 100u);

    const codeflow::ArrayParseResult rejected = codeflow::parseArrayInput(tooMany);
    EXPECT_FALSE(rejected.ok);
    EXPECT_NE(rejected.error.find("100"), std::string::npos);
}

TEST(ArrayInputTest, RandomArrayUsesTheSuppliedGenerator) {
    std::mt19937 first(42);
    std::mt19937 second(42);
    const auto left = codeflow::generateRandomArray(10, first);
    const auto right = codeflow::generateRandomArray(10, second);
    ASSERT_TRUE(left.has_value());
    ASSERT_TRUE(right.has_value());
    EXPECT_EQ(*left, *right);
    EXPECT_EQ(left->size(), 10u);
    for (std::int32_t value : *left) {
        EXPECT_GE(value, 1);
        EXPECT_LE(value, 999);
    }

    std::mt19937 generator(1);
    EXPECT_FALSE(codeflow::generateRandomArray(1, generator).has_value());
    EXPECT_FALSE(codeflow::generateRandomArray(101, generator).has_value());
    ASSERT_TRUE(codeflow::generateRandomArray(2, generator).has_value());
    ASSERT_TRUE(codeflow::generateRandomArray(100, generator).has_value());
}

TEST(ArrayInputTest, ShuffleKeepsTheSameElements) {
    std::vector<std::int32_t> values = {3, 1, 3, 2, 9, 9, 4};
    const std::vector<std::int32_t> original = values;
    std::mt19937 generator(7);
    codeflow::shuffleArray(values, generator);
    EXPECT_EQ(values.size(), original.size());
    EXPECT_TRUE(std::is_permutation(values.begin(), values.end(), original.begin()));
}

}  // namespace
