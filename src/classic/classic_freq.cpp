#include "classic_freq.hpp"
#include <string>

std::size_t FreqTracker::inserted_elems() const {
    return tracker_.size();
}

void FreqTracker::insert(const std::string& elem) {
    if (tracker_.find(elem) == tracker_.end()) {
        tracker_[elem] = 0;
    }

    tracker_[elem] += 1;
}

uint64_t FreqTracker::get_elem_freq(const std::string& elem) {
    return tracker_[elem];
}

std::size_t FreqTracker::get_unique_elems() const {
    return tracker_.size();
}

std::size_t FreqTracker::filled_mem_bytes() const {
    using Map = std::unordered_map<std::string, std::uint64_t>;
    using Entry = Map::value_type;

    std::size_t total_size = sizeof(tracker_);
    total_size += tracker_.bucket_count() * sizeof(void*);

    constexpr std::size_t node_overhead = sizeof(void*) + sizeof(std::size_t);
    constexpr std::size_t sso_limit = 15;

    for (const auto& [key, value] : tracker_) {
        (void)value;
        total_size += node_overhead + sizeof(Entry);
        if (key.capacity() > sso_limit) {
            total_size += key.capacity() + 1;
        }
    }

    return total_size;
}