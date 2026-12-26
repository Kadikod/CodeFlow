#pragma once

namespace codeflow {

// Sidebar destinations. Stored with recent-run history, so the values are stable.
enum class AppSection : int {
    Dashboard = 0,
    Sorting = 1,
    Searching = 2,
    Graph = 3,
    DataStructures = 4,
    Comparison = 5,
    Count = 6
};

}  // namespace codeflow
