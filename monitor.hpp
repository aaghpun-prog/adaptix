#pragma once

#include <cstdint>

namespace adaptix {

class Monitor {
public:
    Monitor() = default;

    void record_insertion() {
        ++insertions_;
        ++total_operations_;
    }

    void record_search() {
        ++searches_;
        ++total_operations_;
    }

    void record_deletion() {
        ++deletions_;
        ++total_operations_;
    }

    void record_ordered_query() {
        ++ordered_queries_;
        ++total_operations_;
    }

    void reset() {
        insertions_ = 0;
        searches_ = 0;
        deletions_ = 0;
        ordered_queries_ = 0;
        total_operations_ = 0;
    }

    // Getters for current statistics
    uint64_t get_insertions() const { return insertions_; }
    uint64_t get_searches() const { return searches_; }
    uint64_t get_deletions() const { return deletions_; }
    uint64_t get_ordered_queries() const { return ordered_queries_; }
    uint64_t get_total_operations() const { return total_operations_; }

    // Ratios
    double get_search_ratio() const {
        if (total_operations_ == 0) return 0.0;
        return static_cast<double>(searches_) / total_operations_;
    }

    double get_insertion_ratio() const {
        if (total_operations_ == 0) return 0.0;
        return static_cast<double>(insertions_) / total_operations_;
    }

    double get_ordered_query_ratio() const {
        if (total_operations_ == 0) return 0.0;
        return static_cast<double>(ordered_queries_) / total_operations_;
    }

private:
    uint64_t insertions_{0};
    uint64_t searches_{0};
    uint64_t deletions_{0};
    uint64_t ordered_queries_{0};
    uint64_t total_operations_{0};
};

} // namespace adaptix
