#include <cstdint>
#include <cstdlib>
#include "resp_parser.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    auto result = resp::parse(reinterpret_cast<const char*>(data), size);
    if (result.bytes_consumed > size) std::abort();
    if (result.bytes_consumed == 0 && !result.args.empty()) std::abort();
    return 0;
}
