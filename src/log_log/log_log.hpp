#pragma once

#include <cstdint>
#include <vector>
#include <string>

class LogLog {
    uint8_t bits_;
    uint32_t m_buckets_;
    std::vector<uint8_t> bucket_slots_;
public:
    explicit LogLog(uint8_t b);
    void insert(const std::string& elem);
    double estimate() const;
    uint32_t leading_zeros_plus1(uint32_t rest_bits);
    std::size_t memory_taken_buckets();
    uint32_t buckets_count();
};