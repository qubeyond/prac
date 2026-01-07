#include "db/storage/file_manager.hpp"

#include <fstream>
#include <system_error>

namespace db::storage {

FileManager::FileManager(std::filesystem::path path) : path_(std::move(path)) {
}

std::string FileManager::read_all() const {
    std::ifstream file(path_, std::ios::in | std::ios::binary);
    if (!file) {
        throw std::runtime_error("Failed to open file for reading: " + path_.string());
    }
    return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

void FileManager::write_atomic(const std::string& data) const {
    auto temp_path = path_;
    temp_path.replace_extension(".tmp");

    {
        std::ofstream file(temp_path, std::ios::out | std::ios::binary);
        if (!file) {
            throw std::runtime_error("Failed to open temp file for writing: " + temp_path.string());
        }
        file << data;
        if (file.bad() || !file) {
            throw std::runtime_error("IO error during writing to temp file");
        }
    }

    std::error_code ec;
    std::filesystem::rename(temp_path, path_, ec);
    if (ec) {
        std::error_code remove_ec;
        std::filesystem::remove(temp_path, remove_ec);
        throw std::runtime_error("Atomic rename failed: " + ec.message());
    }
}

bool FileManager::exists() const {
    return std::filesystem::exists(path_);
}

void FileManager::remove_file() const {
    std::filesystem::remove(path_);
}

const std::filesystem::path& FileManager::path() const {
    return path_;
}

}  // namespace db::storage