#include <fuzzer/FuzzedDataProvider.h>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>
#include "resp_parser.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    FuzzedDataProvider fdp(data, size);
    std::vector<std::string> args;
    auto count = fdp.ConsumeIntegralInRange<size_t>(0, 16);
    for (size_t i = 0; i < count; i++) args.push_back(fdp.ConsumeRandomLengthString(256));

    auto encoded = resp::encode_array(args);
    auto full = resp::parse(encoded.data(), encoded.size());
    if (full.bytes_consumed != encoded.size()) std::abort();
    if (full.args != args) std::abort();

    auto cut = fdp.ConsumeIntegralInRange<size_t>(0, encoded.size() - 1);
    auto partial = resp::parse(encoded.data(), cut);
    if (partial.bytes_consumed != 0) std::abort();
    return 0;
}
