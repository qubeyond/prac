#pragma once
#include "cli/command.hpp"

namespace cli {

class App {
   public:
    int run(const Command& cmd);
};

}  // namespace cli