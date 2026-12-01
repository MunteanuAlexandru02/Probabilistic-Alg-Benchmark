#include "log_log.hpp"
#include "../murmur3.hpp"
#include <algorithm>

u_int32_t LogLog::buckets_count() {
    return m_buckets_;
}

std::size_t LogLog::memory_taken_buckets() {
    return bucket_slots_.size() * sizeof(uint8_t);
}

LogLog::LogLog(uint8_t b) : bits_(b) {
    if (b < 4 || b > 16) {
        throw std::invalid_argument("The number of bits must be inside the interval (4,16)!");
    }

    m_buckets_ = 1u << b;
    // Create the buckets
    bucket_slots_.assign(m_buckets_, 0);
}

void LogLog::insert(const std::string& elem) {
    uint32_t hash = murmur3::hash32(elem, 0);

    // Keep only the first b bits.
    uint32_t bucket_index = hash >> (32 - bits_);
    uint32_t rest = hash << bits_;

    // Compute the number of leading zeros
    uint32_t rho = leading_zeros_plus1(rest);
    bucket_slots_[bucket_index] = std::max(static_cast<uint32_t>(bucket_slots_[bucket_index]), rho);
}

double LogLog::estimate() const {
    const double alpha_m = 0.39701 * static_cast<double>(m_buckets_);
    double sum = 0.0;
    for (auto bucket_value : bucket_slots_) {
        sum += static_cast<double>(bucket_value);
    }

    double avg = sum / m_buckets_;
    return alpha_m * std::pow(2, avg);
}

uint32_t LogLog::leading_zeros_plus1(uint32_t rest_bits) {
    if (rest_bits == 0) {
        return bits_ + 1;
    }

    return __builtin_clz(rest_bits) + 1;
}