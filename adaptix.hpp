#pragma once

#include "monitor.hpp"
#include "decision.hpp"
#include "migration.hpp"
#include <iostream>
#include <algorithm>
#include <iterator>
#include <iomanip>

namespace adaptix {

template <typename T>
class Adaptix {
public:
    Adaptix() : current_structure_(std::vector<T>{}) {}

    void insert(const T& item) {
        monitor_.record_insertion();
        
        bool found = false;
        std::visit([&](auto& container) {
            using ContainerType = std::decay_t<decltype(container)>;
            if constexpr (std::is_same_v<ContainerType, std::vector<T>>) {
                if (std::find(container.begin(), container.end(), item) != container.end()) {
                    found = true;
                } else {
                    container.push_back(item);
                }
            } else {
                auto [it, inserted] = container.insert(item);
                found = !inserted;
            }
        }, current_structure_);

        if (!found) {
            check_for_adaptation();
        }
    }

    void remove(const T& item) {
        monitor_.record_deletion();
        std::visit([&](auto& container) {
            using ContainerType = std::decay_t<decltype(container)>;
            if constexpr (std::is_same_v<ContainerType, std::vector<T>>) {
                auto it = std::find(container.begin(), container.end(), item);
                if (it != container.end()) {
                    container.erase(it);
                }
            } else {
                container.erase(item);
            }
        }, current_structure_);
        check_for_adaptation();
    }

    bool find(const T& item) {
        monitor_.record_search();
        bool found = std::visit([&](auto& container) -> bool {
            using ContainerType = std::decay_t<decltype(container)>;
            if constexpr (std::is_same_v<ContainerType, std::vector<T>>) {
                return std::find(container.begin(), container.end(), item) != container.end();
            } else {
                return container.find(item) != container.end();
            }
        }, current_structure_);
        
        check_for_adaptation();
        return found;
    }

    void display() const {
        std::cout << "[Adaptix] Current Structure: " << type_to_string(current_type_) << " | Elements: ";
        std::visit([](const auto& container) {
            for (const auto& item : container) {
                std::cout << item << " ";
            }
        }, current_structure_);
        std::cout << std::endl;
    }

    void display_sorted() {
        monitor_.record_ordered_query();
        std::cout << "[Adaptix] Sorted View: ";
        std::visit([](const auto& container) {
            using ContainerType = std::decay_t<decltype(container)>;
            if constexpr (std::is_same_v<ContainerType, std::set<T>>) {
                for (const auto& item : container) std::cout << item << " ";
            } else {
                std::vector<T> sorted_copy(container.begin(), container.end());
                std::sort(sorted_copy.begin(), sorted_copy.end());
                for (const auto& item : sorted_copy) std::cout << item << " ";
            }
        }, current_structure_);
        std::cout << std::endl;
        check_for_adaptation();
    }

    std::vector<T> to_sorted_vector() {
        monitor_.record_ordered_query();
        std::vector<T> result;
        std::visit([&result](const auto& container) {
            using ContainerType = std::decay_t<decltype(container)>;
            if constexpr (std::is_same_v<ContainerType, std::set<T>>) {
                result.assign(container.begin(), container.end());
            } else {
                result.assign(container.begin(), container.end());
                std::sort(result.begin(), result.end());
            }
        }, current_structure_);
        check_for_adaptation();
        return result;
    }

    size_t size() const {
        return std::visit([](const auto& container) { return container.size(); }, current_structure_);
    }

    StructureType get_current_type() const {
        return current_type_;
    }

private:
    std::variant<std::vector<T>, std::unordered_set<T>, std::set<T>> current_structure_;
    StructureType current_type_{StructureType::Vector};
    Monitor monitor_;
    DecisionEngine engine_;

    void check_for_adaptation() {
        StructureType next_type = engine_.evaluate(monitor_, current_type_);
        if (next_type != current_type_) {
            migrate_to(next_type);
        }
    }

    void migrate_to(StructureType next_type) {
        std::cout << "\n>>> [Adaptix] ADAPTING: " << type_to_string(current_type_) 
                  << " -> " << type_to_string(next_type) << " <<<\n";
        std::cout << "Reason: Search Ratio: " << std::fixed << std::setprecision(2) << monitor_.get_search_ratio() 
                  << ", Ordered Ratio: " << monitor_.get_ordered_query_ratio() << "\n\n";

        if (current_type_ == StructureType::Vector) {
            auto&& vec = std::get<std::vector<T>>(std::move(current_structure_));
            if (next_type == StructureType::UnorderedSet) {
                current_structure_ = MigrationLayer<T>::vector_to_unordered_set(std::move(vec));
            } else if (next_type == StructureType::Set) {
                current_structure_ = MigrationLayer<T>::vector_to_set(std::move(vec));
            }
        } else if (current_type_ == StructureType::UnorderedSet) {
            auto&& uset = std::get<std::unordered_set<T>>(std::move(current_structure_));
            if (next_type == StructureType::Vector) {
                current_structure_ = MigrationLayer<T>::unordered_set_to_vector(std::move(uset));
            } else if (next_type == StructureType::Set) {
                current_structure_ = MigrationLayer<T>::unordered_set_to_set(std::move(uset));
            }
        } else if (current_type_ == StructureType::Set) {
            auto&& s = std::get<std::set<T>>(std::move(current_structure_));
            if (next_type == StructureType::Vector) {
                current_structure_ = MigrationLayer<T>::set_to_vector(std::move(s));
            } else if (next_type == StructureType::UnorderedSet) {
                current_structure_ = MigrationLayer<T>::set_to_unordered_set(std::move(s));
            }
        }

        current_type_ = next_type;
        // Optionally reset monitor if we want to start fresh after adaptation
        // monitor_.reset(); 
    }

    static std::string type_to_string(StructureType type) {
        switch (type) {
            case StructureType::Vector: return "Vector";
            case StructureType::UnorderedSet: return "UnorderedSet";
            case StructureType::Set: return "Set (BST)";
            default: return "Unknown";
        }
    }
};

} // namespace adaptix
