#pragma once

#include <string>
#include <vector>

namespace codeflow {

// Parent links are the tree. The view computes circle positions from them.
struct TreeNodeVisual {
    int id = 0;
    int value = 0;
    int parentId = -1;
    bool isRoot = false;
    bool highlighted = false;
    bool onPath = false;
};

struct TreeEdgeVisual {
    int parentId = 0;
    int childId = 0;
};

struct TreeState {
    std::vector<TreeNodeVisual> nodes;
    std::vector<TreeEdgeVisual> edges;
    std::vector<int> traversalOrder;
    std::string note;
};

}  // namespace codeflow
