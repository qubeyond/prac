#pragma once

#include <cstdint>
#include <string_view>

namespace storage {

uint32_t murmur_hash_32(std::string_view key, uint32_t seed = 0xADC83B19);

struct MurmurHasher {
    size_t operator()(std::string_view key) const {
        return static_cast<size_t>(murmur_hash_32(key));
    }
};

}  // namespace storage