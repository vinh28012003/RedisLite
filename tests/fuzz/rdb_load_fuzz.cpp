#include <cstdint>
#include <stdexcept>
#include <string>
#include "rdb.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    Store store;
    try {
        rdb::load(std::string(reinterpret_cast<const char*>(data), size), store);
    } catch (const std::runtime_error&) {
    }
    return 0;
}
