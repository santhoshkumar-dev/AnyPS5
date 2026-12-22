#include "prx/libSceIcu/ParsePositionObject.hpp"
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <source_location>
#include <stdexcept>

namespace {

void Require(bool value, std::source_location location = std::source_location::current()) {
    if (value) return;
    std::fprintf(stderr, "ICU ParsePosition check failed at line %u\n", location.line());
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

void Comparison() {
    const int tables[2]{};
    const Icu::ParsePositionObject position{&tables[0], 3, -1};
    Require(_ZNK6icu_6813ParsePosition13getErrorIndexEv_nid_postfix(&position) == -1);
    const Icu::ParsePositionObject same{&tables[1], 3, -1};
    const Icu::ParsePositionObject otherIndex{&tables[0], 4, -1};
    const Icu::ParsePositionObject otherError{&tables[0], 3, 3};
    Require(_ZNK6icu_6813ParsePositioneqERKS0__nid_postfix(&position, &same) == 1);
    Require(_ZNK6icu_6813ParsePositioneqERKS0__nid_postfix(&position, &otherIndex) == 0);
    Require(_ZNK6icu_6813ParsePositioneqERKS0__nid_postfix(&position, &otherError) == 0);
}

void Assignment() {
    const int tables[2]{};
    Icu::ParsePositionObject position{&tables[0], 1, 2};
    const Icu::ParsePositionObject other{&tables[1], 7, 8};
    Require(_ZN6icu_6813ParsePositionaSERKS0__nid_postfix(&position, &other) == &position);
    Require(position.vtable == &tables[0] && position.index == 7 && position.errorIndex == 8);
}

void Unreadable() {
    Icu::ParsePositionObject position{};
    RequireRejected([] { _ZNK6icu_6813ParsePosition13getErrorIndexEv_nid_postfix(Unmapped<Icu::ParsePositionObject>()); });
    RequireRejected([&] { _ZNK6icu_6813ParsePositioneqERKS0__nid_postfix(&position, Unmapped<Icu::ParsePositionObject>()); });
    RequireRejected([&] { _ZN6icu_6813ParsePositionaSERKS0__nid_postfix(Unmapped<Icu::ParsePositionObject>(), &position); });
}

}

int main() {
    Comparison();
    Assignment();
    Unreadable();
}
