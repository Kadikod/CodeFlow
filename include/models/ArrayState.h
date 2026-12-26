#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

namespace codeflow {

// Textual roles are the source of truth. Color in the view only repeats them.
enum class ElementRole {
    Unchanged,
    Examining,
    Comparing,
    Moving,
    Sorted,
    Auxiliary
};

inline std::string_view elementRoleLabel(ElementRole role) {
    switch (role) {
    case ElementRole::Unchanged:
        return "Unchanged";
    case ElementRole::Examining:
        return "Examining";
    case ElementRole::Comparing:
        return "Comparing";
    case ElementRole::Moving:
        return "Moving";
    case ElementRole::Sorted:
        return "Sorted";
    case ElementRole::Auxiliary:
        return "Auxiliary";
    }
    return "Unknown";
}

// One snapshot of an array visualization.
// `roles` is either empty or the same length as `values`.
struct ArrayState {
    std::vector<std::int32_t> values;
    std::vector<ElementRole> roles;
};

inline bool arrayRolesMatch(const ArrayState& state) {
    return state.roles.empty() || state.roles.size() == state.values.size();
}

}  // namespace codeflow
