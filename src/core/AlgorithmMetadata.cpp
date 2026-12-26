#include "core/AlgorithmMetadata.h"

namespace codeflow {
namespace {

template <typename T>
int countImplemented(const std::vector<T>& items) {
    int count = 0;
    for (const T& item : items) {
        if (item.implemented) {
            ++count;
        }
    }
    return count;
}

}  // namespace

const std::vector<AlgorithmMetadata>& algorithmCatalog() {
    static const std::vector<AlgorithmMetadata> catalog = {
        {"bubble-sort", "Bubble Sort", AlgorithmCategory::Sorting, "Easy", "O(n^2)", "O(1)", false},
        {"selection-sort", "Selection Sort", AlgorithmCategory::Sorting, "Easy", "O(n^2)", "O(1)", false},
        {"insertion-sort", "Insertion Sort", AlgorithmCategory::Sorting, "Easy", "O(n^2)", "O(1)", false},
        {"merge-sort", "Merge Sort", AlgorithmCategory::Sorting, "Medium", "O(n log n)", "O(n)", false},
        {"quick-sort", "Quick Sort", AlgorithmCategory::Sorting, "Medium", "O(n log n)", "O(log n) average", false},
        {"linear-search", "Linear Search", AlgorithmCategory::Searching, "Easy", "O(n)", "O(1)", false},
        {"binary-search", "Binary Search", AlgorithmCategory::Searching, "Easy", "O(log n)", "O(1)", false},
        {"bfs", "Breadth-First Search", AlgorithmCategory::Graph, "Medium", "O(V + E)", "O(V)", false},
        {"dfs", "Depth-First Search", AlgorithmCategory::Graph, "Medium", "O(V + E)", "O(V)", false},
        {"dijkstra", "Dijkstra", AlgorithmCategory::Graph, "Medium", "O((V + E) log V)", "O(V)", false},
    };
    return catalog;
}

const std::vector<StructureMetadata>& structureCatalog() {
    static const std::vector<StructureMetadata> catalog = {
        {"stack", "Stack", false},
        {"circular-queue", "Circular Queue", false},
        {"bst", "Binary Search Tree", false},
        {"graph", "Graph", false},
    };
    return catalog;
}

const AlgorithmMetadata* findAlgorithm(std::string_view id) {
    for (const AlgorithmMetadata& item : algorithmCatalog()) {
        if (item.id == id) {
            return &item;
        }
    }
    return nullptr;
}

int implementedAlgorithmCount() {
    return countImplemented(algorithmCatalog());
}

int plannedAlgorithmCount() {
    return static_cast<int>(algorithmCatalog().size());
}

int implementedStructureCount() {
    return countImplemented(structureCatalog());
}

int plannedStructureCount() {
    return static_cast<int>(structureCatalog().size());
}

}  // namespace codeflow
