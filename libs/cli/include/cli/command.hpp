#pragma once
#include <nlohmann/json.hpp>
#include <string>

namespace cli {

enum class CommandType { INSERT, FIND, DELETE, CREATE_INDEX, UNKNOWN };

struct Command {
    CommandType type = CommandType::UNKNOWN;
    std::string db_name;
    std::string collection_name = "default";
    nlohmann::json data;
};

class CommandParser {
   public:
    static Command parse(int argc, char* argv[]);
};

}  // namespace cli