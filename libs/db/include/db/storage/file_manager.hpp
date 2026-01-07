#pragma once

#include <filesystem>
#include <string>

namespace db::storage {

class FileManager {
   public:
    explicit FileManager(std::filesystem::path path);

    std::string read_all() const;
    void write_atomic(const std::string& data) const;
    bool exists() const;
    void remove_file() const;
    const std::filesystem::path& path() const;

   private:
    std::filesystem::path path_;
};

}  // namespace db::storage