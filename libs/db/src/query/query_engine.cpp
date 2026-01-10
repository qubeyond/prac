#include <functional>
#include <unordered_map>

#include "db/query/matcher.hpp"
#include "db/query/operators.hpp"

namespace db::query {

enum class OpType { Eq, Gt, Lt, In, Like, Or, And, Unknown };

static OpType getOpType(const std::string& key) {
    static const std::unordered_map<std::string, OpType> mapping = {
        {"$eq", OpType::Eq},     {"$gt", OpType::Gt}, {"$lt", OpType::Lt},  {"$in", OpType::In},
        {"$like", OpType::Like}, {"$or", OpType::Or}, {"$and", OpType::And}};
    auto it = mapping.find(key);
    return (it != mapping.end()) ? it->second : OpType::Unknown;
}

static std::unique_ptr<IMatcher> createMatcher(OpType op, const std::string& field,
                                               const nlohmann::json& val) {
    switch (op) {
        case OpType::Gt:
            return std::make_unique<GtMatcher>(field, val);
        case OpType::Lt:
            return std::make_unique<LtMatcher>(field, val);
        case OpType::In:
            return std::make_unique<InMatcher>(field, val);
        case OpType::Like:
            return std::make_unique<LikeMatcher>(field,
                                                 val.is_string() ? val.get<std::string>() : "");
        default:
            return std::make_unique<EqMatcher>(field, val);
    }
}

static void processFieldObject(const std::string& field, const nlohmann::json& obj,
                               std::vector<std::unique_ptr<IMatcher>>& out) {
    if (!obj.is_object() || obj.empty()) {
        out.push_back(std::make_unique<EqMatcher>(field, obj));
        return;
    }

    bool has_op = false;
    for (auto& [key, val] : obj.items()) {
        OpType op = getOpType(key);
        if (op != OpType::Unknown && op != OpType::And && op != OpType::Or) {
            out.push_back(createMatcher(op, field, val));
            has_op = true;
        } else if (key.compare(0, 1, "$") == 0) {
            throw std::invalid_argument("Invalid operator: " + key);
        }
    }

    if (!has_op) out.push_back(std::make_unique<EqMatcher>(field, obj));
}

std::unique_ptr<IMatcher> QueryEngine::parse(const nlohmann::json& query) {
    if (!query.is_object()) throw std::invalid_argument("Query must be an object");

    std::vector<std::unique_ptr<IMatcher>> conditions;

    for (auto& [key, val] : query.items()) {
        OpType op = getOpType(key);

        if (op == OpType::Or || op == OpType::And) {
            if (!val.is_array()) throw std::invalid_argument(key + " requires array");
            std::vector<std::unique_ptr<IMatcher>> sub;
            for (auto& item : val) sub.push_back(parse(item));

            if (op == OpType::Or)
                conditions.push_back(std::make_unique<OrMatcher>(std::move(sub)));
            else
                conditions.push_back(std::make_unique<AndMatcher>(std::move(sub)));
            continue;
        }

        if (key.compare(0, 1, "$") == 0)
            throw std::invalid_argument("Forbidden top-level op: " + key);

        processFieldObject(key, val, conditions);
    }

    if (conditions.empty()) return std::make_unique<AndMatcher>(std::move(conditions));
    if (conditions.size() == 1) return std::move(conditions[0]);
    return std::make_unique<AndMatcher>(std::move(conditions));
}

}  // namespace db::query