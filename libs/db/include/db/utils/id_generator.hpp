#pragma once

#include <string>

namespace db::storage {

// LCOV_EXCL_START
class IdGenerator {
   public:
    virtual ~IdGenerator() = default;
    virtual std::string generate() = 0;
};
// LCOV_EXCL_STOP

class UlidGenerator : public IdGenerator {
   public:
    std::string generate() override;
};

}  // namespace db::storage