#pragma once
#include <nlohmann/json.hpp>
#include <sstream>
#include <string>
#include <vector>

namespace db::query {

class JsonPath {
   public:
    static const nlohmann::json* resolve(const nlohmann::json& doc, const std::string& path) {
        if (path.find('.') == std::string::npos) {
            auto it = doc.find(path);
            return (it != doc.end()) ? &(*it) : nullptr;
        }

        const nlohmann::json* current = &doc;
        std::stringstream ss(path);
        std::string segment;

        while (std::getline(ss, segment, '.')) {
            if (!current->is_object() || !current->contains(segment)) return nullptr;
            current = &(*current)[segment];
        }
        return current;
    }
};

}  // namespace db::query