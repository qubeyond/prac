#include <stdexcept>

#include "cli/command.hpp"

namespace cli {

Command CommandParser::parse(int argc, char* argv[]) {
    if (argc < 4) throw std::invalid_argument("Usage: <db> <cmd> <json> [collection]");

    Command cmd;
    cmd.db_name = argv[1];
    std::string action = argv[2];

    static const std::unordered_map<std::string, CommandType> types = {
        {"insert", CommandType::INSERT},
        {"find", CommandType::FIND},
        {"delete", CommandType::DELETE},
        {"create_index", CommandType::CREATE_INDEX}};

    auto it = types.find(action);
    if (it == types.end()) throw std::invalid_argument("Unknown command: " + action);
    cmd.type = it->second;

    try {
        cmd.data = nlohmann::json::parse(argv[3]);
    } catch (const nlohmann::json::parse_error& e) {
        throw std::invalid_argument("JSON parse error: " + std::string(e.what()));
    }

    if (argc >= 5) cmd.collection_name = argv[4];

    return cmd;
}

}  // namespace cli