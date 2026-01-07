#pragma once

#include <algorithm>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <vector>

#include "hash_utils.hpp"

namespace common {

template <typename V, typename Hash = MurmurHasher>
class HashMap {
   public:
    struct Item {
        std::string key;
        V value;
    };

   private:
    using Bucket = std::vector<Item>;

    std::vector<Bucket> buckets_;
    size_t size_ = 0;
    float load_factor_threshold_;
    Hash hasher_;
    mutable std::shared_mutex mutex_;

    size_t get_index(std::string_view key, size_t bucket_count) const {
        if (bucket_count == 0) return 0;
        return hasher_(key) % bucket_count;
    }

    void rehash_unlocked() {
        size_t new_capacity = buckets_.empty() ? 16 : buckets_.size() * 2;
        std::vector<Bucket> new_buckets(new_capacity);

        for (auto& bucket : buckets_) {
            for (auto& item : bucket) {
                size_t idx = get_index(item.key, new_capacity);
                new_buckets[idx].push_back(std::move(item));
            }
        }
        buckets_ = std::move(new_buckets);
    }

   public:
    explicit HashMap(size_t initial_capacity = 16, float load_factor = 0.75f)
        : buckets_(std::max(size_t(1), initial_capacity)), load_factor_threshold_(load_factor) {
    }

    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    HashMap(HashMap&& other) noexcept {
        std::unique_lock lock(other.mutex_);
        buckets_ = std::move(other.buckets_);
        size_ = other.size_;
        load_factor_threshold_ = other.load_factor_threshold_;
        hasher_ = std::move(other.hasher_);
        other.size_ = 0;
    }

    void put(std::string_view key, V value) {
        std::unique_lock lock(mutex_);
        if (size_ >= buckets_.size() * load_factor_threshold_) {
            rehash_unlocked();
        }

        auto& bucket = buckets_[get_index(key, buckets_.size())];
        for (auto& item : bucket) {
            if (item.key == key) {
                item.value = std::move(value);
                return;
            }
        }

        bucket.push_back({std::string(key), std::move(value)});
        size_++;
    }

    std::optional<V> get(std::string_view key) const {
        std::shared_lock lock(mutex_);
        if (buckets_.empty()) return std::nullopt;

        const auto& bucket = buckets_[get_index(key, buckets_.size())];
        for (const auto& item : bucket) {
            if (item.key == key) return item.value;
        }
        return std::nullopt;
    }

    bool contains(std::string_view key) const {
        std::shared_lock lock(mutex_);
        if (buckets_.empty()) return false;

        const auto& bucket = buckets_[get_index(key, buckets_.size())];
        for (const auto& item : bucket) {
            if (item.key == key) return true;
        }
        return false;
    }

    bool remove(std::string_view key) {
        std::unique_lock lock(mutex_);
        if (buckets_.empty()) return false;

        auto& bucket = buckets_[get_index(key, buckets_.size())];
        auto it =
            std::find_if(bucket.begin(), bucket.end(), [&](const Item& i) { return i.key == key; });

        if (it != bucket.end()) {
            if (it != std::prev(bucket.end())) {
                *it = std::move(bucket.back());
            }
            bucket.pop_back();
            size_--;
            return true;
        }
        return false;
    }

    void clear() {
        std::unique_lock lock(mutex_);
        for (auto& bucket : buckets_) {
            bucket.clear();
        }
        size_ = 0;
    }

    std::vector<Item> items() const {
        std::shared_lock lock(mutex_);
        std::vector<Item> all_items;
        all_items.reserve(size_);
        for (const auto& bucket : buckets_) {
            for (const auto& item : bucket) {
                all_items.push_back(item);
            }
        }
        return all_items;
    }

    size_t size() const {
        std::shared_lock lock(mutex_);
        return size_;
    }
};

}  // namespace common