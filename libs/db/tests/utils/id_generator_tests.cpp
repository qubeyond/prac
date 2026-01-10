#include <gtest/gtest.h>

#include <regex>
#include <set>
#include <thread>

#include "db/storage/utils/id_generator.hpp"

using namespace db::storage;

TEST(UlidGeneratorTest, FormatValidation) {
    UlidGenerator gen;
    std::string id = gen.generate();
    std::regex pattern("^[0-9a-f]{12}_[0-9a-f]{8}$");
    EXPECT_TRUE(std::regex_match(id, pattern));
}

TEST(UlidGeneratorTest, UniquenessStress) {
    UlidGenerator gen;
    std::set<std::string> ids;
    const int count = 1000;
    for (int i = 0; i < count; ++i) {
        ids.insert(gen.generate());
    }
    EXPECT_EQ(ids.size(), count);
}

TEST(UlidGeneratorTest, ChronologicalOrder) {
    UlidGenerator gen;
    std::string id1 = gen.generate();
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
    std::string id2 = gen.generate();
    EXPECT_LT(id1, id2);
}