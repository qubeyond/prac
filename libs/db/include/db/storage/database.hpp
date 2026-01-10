#pragma once

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace db::storage {

class Collection;

class Database {
   public:
    explicit Database(std::filesystem::path root_dir);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    Database(Database&&) noexcept;
    Database& operator=(Database&&) noexcept;

    std::shared_ptr<Collection> get_collection(const std::string& name);
    void drop_collection(const std::string& name);
    void flush_all();

   private:
    struct Impl;
    std::unique_ptr<Impl> pimpl_;
};

}  // namespace db::storage