#include "count_min_sketch.hpp"
#include "../murmur3.hpp"

CountMinSketch::CountMinSketch(double epsilon, double delta) {
    if (epsilon <= 0.0 || epsilon >= 1.0) {
        throw std::invalid_argument("epsilon must be in (0,1)!");
    }

    if (delta <= 0 || delta >= 1.0) {
        throw std::invalid_argument("delta must be in (0,1)!");
    }

    w_ = static_cast<uint32_t>(std::ceil(std::exp(1.0) / epsilon));
    d_ = static_cast<uint32_t>(std::ceil(std::exp(1.0) / epsilon));

    hash_seeds_.resize(d_);
    for (uint32_t i{}; i < d_; i++) {
        hash_seeds_[i] = i * 2654435761u + 1; // Knuth multiplicative
    }

    total_count_ = 0;

}

void CountMinSketch::insert(const std::string& item, uint32_t count = 1) {
    for (uint32_t i{}; i < d_; i++) {
        uint32_t col = murmur3::hash32(item, hash_seeds_[i]) % w_;
        counters_[static_cast<std::size_t>(i) * w_ + col] += count;
    }

    total_count_ += count;
}

uint64_t CountMinSketch::query(const std::string& item) const {
    uint64_t min_val = UINT64_MAX;
    for (uint32_t i{}; i < d_; ++i) {
        uint32_t col = murmur3::hash32(item, hash_seeds_[i]) % w_;
        uint64_t c   = counters_[static_cast<std::size_t>(i) * w_ + col];
        if (c < min_val) min_val = c;
    }

    return (min_val == UINT64_MAX) ? 0 : min_val;
}

uint32_t CountMinSketch::get_depth() const {
    return d_;
}

uint32_t CountMinSketch::get_width() const {
    return w_;
}

uint64_t CountMinSketch::get_total_count() const {
    return total_count_;
}

std::size_t CountMinSketch::get_used_memory() const {
    return counters_.size() * sizeof(uint32_t);
}

