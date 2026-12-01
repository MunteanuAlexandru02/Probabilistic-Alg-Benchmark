#pragma once
// MurmurHash3 – Austin Appleby (public domain)
// https://github.com/aappleby/smhasher
#include <cstdint>
#include <cstring>

namespace murmur3 {

inline uint32_t rotl32(uint32_t x, int8_t r) { return (x << r) | (x >> (32 - r)); }
inline uint64_t rotl64(uint64_t x, int8_t r) { return (x << r) | (x >> (64 - r)); }

inline uint32_t fmix32(uint32_t h) {
    h ^= h >> 16; h *= 0x85ebca6bU;
    h ^= h >> 13; h *= 0xc2b2ae35U;
    h ^= h >> 16;
    return h;
}
inline uint64_t fmix64(uint64_t k) {
    k ^= k >> 33; k *= 0xff51afd7ed558ccdULL;
    k ^= k >> 33; k *= 0xc4ceb9fe1a85ec53ULL;
    k ^= k >> 33;
    return k;
}

// 32-bit variant: MurmurHash3_x86_32
inline uint32_t hash32(const void* key, int len, uint32_t seed) {
    const uint8_t* data = reinterpret_cast<const uint8_t*>(key);
    const int nblocks = len / 4;
    uint32_t h1 = seed;
    constexpr uint32_t c1 = 0xcc9e2d51U, c2 = 0x1b873593U;

    const uint32_t* blocks = reinterpret_cast<const uint32_t*>(data + nblocks * 4);
    for (int i = -nblocks; i; ++i) {
        uint32_t k1;
        std::memcpy(&k1, blocks + i, sizeof(k1));
        k1 *= c1; k1 = rotl32(k1, 15); k1 *= c2;
        h1 ^= k1; h1 = rotl32(h1, 13); h1 = h1 * 5 + 0xe6546b64U;
    }
    const uint8_t* tail = data + nblocks * 4;
    uint32_t k1 = 0;
    switch (len & 3) {
        case 3: k1 ^= static_cast<uint32_t>(tail[2]) << 16; [[fallthrough]];
        case 2: k1 ^= static_cast<uint32_t>(tail[1]) << 8;  [[fallthrough]];
        case 1: k1 ^= static_cast<uint32_t>(tail[0]);
                k1 *= c1; k1 = rotl32(k1, 15); k1 *= c2; h1 ^= k1;
    }
    h1 ^= static_cast<uint32_t>(len);
    return fmix32(h1);
}

// 128-bit variant: MurmurHash3_x64_128 — we expose the low 64 bits
inline uint64_t hash64(const void* key, int len, uint32_t seed) {
    const uint8_t* data = reinterpret_cast<const uint8_t*>(key);
    const int nblocks = len / 16;
    uint64_t h1 = seed, h2 = seed;
    constexpr uint64_t c1 = 0x87c37b91114253d5ULL, c2 = 0x4cf5ad432745937fULL;

    const uint64_t* blocks = reinterpret_cast<const uint64_t*>(data);
    for (int i = 0; i < nblocks; ++i) {
        uint64_t k1, k2;
        std::memcpy(&k1, blocks + i * 2,     sizeof(k1));
        std::memcpy(&k2, blocks + i * 2 + 1, sizeof(k2));
        k1 *= c1; k1 = rotl64(k1, 31); k1 *= c2; h1 ^= k1;
        h1 = rotl64(h1, 27); h1 += h2; h1 = h1 * 5 + 0x52dce729ULL;
        k2 *= c2; k2 = rotl64(k2, 33); k2 *= c1; h2 ^= k2;
        h2 = rotl64(h2, 31); h2 += h1; h2 = h2 * 5 + 0x38495ab5ULL;
    }
    const uint8_t* tail = data + nblocks * 16;
    uint64_t k1 = 0, k2 = 0;
    switch (len & 15) {
        case 15: k2 ^= static_cast<uint64_t>(tail[14]) << 48; [[fallthrough]];
        case 14: k2 ^= static_cast<uint64_t>(tail[13]) << 40; [[fallthrough]];
        case 13: k2 ^= static_cast<uint64_t>(tail[12]) << 32; [[fallthrough]];
        case 12: k2 ^= static_cast<uint64_t>(tail[11]) << 24; [[fallthrough]];
        case 11: k2 ^= static_cast<uint64_t>(tail[10]) << 16; [[fallthrough]];
        case 10: k2 ^= static_cast<uint64_t>(tail[ 9]) << 8;  [[fallthrough]];
        case  9: k2 ^= static_cast<uint64_t>(tail[ 8]);
                 k2 *= c2; k2 = rotl64(k2, 33); k2 *= c1; h2 ^= k2; [[fallthrough]];
        case  8: k1 ^= static_cast<uint64_t>(tail[ 7]) << 56; [[fallthrough]];
        case  7: k1 ^= static_cast<uint64_t>(tail[ 6]) << 48; [[fallthrough]];
        case  6: k1 ^= static_cast<uint64_t>(tail[ 5]) << 40; [[fallthrough]];
        case  5: k1 ^= static_cast<uint64_t>(tail[ 4]) << 32; [[fallthrough]];
        case  4: k1 ^= static_cast<uint64_t>(tail[ 3]) << 24; [[fallthrough]];
        case  3: k1 ^= static_cast<uint64_t>(tail[ 2]) << 16; [[fallthrough]];
        case  2: k1 ^= static_cast<uint64_t>(tail[ 1]) << 8;  [[fallthrough]];
        case  1: k1 ^= static_cast<uint64_t>(tail[ 0]);
                 k1 *= c1; k1 = rotl64(k1, 31); k1 *= c2; h1 ^= k1;
    }
    h1 ^= static_cast<uint64_t>(len); h2 ^= static_cast<uint64_t>(len);
    h1 += h2; h2 += h1;
    h1 = fmix64(h1); h2 = fmix64(h2);
    h1 += h2;
    return h1;
}

// Convenience: hash a std::string-like object (or any contiguous byte range)
template<typename T>
inline uint32_t hash32(const T& v, uint32_t seed = 0) {
    return hash32(v.data(), static_cast<int>(v.size()), seed);
}
template<typename T>
inline uint64_t hash64(const T& v, uint32_t seed = 0) {
    return hash64(v.data(), static_cast<int>(v.size()), seed);
}

} // namespace murmur3
