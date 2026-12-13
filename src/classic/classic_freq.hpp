#pragma once

#include <unordered_map>
#include <cstdint>

class FreqTracker {
    std::unordered_map<std::string, uint64_t> tracker_;
public:
    FreqTracker() = default;
    ~FreqTracker() = default;

    std::size_t inserted_elems() const;
    std::size_t filled_mem_bytes() const;

    void insert(const std::string& elem);
    uint64_t get_elem_freq(const std::string& elem);
    std::size_t get_unique_elems() const;
};