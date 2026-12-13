#pragma once

#include <cstdint>
#include <vector>
#include <string>

class CountMinSketch {
    uint32_t d_; // depth - no of hash functions (rows)
    uint32_t w_; // width - counter per row (columns)
    std::vector<uint32_t> counters_;
    std::vector<uint32_t> hash_seeds_;
    uint64_t total_count_;

public:
    // @param epsilon  additive error bound relative to stream size (e.g. 0.01)
    // @param delta    failure probability (e.g. 0.01)
    CountMinSketch(double epsilon, double delta);

    void insert(const std::string& elem, uint32_t count = 1);
    uint64_t query(const std::string& elem) const;

    std::size_t get_used_memory() const;
    uint32_t get_depth() const;
    uint32_t get_width() const;
    uint64_t get_total_count() const;
};