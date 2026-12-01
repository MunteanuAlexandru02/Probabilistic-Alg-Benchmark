#include "bloom_filter.hpp"
#include "../murmur3.hpp"
#include "../consts/constants.hpp"

BloomFilter::BloomFilter(uint64_t n, double false_pos_rate) {
    if (false_pos_rate <= ZERO_DOUBLE && false_pos_rate >= ONE_DOUBLE) {
        throw std::invalid_argument("False positive rate must be in (0, 1)");
    }

    m_bits_ = static_cast<uint64_t>(
        std::ceil(
            -static_cast<double>(n) * std::log(false_pos_rate) /
            LN2 * LN2
        )
    );

    k_hashes_ = static_cast<uint64_t>(
        std::max(
            1.0, 
            std::round((static_cast<double>(m_bits_) / n) * LN2)
        )
    );

    // words needed to cover the entire size of the bloom filter
    uint64_t words_needed = (m_bits_ + 63) / 64;
    bits_.assign(words_needed, 0ULL);
    elems_inserted_ = 0;
}

uint64_t BloomFilter::get_bloom_filter_pos(const std::string& elem, uint64_t i) {
    uint64_t h1 = murmur3::hash64(elem, 0);
    uint64_t h2 = murmur3::hash64(elem, 1);
    return (h1 + i * h2) % m_bits_;
}

void BloomFilter::insert_elem(const std::string& elem) {
    for(uint64_t i{}; i < k_hashes_; i++) {
        uint64_t pos_in_filter = get_bloom_filter_pos(elem, i);
        uint64_t bucket_no = pos_in_filter / 64;
        bits_[bucket_no] |= (1ULL << (pos_in_filter % 64));
    }
}

bool BloomFilter::query_filter(const std::string& elem) {
    for (uint64_t i{}; i < k_hashes_; i++) {
        uint64_t pos_in_filter = get_bloom_filter_pos(elem, i);
        uint64_t bucket_no = pos_in_filter / 64;
        if (!(bits_[bucket_no] & (1ULL << (pos_in_filter % 64)))) {
            return false;
        }
    }

    return true;
}

