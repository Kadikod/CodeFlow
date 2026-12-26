#pragma once

#include <string_view>
#include <vector>

namespace codeflow {

enum class AlgorithmCategory {
    Sorting,
    Searching,
    Graph
};

// Static description of one algorithm. `implemented` is false until that
// algorithm's own translation unit exists and is covered by tests.
struct AlgorithmMetadata {
    std::string_view id;
    std::string_view name;
    AlgorithmCategory category;
    std::string_view difficulty;
    std::string_view averageTime;
    std::string_view space;
    bool implemented = false;
};

struct StructureMetadata {
    std::string_view id;
    std::string_view name;
    bool implemented = false;
};

// The catalog is the single list the dashboard and tests read.
// Algorithm classes must not invent a second copy of these names.
const std::vector<AlgorithmMetadata>& algorithmCatalog();
const std::vector<StructureMetadata>& structureCatalog();

const AlgorithmMetadata* findAlgorithm(std::string_view id);
int implementedAlgorithmCount();
int plannedAlgorithmCount();
int implementedStructureCount();
int plannedStructureCount();

}  // namespace codeflow
