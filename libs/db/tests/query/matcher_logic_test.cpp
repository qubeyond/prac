#include <gtest/gtest.h>

#include "db/query/matcher.hpp"

using namespace db::query;

TEST(MatcherLogicTest, ImplicitAndWithMixedOps) {
    auto m = QueryEngine::parse({{"type", "bot"}, {"age", {{"$gt", 10}, {"$lt", 20}}}});
    EXPECT_TRUE(m->matches({{"type", "bot"}, {"age", 15}}));
    EXPECT_FALSE(m->matches({{"type", "bot"}, {"age", 25}}));
    EXPECT_FALSE(m->matches({{"type", "user"}, {"age", 15}}));
}

TEST(MatcherLogicTest, ComplexNestedOr) {
    auto m = QueryEngine::parse({{"$or", {{{"status", "urgent"}}, {{"priority", {{"$gt", 5}}}}}}});
    EXPECT_TRUE(m->matches({{"status", "urgent"}, {"priority", 1}}));
    EXPECT_TRUE(m->matches({{"priority", 10}}));
    EXPECT_FALSE(m->matches({{"status", "normal"}, {"priority", 3}}));
}

TEST(MatcherErrorTest, InvalidSyntax) {
    EXPECT_THROW(QueryEngine::parse({{"age", {{"$invalid", 1}}}}), std::invalid_argument);
    EXPECT_THROW(QueryEngine::parse({{"$gt", 10}}), std::invalid_argument);
    EXPECT_THROW(QueryEngine::parse({{"status", {{"$in", "not_an_array"}}}}),
                 std::invalid_argument);
}

TEST(MatcherLogicTest, ExplicitAnd) {
    auto m = QueryEngine::parse({{"$and", {{{"age", {{"$gt", 20}}}}, {{"status", "active"}}}}});
    EXPECT_TRUE(m->matches({{"age", 25}, {"status", "active"}}));
    EXPECT_FALSE(m->matches({{"age", 15}, {"status", "active"}}));
    EXPECT_FALSE(m->matches({{"age", 25}, {"status", "inactive"}}));
}