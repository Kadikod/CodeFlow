#pragma once

#include <cstdint>
#include <optional>
#include <random>
#include <string>
#include <string_view>
#include <vector>

namespace codeflow {

struct ArrayParseResult {
    bool ok = false;
    std::vector<std::int32_t> values;
    std::string error;
};

// Parses comma-separated signed 32-bit integers.
// Accepts 2 to 100 values, keeps duplicates, and rejects empty or non-numeric tokens.
ArrayParseResult parseArrayInput(std::string_view text);

// Fills `size` values in [1, 999] from the caller's engine.
// Returns nullopt when size is outside [2, 100]. Does not use rand().
std::optional<std::vector<std::int32_t>> generateRandomArray(int size, std::mt19937& generator);

// Reorders the existing values. Size and multiset stay the same.
void shuffleArray(std::vector<std::int32_t>& values, std::mt19937& generator);

}  // namespace codeflow
