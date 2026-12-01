#include "log_log.hpp"
#include "../murmur3.hpp"

u_int32_t LogLog::buckets_count() {
    return m_bits_;
}

std::size_t LogLog::memory_taken_buckets() {
    return bucket_slots_.size() * sizeof(uint8_t);
}

LogLog::LogLog(uint8_t b) : bits_(b) {
    if (b < 4 || b > 16) {
        throw std::invalid_argument("The number of bits must be inside the interval (4,16)!");
    }

    m_bits_ = 1u << b;
    // Create the buckets
    bucket_slots_.assign(m_bits_, 0);
}

void LogLog::insert(const std::string& elem) {
    uint32_t hash = murmur3::hash32(elem, 0);

}