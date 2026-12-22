#include "prx/libSceIcu/UnicodeSetInline.hpp"
#include "prx/libSceIcu/Configuration.hpp"
#include "prx/libSceIcu/UnicodeSetObject.hpp"
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <source_location>
#include <stdexcept>
#include <cstring>

namespace {

void Require(bool value, std::source_location location = std::source_location::current()) {
    if (value) return;
    std::fprintf(stderr, "ICU UnicodeSet inline member check failed at line %u\n", location.line());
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

void* APS5_VABI Allocate(const void*, std::size_t size) {
    return std::malloc(size);
}

void* APS5_VABI Reallocate(const void*, void* block, std::size_t size) {
    return std::realloc(block, size);
}

void APS5_VABI Release(const void*, void* block) {
    std::free(block);
}

struct GuestSet {
    alignas(8) unsigned char raw[200]{};

    GuestSet(std::int32_t start, std::int32_t end) {
        _ZN6icu_6810UnicodeSetC1Eii_nid_postfix(raw, start, end);
    }

    ~GuestSet() {
        _ZN6icu_6810UnicodeSetD1Ev_nid_postfix(raw);
    }
};

void Conversions() {
    GuestSet set(0x41, 0x5a);
    Require(_ZN6icu_6810UnicodeSet8fromUSetEP4USet_nid_postfix(set.raw) == set.raw && _ZN6icu_6810UnicodeSet8fromUSetEPK4USet_nid_postfix(set.raw) == set.raw);
    Require(_ZNK6icu_6810UnicodeSet6toUSetEv_nid_postfix(set.raw) == set.raw);
}

void Intersections() {
    GuestSet upper(0x41, 0x5a);
    GuestSet lower(0x61, 0x7a);
    GuestSet mixed(0x5a, 0x61);
    Require(_ZNK6icu_6810UnicodeSet12containsSomeERKS0__nid_postfix(upper.raw, lower.raw) == 0 && _ZNK6icu_6810UnicodeSet12containsSomeERKS0__nid_postfix(upper.raw, upper.raw) == 1);
    Require(_ZNK6icu_6810UnicodeSet12containsSomeERKS0__nid_postfix(upper.raw, mixed.raw) == 1 && _ZNK6icu_6810UnicodeSet12containsSomeERKS0__nid_postfix(mixed.raw, lower.raw) == 1);
}

void Iterators() {
    GuestSet set(0x41, 0x42);
    alignas(8) unsigned char iterator[64]{};
    _ZN6icu_6818UnicodeSetIteratorC1ERKNS_10UnicodeSetE_nid_postfix(iterator, set.raw);
    for (std::int32_t expected = 0x41; expected <= 0x42; ++expected) {
        Require(_ZN6icu_6818UnicodeSetIterator4nextEv_nid_postfix(iterator) == 1);
        Require(_ZNK6icu_6818UnicodeSetIterator12getCodepointEv_nid_postfix(iterator) == expected);
        Require(_ZNK6icu_6818UnicodeSetIterator8isStringEv_nid_postfix(iterator) == 0);
    }
    Require(_ZN6icu_6818UnicodeSetIterator4nextEv_nid_postfix(iterator) == 0);
    _ZN6icu_6818UnicodeSetIteratorD1Ev_nid_postfix(iterator);
    const std::int32_t string = -1;
    std::memcpy(iterator + 8, &string, sizeof(string));
    Require(_ZNK6icu_6818UnicodeSetIterator8isStringEv_nid_postfix(iterator) == 1);
}

}

int main() {
    std::int32_t status = 0;
    u_setMemoryFunctions_nid_postfix(nullptr, Allocate, Reallocate, Release, &status);
    Require(status == 0);
    Conversions();
    Intersections();
    Iterators();
    RequireRejected([] { _ZNK6icu_6818UnicodeSetIterator8isStringEv_nid_postfix(Unmapped<void>()); });
}
