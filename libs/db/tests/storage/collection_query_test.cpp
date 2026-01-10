#include <gtest/gtest.h>

#include <filesystem>

#include "db/storage/collection.hpp"
#include "db/storage/utils/id_generator.hpp"

using namespace db::storage;

class CollectionQueryTest : public ::testing::Test {
   protected:
    void SetUp() override {
        path = "collection_test_db.json";
        std::filesystem::remove(path);
        col = std::make_unique<Collection>(path, std::make_unique<db::storage::UlidGenerator>());

        col->insert({{"name", "A"}, {"age", 20}, {"meta", {{"dept", "dev"}}}});
        col->insert({{"name", "B"}, {"age", 30}, {"meta", {{"dept", "dev"}}}});
        col->insert({{"name", "C"}, {"age", 40}, {"meta", {{"dept", "hr"}}}});
    }

    void TearDown() override {
        col.reset();
        std::filesystem::remove(path);
    }

    std::filesystem::path path;
    std::unique_ptr<Collection> col;
};

TEST_F(CollectionQueryTest, FindWithRecursivePath) {
    auto res = col->find({{"meta.dept", "dev"}});
    EXPECT_EQ(res.size(), 2);
}

TEST_F(CollectionQueryTest, FindByIdOptimization) {
    auto id = col->insert({{"name", "X"}});
    auto res = col->find({{"_id", id}});
    ASSERT_EQ(res.size(), 1);
    EXPECT_EQ(res[0]["name"], "X");
}

TEST_F(CollectionQueryTest, DeleteManyByLogic) {
    size_t removed = col->delete_many({{"meta.dept", "dev"}});
    EXPECT_EQ(removed, 2);
    EXPECT_EQ(col->size(), 1);

    auto remaining = col->find(nlohmann::json::object());
    EXPECT_EQ(remaining[0]["meta"]["dept"], "hr");
}

TEST_F(CollectionQueryTest, EmptyQueryMatchesAll) {
    auto res = col->find(nlohmann::json::object());
    EXPECT_EQ(res.size(), 3);
}