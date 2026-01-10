#include <gtest/gtest.h>

#include "cli/command.hpp"

using namespace cli;

TEST(CommandParserTest, ParsesInsertCorrectly) {
    const char* argv[] = {"./no_sql_dbms", "test_db", "insert", "{\"name\": \"Alice\"}"};
    auto cmd = CommandParser::parse(4, const_cast<char**>(argv));

    EXPECT_EQ(cmd.type, CommandType::INSERT);
    EXPECT_EQ(cmd.db_name, "test_db");
    EXPECT_EQ(cmd.data["name"], "Alice");
}

TEST(CommandParserTest, ThrowsOnInvalidJson) {
    const char* argv[] = {"./no_sql_dbms", "test_db", "insert", "{invalid_json}"};
    EXPECT_THROW(CommandParser::parse(4, const_cast<char**>(argv)), std::invalid_argument);
}

TEST(CommandParserTest, ThrowsOnUnknownCommand) {
    const char* argv[] = {"./no_sql_dbms", "test_db", "jump_around", "{}"};
    EXPECT_THROW(CommandParser::parse(4, const_cast<char**>(argv)), std::invalid_argument);
}