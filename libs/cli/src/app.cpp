#include "cli/app.hpp"

#include <db/storage/collection.hpp>
#include <db/storage/database.hpp>
#include <iostream>

namespace cli {

int App::run(const Command& cmd) {
    try {
        using namespace db::storage;
        Database db(cmd.db_name);

        auto col = db.get_collection(cmd.collection_name);
        if (!col) {
            std::cerr << "Error: Collection not found\n";
            return 1;
        }

        switch (cmd.type) {
            case CommandType::INSERT:
                col->insert(cmd.data);
                db.flush_all();
                std::cout << "Success: Document inserted\n";
                break;

            case CommandType::FIND: {
                auto results = col->find(cmd.data);
                std::cout << nlohmann::json(results).dump(4) << "\n";
                break;
            }

            case CommandType::DELETE:
                std::cout << "Deleted " << col->delete_many(cmd.data) << " docs\n";
                db.flush_all();
                break;

            default:
                std::cerr << "Command not implemented\n";
                return 1;
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Runtime Error: " << e.what() << "\n";
        return 1;
    }
}

}  // namespace cli