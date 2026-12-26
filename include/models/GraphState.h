#pragma once

#include <string>
#include <vector>

namespace codeflow {

// Visual roles for a graph snapshot. Coordinates live here because they belong
// to the drawing, not to the adjacency-list model the algorithms will use.
enum class VertexRole {
    Normal,
    Current,
    Visited,
    Discovered,
    Finalized,
    OnPath
};

struct VertexVisual {
    int id = 0;
    std::string label;
    VertexRole role = VertexRole::Normal;
    double x = 0;
    double y = 0;
};

struct EdgeVisual {
    int from = 0;
    int to = 0;
    int weight = 1;
    bool examined = false;
    bool onPath = false;
};

struct GraphState {
    bool directed = false;
    std::vector<VertexVisual> vertices;
    std::vector<EdgeVisual> edges;
    std::vector<int> frontier;
    std::vector<int> traversalOrder;
    std::string note;
};

}  // namespace codeflow
