#include "core/ArrayInput.h"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <limits>

namespace codeflow {
namespace {

std::string_view trim(std::string_view text) {
    while (!text.empty() && std::isspace(static_cast<unsigned char>(text.front())) != 0) {
        text.remove_prefix(1);
    }
    while (!text.empty() && std::isspace(static_cast<unsigned char>(text.back())) != 0) {
        text.remove_suffix(1);
    }
    return text;
}

std::vector<std::string_view> splitCommas(std::string_view text) {
    std::vector<std::string_view> parts;
    std::size_t start = 0;
    for (std::size_t i = 0; i <= text.size(); ++i) {
        if (i == text.size() || text[i] == ',') {
            parts.push_back(text.substr(start, i - start));
            start = i + 1;
        }
    }
    return parts;
}

ArrayParseResult failure(std::string error) {
    ArrayParseResult result;
    result.ok = false;
    result.error = std::move(error);
    return result;
}

ArrayParseResult parseToken(std::string_view token, std::int32_t& value) {
    long long parsed = 0;
    const char* first = token.data();
    const char* last = token.data() + token.size();
    const std::from_chars_result parsedResult = std::from_chars(first, last, parsed);
    if (parsedResult.ec == std::errc::result_out_of_range || parsed < std::numeric_limits<std::int32_t>::min()
        || parsed > std::numeric_limits<std::int32_t>::max()) {
        return failure("'" + std::string(token) + "' is outside the signed 32-bit integer range.");
    }
    if (parsedResult.ec != std::errc{} || parsedResult.ptr != last) {
        return failure("'" + std::string(token) + "' is not a signed integer.");
    }
    value = static_cast<std::int32_t>(parsed);
    ArrayParseResult success;
    success.ok = true;
    return success;
}

}  // namespace

ArrayParseResult parseArrayInput(std::string_view text) {
    if (trim(text).empty()) {
        return failure("Enter at least 2 integers separated by commas.");
    }

    const std::vector<std::string_view> parts = splitCommas(text);
    std::vector<std::int32_t> values;
    values.reserve(parts.size());

    for (std::string_view part : parts) {
        const std::string_view token = trim(part);
        if (token.empty()) {
            return failure("Remove the empty entry between commas.");
        }
        std::int32_t value = 0;
        ArrayParseResult tokenResult = parseToken(token, value);
        if (!tokenResult.error.empty()) {
            return tokenResult;
        }
        values.push_back(value);
    }

    if (values.size() < 2) {
        return failure("Enter at least 2 integers.");
    }
    if (values.size() > 100) {
        return failure("Enter at most 100 integers.");
    }

    ArrayParseResult result;
    result.ok = true;
    result.values = std::move(values);
    return result;
}

std::optional<std::vector<std::int32_t>> generateRandomArray(int size, std::mt19937& generator) {
    if (size < 2 || size > 100) {
        return std::nullopt;
    }
    std::uniform_int_distribution<int> distribution(1, 999);
    std::vector<std::int32_t> values;
    values.reserve(static_cast<std::size_t>(size));
    for (int i = 0; i < size; ++i) {
        values.push_back(static_cast<std::int32_t>(distribution(generator)));
    }
    return values;
}

void shuffleArray(std::vector<std::int32_t>& values, std::mt19937& generator) {
    std::shuffle(values.begin(), values.end(), generator);
}

}  // namespace codeflow
