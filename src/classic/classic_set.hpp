#pragma once

#include <unordered_set>

class SetTracker {
    std::unordered_set<std::string> tracker_;

public:
    SetTracker() = default;
    ~SetTracker() = default;

    void insert(const std::string& elem);
    bool query(const std::string& elem) const;

    std::size_t inserted_elems() const;
    std::size_t filled_mem_bytes() const;
};