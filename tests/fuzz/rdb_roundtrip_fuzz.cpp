#include <fuzzer/FuzzedDataProvider.h>
#include <cstdint>
#include <cstdlib>
#include <string>
#include "rdb.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    FuzzedDataProvider fdp(data, size);
    Store original;
    auto count = fdp.ConsumeIntegralInRange<size_t>(0, 32);
    for (size_t i = 0; i < count; i++) {
        auto key = fdp.ConsumeRandomLengthString(64);
        auto value = fdp.ConsumeRandomLengthString(512);
        if (fdp.ConsumeBool()) {
            original.set(key, value, fdp.ConsumeIntegralInRange<int64_t>(60'000, 10'000'000'000));
        } else {
            original.set(key, value);
        }
    }

    Store loaded;
    rdb::load(rdb::serialize(original), loaded);

    if (loaded.size() != original.size()) std::abort();
    for (const auto& [key, entry] : original.data()) {
        auto it = loaded.data().find(key);
        if (it == loaded.data().end()) std::abort();
        if (it->second.value != entry.value) std::abort();
        if (it->second.expiry.has_value() != entry.expiry.has_value()) std::abort();
    }
    return 0;
}
