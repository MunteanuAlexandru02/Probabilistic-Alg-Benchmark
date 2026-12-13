#include "classic_set.hpp"

std::size_t SetTracker::inserted_elems() const {
    return tracker_.size();
}

std::size_t SetTracker::filled_mem_bytes() const {
    std::size_t total_size = sizeof(tracker_);
    total_size += tracker_.bucket_count() * sizeof(void*);

    constexpr std::size_t node_overhead = sizeof(void*) + sizeof(std::size_t);

    for (const auto& str : tracker_) {
        total_size += node_overhead + sizeof(std::string);

        if (str.capacity() > 15) {
            total_size += str.capacity() + 1;
        }
    }

    return total_size;
}

void SetTracker::insert(const std::string& elem) {
    tracker_.insert(elem);
}

bool SetTracker::query(const std::string& elem) const {
    return tracker_.find(elem) != tracker_.end();
}