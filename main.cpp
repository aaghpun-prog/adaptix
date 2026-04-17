#include <iostream>
#include <chrono>
#include <vector>
#include <unordered_set>
#include <set>
#include <random>
#include "adaptix/adaptix.hpp"

using namespace adaptix;
using namespace std::chrono;

void demo() {
    std::cout << "=== ADAPTIX DEMO ===" << std::endl;
    Adaptix<int> my_container;

    // Phase 1: High Insertion (Should stay Vector)
    std::cout << "Phase 1: High Insertions (Expected: Vector)" << std::endl;
    for (int i = 0; i < 550; ++i) {
        my_container.insert(i % 100); // 100 unique items
    }
    std::cout << "Current Structure Type: " << (int)my_container.get_current_type() << " (0=Vector)" << std::endl;

    // Phase 2: High Search Pattern
    std::cout << "\nPhase 2: High Searches (Expected: Switch to UnorderedSet)" << std::endl;
    for (int i = 0; i < 1000; ++i) {
        my_container.find(i % 120);
    }

    // Phase 3: Ordered Queries
    std::cout << "\nPhase 3: High Ordered Queries (Expected: Switch to Set)" << std::endl;
    for (int i = 0; i < 200; ++i) {
        auto sorted = my_container.to_sorted_vector();
    }
    
    std::cout << "Demo complete.\n\n";
}

template<typename T>
void benchmark_structure(T& container, const std::string& name, const std::vector<int>& inserts, const std::vector<int>& searches) {
    auto start = high_resolution_clock::now();
    
    // Insert phase
    for (int val : inserts) {
        if constexpr (std::is_same_v<T, std::vector<int>>) {
            // Uniqueness in vector
            if (std::find(container.begin(), container.end(), val) == container.end()) {
                container.push_back(val);
            }
        } else {
            container.insert(val);
        }
    }

    // Search phase
    long found_count = 0;
    for (int val : searches) {
        if constexpr (std::is_same_v<T, std::vector<int>>) {
            if (std::find(container.begin(), container.end(), val) != container.end()) found_count++;
        } else {
            if (container.find(val) != container.end()) found_count++;
        }
    }

    // Ordered query phase
    long sum = 0;
    for (int i = 0; i < 50; ++i) {
        if constexpr (std::is_same_v<T, std::set<int>>) {
            for (int val : container) sum += val;
        } else {
            std::vector<int> copy(container.begin(), container.end());
            std::sort(copy.begin(), copy.end());
            for (int val : copy) sum += val;
        }
    }

    auto end = high_resolution_clock::now();
    std::cout << "Benchmark [" << name << "]: " 
              << duration_cast<milliseconds>(end - start).count() << " ms (sum check: " << sum << ")\n";
}

void benchmark_adaptix(const std::vector<int>& inserts, const std::vector<int>& searches) {
    Adaptix<int> container;
    auto start = high_resolution_clock::now();
    
    for (int val : inserts) container.insert(val);
    
    long found_count = 0;
    for (int val : searches) {
        if (container.find(val)) found_count++;
    }

    long sum = 0;
    for (int i = 0; i < 50; ++i) {
        auto sorted = container.to_sorted_vector();
        for (int val : sorted) sum += val;
    }

    auto end = high_resolution_clock::now();
    std::cout << "Benchmark [Adaptix]: " 
              << duration_cast<milliseconds>(end - start).count() << " ms (sum check: " << sum << ")\n";
}

void run_benchmarks() {
    std::cout << "=== PERFORMANCE BENCHMARK ===" << std::endl;
    const int NUM_INSERTS = 2000;
    const int NUM_SEARCHES = 15000;

    std::vector<int> inserts(NUM_INSERTS);
    std::vector<int> searches(NUM_SEARCHES);

    std::mt19random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, NUM_INSERTS / 2); // Cause some duplicates

    for (int i = 0; i < NUM_INSERTS; ++i) inserts[i] = dis(gen);
    for (int i = 0; i < NUM_SEARCHES; ++i) searches[i] = dis(gen);

    std::vector<int> vec;
    benchmark_structure(vec, "Static Vector", inserts, searches);

    std::unordered_set<int> uset;
    benchmark_structure(uset, "Static UnorderedSet", inserts, searches);

    std::set<int> tree_set;
    benchmark_structure(tree_set, "Static Set (BST)", inserts, searches);

    benchmark_adaptix(inserts, searches);
}

int main() {
    demo();
    run_benchmarks();
    return 0;
}
