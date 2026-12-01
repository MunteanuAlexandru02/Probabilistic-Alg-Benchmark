#pragma once
#include <cstdint>
#include <vector>
#include <string>

class HyperLogLog {
    uint8_t bits_;
    uint32_t m_buckets_;
    double alpha_;
    std::vector<uint8_t> bucket_slots_;
public:
    HyperLogLog(uint8_t b);
    void insert(const std::string& elem);
    double estimate() const;
    std::size_t memory_taken_buckets() const;
    uint32_t buckets_count() const;
    double compute_alpha(uint32_t m);
    uint8_t compute_rho64(uint64_t y, int width);
};