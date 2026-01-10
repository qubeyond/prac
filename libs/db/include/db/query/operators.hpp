#pragma once
#include <memory>
#include <nlohmann/json.hpp>
#include <regex>
#include <string>
#include <vector>

#include "db/query/matcher.hpp"
#include "db/query/utils/json_path.hpp"

namespace db::query {

class BaseMatcher : public IMatcher {
   protected:
    std::string field_;
    explicit BaseMatcher(std::string field) : field_(std::move(field)) {
    }
};

class EqMatcher : public BaseMatcher {
    nlohmann::json val_;

   public:
    EqMatcher(std::string f, nlohmann::json v) : BaseMatcher(std::move(f)), val_(std::move(v)) {
    }
    bool matches(const nlohmann::json& doc) const override {
        auto target = JsonPath::resolve(doc, field_);
        return target && *target == val_;
    }
};

class GtMatcher : public BaseMatcher {
    nlohmann::json val_;

   public:
    GtMatcher(std::string f, nlohmann::json v) : BaseMatcher(std::move(f)), val_(std::move(v)) {
    }
    bool matches(const nlohmann::json& doc) const override {
        auto target = JsonPath::resolve(doc, field_);
        if (!target || !target->is_number() || !val_.is_number()) return false;
        return *target > val_;
    }
};

class LtMatcher : public BaseMatcher {
    nlohmann::json val_;

   public:
    LtMatcher(std::string f, nlohmann::json v) : BaseMatcher(std::move(f)), val_(std::move(v)) {
    }
    bool matches(const nlohmann::json& doc) const override {
        auto target = JsonPath::resolve(doc, field_);
        if (!target || !target->is_number() || !val_.is_number()) return false;
        return *target < val_;
    }
};

class LikeMatcher : public BaseMatcher {
    std::regex regex_;

   public:
    LikeMatcher(std::string f, const std::string& pattern) : BaseMatcher(std::move(f)) {
        std::string re_str = "^";
        for (char c : pattern) {
            if (c == '%')
                re_str += ".*";
            else if (c == '_')
                re_str += ".";
            else if (std::string(".+^$()[]{}|\\").find(c) != std::string::npos)
                re_str += "\\" + std::string(1, c);
            else
                re_str += c;
        }
        regex_ = std::regex(re_str + "$");
    }
    bool matches(const nlohmann::json& doc) const override {
        auto target = JsonPath::resolve(doc, field_);
        return target && target->is_string() &&
               std::regex_match(target->get<std::string>(), regex_);
    }
};

class InMatcher : public BaseMatcher {
    nlohmann::json vals_;

   public:
    InMatcher(std::string f, nlohmann::json v) : BaseMatcher(std::move(f)), vals_(std::move(v)) {
        if (!vals_.is_array()) throw std::invalid_argument("$in requires an array");
    }
    bool matches(const nlohmann::json& doc) const override {
        auto target = JsonPath::resolve(doc, field_);
        if (!target) return false;
        for (const auto& v : vals_)
            if (v == *target) return true;
        return false;
    }
};

class CompositeMatcher : public IMatcher {
   protected:
    std::vector<std::unique_ptr<IMatcher>> children_;
    explicit CompositeMatcher(std::vector<std::unique_ptr<IMatcher>> c) : children_(std::move(c)) {
    }
};

class AndMatcher : public CompositeMatcher {
   public:
    explicit AndMatcher(std::vector<std::unique_ptr<IMatcher>> c) : CompositeMatcher(std::move(c)) {
    }
    bool matches(const nlohmann::json& doc) const override {
        for (const auto& child : children_)
            if (!child->matches(doc)) return false;
        return true;
    }
};

class OrMatcher : public CompositeMatcher {
   public:
    explicit OrMatcher(std::vector<std::unique_ptr<IMatcher>> c) : CompositeMatcher(std::move(c)) {
    }
    bool matches(const nlohmann::json& doc) const override {
        for (const auto& child : children_)
            if (child->matches(doc)) return true;
        return false;
    }
};

}  // namespace db::query