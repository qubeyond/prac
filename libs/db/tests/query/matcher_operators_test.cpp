#include <gtest/gtest.h>

#include "db/query/matcher.hpp"

using namespace db::query;

TEST(MatcherOpTest, EqualityAndRecursive) {
    auto m = QueryEngine::parse({{"user.name", "Alice"}});
    EXPECT_TRUE(m->matches({{"user", {{"name", "Alice"}}}}));
    EXPECT_FALSE(m->matches({{"user", {{"name", "Bob"}}}}));
    EXPECT_FALSE(m->matches({{"admin", {{"name", "Alice"}}}}));
}

TEST(MatcherOpTest, GreaterThanAndComparison) {
    auto m = QueryEngine::parse({{"score", {{"$gt", 50}}}});
    EXPECT_TRUE(m->matches({{"score", 60}}));
    EXPECT_TRUE(m->matches({{"score", 50.1}}));
    EXPECT_FALSE(m->matches({{"score", 50}}));
    EXPECT_FALSE(m->matches({{"score", "60"}}));
}

TEST(MatcherOpTest, LikeOperator) {
    auto m = QueryEngine::parse({{"email", {{"$like", "%.com"}}}});
    EXPECT_TRUE(m->matches({{"email", "test@gmail.com"}}));
    EXPECT_TRUE(m->matches({{"email", "admin@corp.com"}}));
    EXPECT_FALSE(m->matches({{"email", "test@gmail.ru"}}));

    auto m2 = QueryEngine::parse({{"code", {{"$like", "A_1"}}}});
    EXPECT_TRUE(m2->matches({{"code", "AB1"}}));
    EXPECT_FALSE(m2->matches({{"code", "A111"}}));
}

TEST(MatcherOpTest, InOperator) {
    auto m = QueryEngine::parse({{"status", {{"$in", {"active", "pending"}}}}});
    EXPECT_TRUE(m->matches({{"status", "active"}}));
    EXPECT_TRUE(m->matches({{"status", "pending"}}));
    EXPECT_FALSE(m->matches({{"status", "deleted"}}));
}

TEST(MatcherOpTest, ExplicitEquality) {
    auto m = QueryEngine::parse({{"status", {{"$eq", "active"}}}});
    EXPECT_TRUE(m->matches({{"status", "active"}}));
    EXPECT_FALSE(m->matches({{"status", "pending"}}));
}

TEST(MatcherOpTest, DefaultToEquality) {
    auto m = QueryEngine::parse({{"metadata", {{"version", 1}}}});
    EXPECT_TRUE(m->matches({{"metadata", {{"version", 1}}}}));
    EXPECT_FALSE(m->matches({{"metadata", {{"version", 2}}}}));
}