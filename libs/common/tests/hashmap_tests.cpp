#include <gtest/gtest.h>

#include <atomic>
#include <set>
#include <string>
#include <thread>
#include <vector>

#include "common/hashmap.hpp"

using namespace common;

TEST(HashMapTest, PutAndGet) {
    HashMap<int> map;
    map.put("a", 1);
    auto res = map.get("a");
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(*res, 1);
    EXPECT_EQ(map.size(), 1);
}

TEST(HashMapTest, Update) {
    HashMap<int> map;
    map.put("key", 10);
    map.put("key", 20);
    auto res = map.get("key");
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(*res, 20);
    EXPECT_EQ(map.size(), 1);
}

TEST(HashMapTest, Remove) {
    HashMap<int> map;
    map.put("x", 100);
    EXPECT_TRUE(map.remove("x"));
    EXPECT_FALSE(map.get("x").has_value());
    EXPECT_EQ(map.size(), 0);
    EXPECT_FALSE(map.remove("x"));
}

TEST(HashMapTest, Rehash) {
    HashMap<int> map(2, 0.5f);
    map.put("1", 10);
    map.put("2", 20);
    map.put("3", 30);
    EXPECT_EQ(map.size(), 3);
    EXPECT_EQ(map.get("1"), 10);
    EXPECT_EQ(map.get("2"), 20);
    EXPECT_EQ(map.get("3"), 30);
}

TEST(HashMapTest, ThreadSafetyStress) {
    HashMap<int> map(16);
    const int num_threads = 8;
    const int ops_per_thread = 500;
    std::vector<std::thread> threads;

    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([&map, i, ops_per_thread]() {
            for (int j = 0; j < ops_per_thread; ++j) {
                std::string key = std::to_string(i) + "_" + std::to_string(j);
                map.put(key, j);
                if (j % 10 == 0) {
                    map.get(key);
                }
                if (j % 50 == 0) {
                    map.remove(key);
                }
            }
        });
    }

    for (auto& t : threads) t.join();

    EXPECT_LE(map.size(), static_cast<size_t>(num_threads * ops_per_thread));
}

TEST(HashMapTest, ConcurrentReadWrite) {
    HashMap<int> map;
    map.put("static", 999);
    std::atomic<bool> running{true};

    std::thread writer([&]() {
        for (int i = 0; i < 1000; ++i) {
            map.put("key_" + std::to_string(i), i);
        }
        running = false;
    });

    std::thread reader([&]() {
        while (running) {
            auto res = map.get("static");
            if (res) {
                EXPECT_EQ(*res, 999);
            }
        }
    });

    writer.join();
    reader.join();
}

TEST(HashMapTest, EdgeCases) {
    HashMap<int> map(1, 0.1f);
    map.put("", 42);
    EXPECT_EQ(map.get(""), 42);

    std::string large_key(1000, 'z');
    map.put(large_key, 1000);
    EXPECT_EQ(map.get(large_key), 1000);

    EXPECT_TRUE(map.contains(""));
    EXPECT_FALSE(map.contains("non_existent"));

    map.clear();
    EXPECT_EQ(map.size(), 0);
    EXPECT_FALSE(map.get("").has_value());
}

TEST(HashMapTest, MoveSemantics) {
    HashMap<int> map;
    map.put("move", 1);

    HashMap<int> moved_map(std::move(map));
    EXPECT_EQ(moved_map.size(), 1);
    EXPECT_EQ(moved_map.get("move"), 1);
    EXPECT_EQ(map.size(), 0);
}

TEST(HashMapTest, Items) {
    HashMap<int> map;
    map.put("a", 1);
    map.put("b", 2);

    auto items = map.items();
    EXPECT_EQ(items.size(), 2);

    std::set<std::pair<std::string, int>> expected = {{"a", 1}, {"b", 2}};
    std::set<std::pair<std::string, int>> actual;
    for (const auto& item : items) {
        actual.insert({item.key, item.value});
    }
    EXPECT_EQ(actual, expected);
}

TEST(HashMapTest, CustomHasher) {
    struct SimpleHasher {
        size_t operator()(std::string_view key) const {
            return key.length();
        }
    };

    HashMap<int, SimpleHasher> map;
    map.put("abc", 123);
    EXPECT_EQ(map.get("abc"), 123);
}

TEST(HashMapTest, RemoveWithCollisionCoverage) {
    struct CollisionHasher {
        size_t operator()(std::string_view) const {
            return 42;
        }
    };

    HashMap<int, CollisionHasher> map;
    map.put("key1", 1);
    map.put("key2", 2);
    map.put("key3", 3);

    EXPECT_TRUE(map.remove("key1"));

    EXPECT_EQ(map.size(), 2);
    EXPECT_EQ(map.get("key2"), 2);
    EXPECT_EQ(map.get("key3"), 3);
    EXPECT_FALSE(map.get("key1").has_value());
}