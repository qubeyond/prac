#include <iostream>

#include "cli/app.hpp"
#include "cli/command.hpp"

int main(int argc, char* argv[]) {
    try {
        auto cmd = cli::CommandParser::parse(argc, argv);
        cli::App app;
        return app.run(cmd);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}