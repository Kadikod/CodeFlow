#pragma once

#include "models/ArrayState.h"
#include "models/GraphState.h"
#include "models/TreeState.h"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace codeflow {

// `Initial` and `Note` extend the assignment's operation list.
// `Initial` is the original input. `Note` is an explanation with no data change.
enum class OperationType {
    Initial,
    Compare,
    Swap,
    Write,
    Visit,
    Enqueue,
    Dequeue,
    Push,
    Pop,
    Discover,
    Relax,
    Complete,
    Note
};

inline std::string_view operationTypeLabel(OperationType operation) {
    switch (operation) {
    case OperationType::Initial:
        return "Initial state";
    case OperationType::Compare:
        return "Comparison";
    case OperationType::Swap:
        return "Swap";
    case OperationType::Write:
        return "Write";
    case OperationType::Visit:
        return "Visit";
    case OperationType::Enqueue:
        return "Enqueue";
    case OperationType::Dequeue:
        return "Dequeue";
    case OperationType::Push:
        return "Push";
    case OperationType::Pop:
        return "Pop";
    case OperationType::Discover:
        return "Discover";
    case OperationType::Relax:
        return "Relax";
    case OperationType::Complete:
        return "Complete";
    case OperationType::Note:
        return "Note";
    }
    return "Unknown";
}

// One recorded operation plus the state needed to draw it.
// Sorting steps carry a full ArrayState. Graph and tree steps may carry a
// checkpoint snapshot; those modules will also use reversible commands.
struct ExecutionStep {
    int stepNumber = 0;
    OperationType operation = OperationType::Note;
    std::string title;
    std::string description;
    std::vector<int> affectedIndices;
    std::optional<ArrayState> array;
    std::optional<GraphState> graph;
    std::optional<TreeState> tree;
    int comparisons = 0;
    int swaps = 0;
    int writes = 0;
};

}  // namespace codeflow
