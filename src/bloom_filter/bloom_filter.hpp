#pragma once

#include <stdint.h>
#include <vector>
#include <cmath>
#include <algorithm>
#include <string>

class BloomFilter {
    uint64_t k_hashes_;
    uint64_t m_bits_;
    uint64_t elems_inserted_;
    std::vector<uint64_t> bits_;

public:
    /*
        @param: n  expected number of distinct elements
        @param: false_pos_rate  desired false-positive rate in (0,1)
    */
    BloomFilter(uint64_t n,double false_pos_rate);
    void insert_elem(const std::string& elem);
    bool query_filter(const std::string& elem);
    uint64_t get_bloom_filter_pos(const std::string& elem, uint64_t i); 

    std::size_t filled_mem_bytes() const {
        return bits_.size() * sizeof(uint64_t);
    }

    uint64_t hash_func_count() const {
        return k_hashes_;
    }

    uint64_t filter_bits_count() const {
        return m_bits_;
    }

    uint64_t inserted_elems() const {
        return elems_inserted_;
    }

};