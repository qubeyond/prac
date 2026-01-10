#include "db/storage/database.hpp"

#include <stdexcept>
#include <system_error>
#include <vector>

#include "common/hashmap.hpp"
#include "db/storage/collection.hpp"
#include "db/storage/utils/id_generator.hpp"

namespace db::storage {

struct Database::Impl {
    std::filesystem::path root_dir;
    ::common::HashMap<std::shared_ptr<Collection>> collections;

    explicit Impl(std::filesystem::path dir) : root_dir(std::move(dir)) {
    }
};

Database::Database(std::filesystem::path root_dir) {
    if (root_dir.empty()) {
        throw std::runtime_error("Database root directory path cannot be empty");
    }

    pimpl_ = std::make_unique<Impl>(std::move(root_dir));

    std::error_code ec;
    if (!std::filesystem::exists(pimpl_->root_dir)) {
        if (!std::filesystem::create_directories(pimpl_->root_dir, ec)) {
            throw std::runtime_error("Failed to create database directory: " + ec.message());
        }
    }
}

Database::~Database() = default;
Database::Database(Database&&) noexcept = default;
Database& Database::operator=(Database&&) noexcept = default;

std::shared_ptr<Collection> Database::get_collection(const std::string& name) {
    if (auto cached = pimpl_->collections.get(name)) {
        return *cached;
    }

    auto col_path = pimpl_->root_dir / (name + ".json");
    auto col = std::make_shared<Collection>(col_path, std::make_unique<UlidGenerator>());

    try {
        if (std::filesystem::exists(col_path)) {
            col->load();
        }
    } catch (const std::exception& e) {
        throw std::runtime_error("Failed to load collection '" + name + "': " + e.what());
    }

    pimpl_->collections.put(name, col);
    return col;
}

void Database::drop_collection(const std::string& name) {
    auto col_path = pimpl_->root_dir / (name + ".json");
    std::error_code ec;

    pimpl_->collections.remove(name);

    if (std::filesystem::exists(col_path)) {
        if (!std::filesystem::remove(col_path, ec)) {
            throw std::runtime_error("Failed to delete collection file '" + name +
                                     "': " + ec.message());
        }
    }
}

void Database::flush_all() {
    std::vector<std::string> errors;
    auto items = pimpl_->collections.items();

    for (auto& item : items) {
        try {
            item.value->flush();
        } catch (const std::exception& e) {
            errors.push_back(item.key + ": " + e.what());
        }
    }

    if (!errors.empty()) {
        std::string full_msg = "Failed to flush some collections:\n";
        for (const auto& err : errors) {
            full_msg += " - " + err + "\n";
        }
        throw std::runtime_error(full_msg);
    }
}

}  // namespace db::storage