#pragma once

#include "monitor.hpp"

namespace adaptix {

enum class StructureType {
    Vector,
    UnorderedSet,
    Set
};

class DecisionEngine {
public:
    // Configuration thresholds
    static constexpr uint64_t COOLDOWN_OPERATIONS = 500;
    static constexpr double ORDERED_QUERY_THRESHOLD = 0.1;
    static constexpr double SEARCH_THRESHOLD = 0.6;
    
    // We only switch if the new optimal structure is different AND 
    // we have passed the cooldown period.
    StructureType evaluate(const Monitor& monitor, StructureType current_type) {
        if (monitor.get_total_operations() - last_switch_ops_ < COOLDOWN_OPERATIONS) {
            return current_type; // Still in cooldown
        }

        StructureType optimal_type = determine_optimal(monitor);

        if (optimal_type != current_type) {
            // Threshold margin logic could be added here, e.g., only switch to UnorderedSet 
            // if search ratio is significantly higher than before.
            // For now, the simple rules determine the "optimal" state.
            last_switch_ops_ = monitor.get_total_operations();
            return optimal_type;
        }

        return current_type;
    }

private:
    uint64_t last_switch_ops_{0};

    StructureType determine_optimal(const Monitor& monitor) const {
        // If we have a significant portion of ordered queries, we must use a tree.
        if (monitor.get_ordered_query_ratio() >= ORDERED_QUERY_THRESHOLD) {
            return StructureType::Set;
        }

        // If searches heavily dominate, hash map (unordered_set) is best.
        if (monitor.get_search_ratio() >= SEARCH_THRESHOLD) {
            return StructureType::UnorderedSet;
        }

        // Default to vector for high insertions or general mixed use 
        // (vector iterations are fast due to cache locality, especially for small sizes).
        return StructureType::Vector;
    }
};

} // namespace adaptix
