#include "prx/libSceIcu/ResourceContainers.hpp"
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <source_location>
#include <stdexcept>
#include <cstring>
#include <string>

namespace {

void Require(bool value, std::source_location location = std::source_location::current()) {
    if (value) return;
    std::fprintf(stderr, "ICU resource container check failed at line %u\n", location.line());
    std::abort();
}

template<class TCall>
void RequireRejected(TCall call, std::source_location location = std::source_location::current()) {
    errno = 77;
    try {
        call();
    } catch (const std::invalid_argument&) {
        Require(errno == 77, location);
        return;
    }
    Require(false, location);
}

template<class TValue>
TValue* Unmapped() {
    return reinterpret_cast<TValue*>(std::uintptr_t{0x1000});
}

struct Bundle {
    alignas(4) char local[16] = "\0\0\0\0aa\0cc";
    char pool[16] = "bb\0dd";
    Icu::ResourceDataValueObject value{};

    Bundle() {
        value.data.root = reinterpret_cast<const std::int32_t*>(local);
        value.data.poolBundleKeys = pool;
        value.data.localKeyLimit = 16;
        value.data.poolStringIndex16Limit = 100;
        value.data.poolStringIndexLimit = 5000;
    }
};

void Construction() {
    const std::uint16_t items16[1]{};
    const std::uint32_t items32[1]{};
    const std::uint16_t keys16[1]{};
    const std::int32_t keys32[1]{};
    Icu::ResourceArrayObject array{items16, items32, 9};
    _ZN6icu_6813ResourceArrayC1Ev_nid_postfix(&array);
    Require(!array.items16 && !array.items32 && array.length == 0);
    for (const auto construct : {_ZN6icu_6813ResourceArrayC1EPKtPKjiRKNS_14ResourceTracerE_nid_postfix, _ZN6icu_6813ResourceArrayC2EPKtPKjiRKNS_14ResourceTracerE_nid_postfix}) {
        _ZN6icu_6813ResourceArrayC2Ev_nid_postfix(&array);
        construct(&array, items16, items32, 3, nullptr);
        Require(array.items16 == items16 && array.items32 == items32 && array.length == 3);
    }
    Icu::ResourceTableObject table{keys16, keys32, items16, items32, 9};
    for (const auto construct : {_ZN6icu_6813ResourceTableC1Ev_nid_postfix, _ZN6icu_6813ResourceTableC2Ev_nid_postfix}) {
        construct(&table);
        Require(!table.keys16 && !table.keys32 && !table.items16 && !table.items32 && _ZNK6icu_6813ResourceTable7getSizeEv_nid_postfix(&table) == 0);
        _ZN6icu_6813ResourceTableC2EPKtPKiS2_PKjiRKNS_14ResourceTracerE_nid_postfix(&table, keys16, keys32, items16, items32, 4, nullptr);
        Require(table.keys16 == keys16 && table.keys32 == keys32 && table.items16 == items16 && table.items32 == items32);
        Require(_ZNK6icu_6813ResourceTable7getSizeEv_nid_postfix(&table) == 4);
    }
}

void Arrays() {
    Bundle bundle;
    const std::uint16_t items16[] = {99, 100, 107};
    const std::uint32_t items32[] = {0x12345678, 0x90000001};
    const Icu::ResourceArrayObject strings{items16, nullptr, 3};
    const std::uint32_t expected[] = {0x60000000 + 99, 0x60000000 + 5000, 0x60000000 + 5007};
    for (std::int32_t index = 0; index < 3; ++index) {
        Require(_ZNK6icu_6813ResourceArray19internalGetResourceEPK12ResourceDatai_nid_postfix(&strings, &bundle.value.data, index) == expected[index]);
        Require(_ZNK6icu_6813ResourceArray8getValueEiRNS_13ResourceValueE_nid_postfix(&strings, index, &bundle.value) == 1 && bundle.value.resource == expected[index]);
    }
    const Icu::ResourceArrayObject resources{nullptr, items32, 2};
    Require(_ZNK6icu_6813ResourceArray8getValueEiRNS_13ResourceValueE_nid_postfix(&resources, 1, &bundle.value) == 1 && bundle.value.resource == 0x90000001);
    Require(_ZNK6icu_6813ResourceArray8getValueEiRNS_13ResourceValueE_nid_postfix(&resources, 2, &bundle.value) == 0);
    Require(_ZNK6icu_6813ResourceArray8getValueEiRNS_13ResourceValueE_nid_postfix(&resources, -1, &bundle.value) == 0 && bundle.value.resource == 0x90000001);
}

void Tables() {
    Bundle bundle;
    const std::uint16_t keys16[] = {4, 16, 7, 19};
    const std::int32_t keys32[] = {4, INT32_MIN, 7, INT32_MIN + 3};
    const std::uint16_t items16[] = {1, 2, 3, 104};
    const std::uint32_t items32[] = {11, 12, 13, 14};
    const char* const names[] = {"aa", "bb", "cc", "dd"};
    const Icu::ResourceTableObject small{keys16, nullptr, items16, nullptr, 4};
    const Icu::ResourceTableObject large{nullptr, keys32, nullptr, items32, 4};
    for (std::int32_t index = 0; index < 4; ++index) {
        const std::uint32_t string = 0x60000000u + (index == 3 ? 5004u : items16[index]);
        const char* key = nullptr;
        Require(_ZNK6icu_6813ResourceTable14getKeyAndValueEiRPKcRNS_13ResourceValueE_nid_postfix(&small, index, &key, &bundle.value) == 1);
        Require(std::strcmp(key, names[index]) == 0 && bundle.value.resource == string);
        Require(_ZNK6icu_6813ResourceTable14getKeyAndValueEiRPKcRNS_13ResourceValueE_nid_postfix(&large, index, &key, &bundle.value) == 1);
        Require(std::strcmp(key, names[index]) == 0 && bundle.value.resource == items32[index]);
        Require(_ZNK6icu_6813ResourceTable9findValueEPKcRNS_13ResourceValueE_nid_postfix(&small, names[index], &bundle.value) == 1 && bundle.value.resource == string);
        Require(_ZNK6icu_6813ResourceTable9findValueEPKcRNS_13ResourceValueE_nid_postfix(&large, names[index], &bundle.value) == 1 && bundle.value.resource == items32[index]);
    }
    for (const char* missing : {"", "a", "aaa", "bc", "e"}) {
        Require(_ZNK6icu_6813ResourceTable9findValueEPKcRNS_13ResourceValueE_nid_postfix(&small, missing, &bundle.value) == 0);
    }
    const char* key = names[0];
    Require(_ZNK6icu_6813ResourceTable14getKeyAndValueEiRPKcRNS_13ResourceValueE_nid_postfix(&small, 4, &key, &bundle.value) == 0 && key == names[0]);
}

void Unreadable() {
    Bundle bundle;
    RequireRejected([] { _ZNK6icu_6813ResourceTable7getSizeEv_nid_postfix(Unmapped<Icu::ResourceTableObject>()); });
    RequireRejected([] { _ZN6icu_6813ResourceArrayC1Ev_nid_postfix(Unmapped<Icu::ResourceArrayObject>()); });
    const Icu::ResourceArrayObject array{Unmapped<std::uint16_t>(), nullptr, 1};
    RequireRejected([&] { _ZNK6icu_6813ResourceArray8getValueEiRNS_13ResourceValueE_nid_postfix(&array, 0, &bundle.value); });
}

}

int main() {
    Construction();
    Arrays();
    Tables();
    Unreadable();
}
