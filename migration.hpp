#pragma once

#include <vector>
#include <unordered_set>
#include <set>
#include <variant>
#include <utility>

namespace adaptix {

template <typename T>
class MigrationLayer {
public:
    using VectorType = std::vector<T>;
    using UnorderedSetType = std::unordered_set<T>;
    using SetType = std::set<T>;

    // Convert from Vector
    static UnorderedSetType vector_to_unordered_set(VectorType&& vec) {
        return UnorderedSetType(std::make_move_iterator(vec.begin()), std::make_move_iterator(vec.end()));
    }

    static SetType vector_to_set(VectorType&& vec) {
        return SetType(std::make_move_iterator(vec.begin()), std::make_move_iterator(vec.end()));
    }

    // Convert from UnorderedSet
    static VectorType unordered_set_to_vector(UnorderedSetType&& uset) {
        // Unordered set inherently has unique elements, just move them.
        VectorType vec(std::make_move_iterator(uset.begin()), std::make_move_iterator(uset.end()));
        return vec;
    }

    static SetType unordered_set_to_set(UnorderedSetType&& uset) {
        return SetType(std::make_move_iterator(uset.begin()), std::make_move_iterator(uset.end()));
    }

    // Convert from Set
    static VectorType set_to_vector(SetType&& s) {
        VectorType vec(std::make_move_iterator(s.begin()), std::make_move_iterator(s.end()));
        return vec;
    }

    static UnorderedSetType set_to_unordered_set(SetType&& s) {
        return UnorderedSetType(std::make_move_iterator(s.begin()), std::make_move_iterator(s.end()));
    }
};

} // namespace adaptix
