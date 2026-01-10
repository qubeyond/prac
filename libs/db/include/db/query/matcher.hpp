#pragma once
#include <memory>
#include <nlohmann/json.hpp>
#include <vector>

namespace db::query {

class IMatcher {
   public:
    virtual ~IMatcher() = default;
    virtual bool matches(const nlohmann::json& doc) const = 0;
};

class QueryEngine {
   public:
    static std::unique_ptr<IMatcher> parse(const nlohmann::json& query);
};

}  // namespace db::query