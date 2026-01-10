#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>

#include "db/storage/collection.hpp"
#include "db/storage/database.hpp"

using namespace db::storage;
namespace fs = std::filesystem;

class DatabaseTest : public ::testing::Test {
   protected:
    void SetUp() override {
        test_dir = "test_db_run";
        fs::remove_all(test_dir);
    }
    void TearDown() override {
        if (fs::exists(test_dir)) {
            fs::permissions(test_dir, fs::perms::owner_all);
            fs::remove_all(test_dir);
        }
    }
    fs::path test_dir;
};

TEST_F(DatabaseTest, LifecycleAndCaching) {
    Database db(test_dir);
    auto c1 = db.get_collection("users");
    auto c2 = db.get_collection("users");
    EXPECT_EQ(c1.get(), c2.get());

    c1->insert(nlohmann::json{{"name", "admin"}});
    db.flush_all();
    EXPECT_TRUE(fs::exists(test_dir / "users.json"));
}

TEST_F(DatabaseTest, DropCollectionFull) {
    Database db(test_dir);
    auto col = db.get_collection("temp");
    col->insert(nlohmann::json{{"to_delete", true}});
    db.flush_all();

    EXPECT_TRUE(fs::exists(test_dir / "temp.json"));
    db.drop_collection("temp");
    EXPECT_FALSE(fs::exists(test_dir / "temp.json"));

    auto col_new = db.get_collection("temp");
    EXPECT_NE(col.get(), col_new.get());
}

TEST_F(DatabaseTest, ThrowsOnInvalidPath) {
    EXPECT_THROW(Database db(""), std::runtime_error);
}

TEST_F(DatabaseTest, ThrowsOnNoAccess) {
    fs::create_directories(test_dir);
    fs::permissions(test_dir, fs::perms::none);

    Database db(test_dir);
    EXPECT_THROW(db.get_collection("any"), std::runtime_error);
}

TEST_F(DatabaseTest, FlushAllAggregatesErrors) {
    Database db(test_dir);
    auto c1 = db.get_collection("ok");
    auto c2 = db.get_collection("fail");

    c1->insert(nlohmann::json{{"v", 1}});
    c2->insert(nlohmann::json{{"v", 2}});

    fs::create_directory(test_dir / "fail.json");

    try {
        db.flush_all();
        FAIL();
    } catch (const std::runtime_error& e) {
        std::string msg = e.what();
        EXPECT_NE(msg.find("fail"), std::string::npos);
        EXPECT_TRUE(fs::exists(test_dir / "ok.json"));
    }
    fs::remove(test_dir / "fail.json");
}

TEST_F(DatabaseTest, PersistenceAcrossInstances) {
    std::string id;
    {
        Database db(test_dir);
        auto col = db.get_collection("store");
        id = col->insert(nlohmann::json{{"key", "val"}});
        db.flush_all();
    }
    {
        Database db(test_dir);
        auto col = db.get_collection("store");
        auto doc = col->get(id);
        ASSERT_TRUE(doc.has_value());
        EXPECT_EQ((*doc)["key"], "val");
    }
}

TEST_F(DatabaseTest, MoveOperations) {
    Database db1(test_dir);
    db1.get_collection("col1");

    Database db2(std::move(db1));
    EXPECT_NE(db2.get_collection("col1"), nullptr);

    Database db3(test_dir.string() + "_new");
    db3 = std::move(db2);
    EXPECT_NE(db3.get_collection("col1"), nullptr);

    std::filesystem::remove_all(test_dir.string() + "_new");
}

TEST_F(DatabaseTest, ThrowsOnCreateDirectoryFailure) {
    fs::path invalid_path = "/proc/invalid_dir";
    EXPECT_THROW(Database db(invalid_path), std::runtime_error);
}

TEST_F(DatabaseTest, ThrowsOnDeleteFileFailure) {
    Database db(test_dir);
    auto col = db.get_collection("locked");
    col->insert(nlohmann::json{{"a", 1}});
    db.flush_all();

    fs::path col_path = test_dir / "locked.json";

    fs::permissions(test_dir, fs::perms::owner_read | fs::perms::owner_exec);

    EXPECT_THROW(db.drop_collection("locked"), std::runtime_error);

    fs::permissions(test_dir, fs::perms::owner_all);
}