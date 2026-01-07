#include <gtest/gtest.h>
#include <sys/resource.h>

#include <filesystem>
#include <fstream>

#include "db/storage/file_manager.hpp"

using namespace db::storage;
namespace fs = std::filesystem;

class FileManagerTest : public ::testing::Test {
   protected:
    void SetUp() override {
        test_path = "fm_test.json";
        fs::remove(test_path);
        fs::remove(test_path.string() + ".tmp");
    }

    void TearDown() override {
        fs::remove(test_path);
        fs::remove(test_path.string() + ".tmp");
    }

    fs::path test_path;
};

TEST_F(FileManagerTest, WriteAndReadBasic) {
    FileManager fm(test_path);
    std::string content = "raw data content";

    fm.write_atomic(content);

    EXPECT_TRUE(fm.exists());
    EXPECT_EQ(fm.read_all(), content);
}

TEST_F(FileManagerTest, AtomicWriteCleanup) {
    FileManager fm(test_path);
    fm.write_atomic("{}");

    fs::path tmp_path = test_path.string() + ".tmp";
    EXPECT_FALSE(fs::exists(tmp_path));
}

TEST_F(FileManagerTest, OverwriteExistingFile) {
    FileManager fm(test_path);
    fm.write_atomic("first");
    fm.write_atomic("second");

    EXPECT_EQ(fm.read_all(), "second");
}

TEST_F(FileManagerTest, ThrowsOnReadNonExistent) {
    FileManager fm("non_existent.file");
    EXPECT_THROW(fm.read_all(), std::runtime_error);
}

TEST_F(FileManagerTest, RemoveFile) {
    FileManager fm(test_path);
    fm.write_atomic("data");
    EXPECT_TRUE(fm.exists());

    fm.remove_file();
    EXPECT_FALSE(fm.exists());
}

TEST_F(FileManagerTest, ThrowsOnTempFileCreationFailure) {
    // Пытаемся писать туда, где нет прав на создание файлов
    // Используем путь, который точно нельзя создать (корневая папка системы)
    FileManager fm("/root/no_access.json");
    EXPECT_THROW(fm.write_atomic("{}"), std::runtime_error);
}

TEST_F(FileManagerTest, PathAccessor) {
    FileManager fm(test_path);
    EXPECT_EQ(fm.path(), test_path);  // Покрываем FileManager::path()
}

TEST_F(FileManagerTest, ThrowsOnRenameFailure) {
    FileManager fm(test_path);
    fm.write_atomic("{}");  // Сначала создаем файл

    // Создаем директорию с именем основного файла, чтобы rename не смог сработать
    // (rename из файла в директорию запрещен)
    fs::remove(test_path);
    fs::create_directory(test_path);

    // Покрывает "Atomic rename failed" и вызов std::filesystem::remove(temp_path)
    EXPECT_THROW(fm.write_atomic("{ \"new\": 1 }"), std::runtime_error);

    fs::remove_all(test_path);
}

TEST_F(FileManagerTest, ThrowsOnWriteErrorFullDisk) {
    // Симуляция ошибки записи (например, через /dev/full, если он доступен в системе)
    if (fs::exists("/dev/full")) {
        FileManager fm("/dev/full");
        EXPECT_THROW(fm.write_atomic("some data"), std::runtime_error);
    }
}