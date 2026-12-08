#include <fuzzer/FuzzedDataProvider.h>
#include <cstdint>
#include <cstdlib>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "command.hpp"
#include "resp_parser.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    FuzzedDataProvider fdp(data, size);
    Store store;
    ReplicationInfo info{"master", std::string(40, 'a')};
    std::map<std::string, std::string> model;
    std::set<std::string> volatile_keys;

    while (fdp.remaining_bytes() > 0) {
        auto key = "k" + std::to_string(fdp.ConsumeIntegralInRange<int>(0, 7));
        switch (fdp.ConsumeIntegralInRange<int>(0, 3)) {
            case 0: {
                auto value = fdp.ConsumeRandomLengthString(32);
                if (command::execute({"SET", key, value}, store, info) != "+OK\r\n") std::abort();
                model[key] = value;
                volatile_keys.erase(key);
                break;
            }
            case 1: {
                auto value = fdp.ConsumeRandomLengthString(32);
                auto option = fdp.PickValueInArray({"PX", "EX", "px", "ex"});
                auto amount = fdp.ConsumeBool()
                    ? std::to_string(fdp.ConsumeIntegral<int64_t>())
                    : fdp.ConsumeRandomLengthString(24);
                command::execute({"SET", key, value, option, amount}, store, info);
                volatile_keys.insert(key);
                break;
            }
            case 2: {
                auto reply = command::execute({"GET", key}, store, info);
                if (volatile_keys.count(key)) break;
                auto it = model.find(key);
                auto expected = it == model.end()
                    ? resp::encode_null_bulk_string()
                    : resp::encode_bulk_string(it->second);
                if (reply != expected) std::abort();
                break;
            }
            case 3: {
                auto reply = command::execute({"DEL", key}, store, info);
                if (!volatile_keys.count(key)) {
                    auto expected = model.count(key) ? ":1\r\n" : ":0\r\n";
                    if (reply != expected) std::abort();
                }
                model.erase(key);
                volatile_keys.erase(key);
                break;
            }
        }
    }
    return 0;
}
