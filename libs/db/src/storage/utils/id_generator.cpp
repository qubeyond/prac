#include "db/storage/utils/id_generator.hpp"

#include <chrono>
#include <iomanip>
#include <random>
#include <sstream>

namespace db::storage {

std::string UlidGenerator::generate() {
    auto now = std::chrono::system_clock::now().time_since_epoch();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now).count();

    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<uint32_t> dis(0, 0xFFFFFFFF);

    std::stringstream ss;
    ss << std::hex << std::setw(12) << std::setfill('0') << ms << "_" << std::setw(8)
       << std::setfill('0') << dis(gen);
    return ss.str();
}

}  // namespace db::storage