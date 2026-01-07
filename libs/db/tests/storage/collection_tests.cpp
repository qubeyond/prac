#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>

#include "db/storage/collection.hpp"
#include "db/utils/id_generator.hpp"

using namespace db::storage;
namespace fs = std::filesystem;

class ManualMockIdGenerator : public IdGenerator {
   public:
    std::string expected_id;
    std::string generate() override {
        return expected_id;
    }
};

class CollectionTest : public ::testing::Test {
   protected:
    void SetUp() override {
        test_path = "col_test.json";
        fs::remove(test_path);
    }
    void TearDown() override {
        fs::remove(test_path);
    }
    fs::path test_path;
};

TEST_F(CollectionTest, InsertGeneratesId) {
    auto mock = std::make_unique<ManualMockIdGenerator>();
    mock->expected_id = "test_123";

    Collection col(test_path, std::move(mock));
    nlohmann::json doc = {{"key", "value"}};

    std::string id = col.insert(doc);

    EXPECT_EQ(id, "test_123");
    auto res = col.get(id);
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ((*res)["_id"], "test_123");
}

TEST_F(CollectionTest, RespectsExistingId) {
    Collection col(test_path, std::make_unique<UlidGenerator>());
    nlohmann::json doc = {{"_id", "custom_id"}, {"data", 42}};

    std::string id = col.insert(doc);
    EXPECT_EQ(id, "custom_id");
}

TEST_F(CollectionTest, ThrowsOnNonObject) {
    Collection col(test_path, std::make_unique<UlidGenerator>());
    EXPECT_THROW(col.insert(nlohmann::json::array()), std::invalid_argument);
}

TEST_F(CollectionTest, LoadFiltersBrokenDocs) {
    {
        std::ofstream out(test_path);
        out << R"([{"_id": "ok", "val": 1}, {"no_id": 2}])";
    }
    Collection col(test_path, std::make_unique<UlidGenerator>());
    col.load();

    EXPECT_EQ(col.size(), 1);
    EXPECT_TRUE(col.get("ok").has_value());
}

TEST_F(CollectionTest, PersistenceIntegration) {
    std::string id;
    {
        Collection col(test_path, std::make_unique<UlidGenerator>());
        id = col.insert({{"persist", true}});
        col.flush();
    }

    Collection col2(test_path, std::make_unique<UlidGenerator>());
    col2.load();
    EXPECT_EQ(col2.size(), 1);
    EXPECT_TRUE(col2.get(id).has_value());
}

TEST_F(CollectionTest, MoveSemantics) {
    Collection col1(test_path, std::make_unique<UlidGenerator>());
    std::string id = col1.insert({{"a", 1}});

    Collection col2(std::move(col1));
    EXPECT_EQ(col2.size(), 1);
    EXPECT_TRUE(col2.get(id).has_value());
}

TEST_F(CollectionTest, MoveAssignment) {
    Collection col1(test_path, std::make_unique<UlidGenerator>());
    col1.insert({{"x", 1}});

    Collection col2(test_path.string() + ".2", std::make_unique<UlidGenerator>());
    col2 = std::move(col1);  // Покрываем operator=(Collection&&)

    EXPECT_EQ(col2.size(), 1);
}

TEST_F(CollectionTest, RemoveExistingAndNonExisting) {
    Collection col(test_path, std::make_unique<UlidGenerator>());
    auto id = col.insert({{"a", 1}});

    EXPECT_TRUE(col.remove(id));   // Покрываем удаление (true)
    EXPECT_FALSE(col.remove(id));  // Покрываем удаление (false)
    EXPECT_EQ(col.size(), 0);
}

TEST_F(CollectionTest, LoadThrowsOnInvalidFormat) {
    // Покрываем throw std::runtime_error("Expected JSON array")
    {
        std::ofstream out(test_path);
        out << "{\"not_an_array\": true}";
    }
    Collection col(test_path, std::make_unique<UlidGenerator>());
    EXPECT_THROW(col.load(), std::runtime_error);
}

TEST_F(CollectionTest, LoadThrowsOnParseError) {
    // Покрываем блок catch (const std::exception& e)
    {
        std::ofstream out(test_path);
        out << "[ { \"incomplete\": ";  // Битая структура JSON
    }
    Collection col(test_path, std::make_unique<UlidGenerator>());
    EXPECT_THROW(col.load(), std::runtime_error);
}