#include "db/storage/collection.hpp"

#include <common/hashmap.hpp>
#include <nlohmann/json.hpp>
#include <stdexcept>

#include "db/storage/file_manager.hpp"
#include "db/utils/id_generator.hpp"

namespace db::storage {

struct Collection::Impl {
    FileManager file_manager;
    std::unique_ptr<IdGenerator> id_gen;
    ::common::HashMap<nlohmann::json> storage;

    Impl(std::filesystem::path p, std::unique_ptr<IdGenerator> gen)
        : file_manager(std::move(p)), id_gen(std::move(gen)) {
    }
};

Collection::Collection(std::filesystem::path path, std::unique_ptr<IdGenerator> id_gen)
    : pimpl_(std::make_unique<Impl>(std::move(path), std::move(id_gen))) {
}

Collection::~Collection() = default;
Collection::Collection(Collection&&) noexcept = default;
Collection& Collection::operator=(Collection&&) noexcept = default;

std::string Collection::insert(json doc) {
    if (!doc.is_object()) {
        throw std::invalid_argument("Document must be a JSON object");
    }

    std::string id;
    if (doc.contains("_id") && doc["_id"].is_string()) {
        id = doc["_id"].get<std::string>();
    } else {
        id = pimpl_->id_gen->generate();
        doc["_id"] = id;
    }

    pimpl_->storage.put(id, std::move(doc));
    return id;
}

std::optional<Collection::json> Collection::get(const std::string& id) const {
    return pimpl_->storage.get(id);
}

bool Collection::remove(const std::string& id) {
    return pimpl_->storage.remove(id);
}

void Collection::load() {
    if (!pimpl_->file_manager.exists()) return;

    nlohmann::json root;
    try {
        root = nlohmann::json::parse(pimpl_->file_manager.read_all());
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("Load/Parse failed: ") + e.what());
    }

    if (!root.is_array()) {
        throw std::runtime_error("Expected JSON array");
    }

    pimpl_->storage.clear();
    for (auto& doc : root) {
        if (doc.is_object() && doc.contains("_id")) {
            const auto& id_node = doc["_id"];
            if (id_node.is_string()) {
                std::string id = id_node.get<std::string>();
                pimpl_->storage.put(id, std::move(doc));
            }
        }
    }
}

void Collection::flush() {
    nlohmann::json root = nlohmann::json::array();
    auto items = pimpl_->storage.items();
    for (auto& item : items) {
        root.push_back(std::move(item.value));
    }
    pimpl_->file_manager.write_atomic(root.dump(4));
}

size_t Collection::size() const {
    return pimpl_->storage.size();
}

}  // namespace db::storage