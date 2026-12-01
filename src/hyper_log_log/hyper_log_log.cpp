#include "hyper_log_log.hpp"
#include "../murmur3.hpp"
#include <algorithm>
#include <cmath>

HyperLogLog::HyperLogLog(uint8_t b) : bits_(b) {
    if (b < 4 || b > 16) {
        throw std::invalid_argument("The number of bits must be inside the interval (4,16)!");
    }

    m_buckets_ = 1u << b;
    // Create the buckets
    bucket_slots_.assign(m_buckets_, 0);
    alpha_ = compute_alpha(m_buckets_);
}

void HyperLogLog::insert(const std::string& elem) {
    uint64_t hash = murmur3::hash64(elem, 0);

    uint32_t bucket_index = static_cast<uint32_t>(hash >> (64 - bits_));
    uint64_t rest = hash << bits_;
    
    uint8_t rho = compute_rho64(rest, 64 - bits_);
    bucket_slots_[bucket_index] = std::max(bucket_slots_[bucket_index], rho);
}

double HyperLogLog::estimate() const {
    // Raw harmonic-mean-based estimate
    double Z{0.0};
    for(auto bucket_value : bucket_slots_) {
        Z += std::pow(2.0, -static_cast<double>(bucket_value));
    }

    double E = alpha_ * static_cast<double>(m_buckets_) * static_cast<double>(m_buckets_) / Z;
    // Small-range correction: LinearCounting (Section 4, case E ≤ 5/2 * m)
    if (E <= 2.5 * static_cast<double>(m_buckets_)) {
        uint32_t V{0};
        for (auto bucket_value : bucket_slots_) {
            if (bucket_value == 0) ++V;
        }

        if (V > 0) {
            E = static_cast<double>(m_buckets_) * std::log(
                static_cast<double>(m_buckets_) / static_cast<double>(V)
            );
        }
    }

    constexpr double two32 = 4294967296.0;
    if (E > two32 / 30.0) {
        E = -two32 * std::log(1.0 - E / two32);
    }

    return E;
}

uint8_t HyperLogLog::compute_rho64(uint64_t y, int width) {
    if (y == 0) {
        return width + 1;
    }

    return __builtin_clz(y) + 1; 
}

double HyperLogLog::compute_alpha(uint32_t m) {
    switch (m) {
        case 16:  return 0.673;
        case 32:  return 0.697;
        case 64:  return 0.709;
        default:  return 0.7213 / (1.0 + 1.079 / static_cast<double>(m));
    }
}

std::size_t HyperLogLog::memory_taken_buckets() const {
    return bucket_slots_.size() * sizeof(uint8_t);
}

uint32_t HyperLogLog::buckets_count() const {
    return m_buckets_;
}