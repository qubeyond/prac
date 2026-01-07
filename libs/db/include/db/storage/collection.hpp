#pragma once

#include <filesystem>
#include <memory>
#include <nlohmann/json_fwd.hpp>
#include <optional>
#include <string>

namespace db::storage {

class IdGenerator;

class Collection {
   public:
    using json = nlohmann::json;

    explicit Collection(std::filesystem::path path, std::unique_ptr<IdGenerator> id_gen);
    ~Collection();

    Collection(const Collection&) = delete;
    Collection& operator=(const Collection&) = delete;

    Collection(Collection&&) noexcept;
    Collection& operator=(Collection&&) noexcept;

    std::string insert(json doc);
    std::optional<json> get(const std::string& id) const;
    bool remove(const std::string& id);
    void load();
    void flush();
    size_t size() const;

   private:
    struct Impl;
    std::unique_ptr<Impl> pimpl_;
};

}  // namespace db::storage