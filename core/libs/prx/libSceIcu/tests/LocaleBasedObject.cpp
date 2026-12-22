#include "prx/libSceIcu/LocaleBasedObject.hpp"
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
    std::fprintf(stderr, "ICU LocaleBased check failed at line %u\n", location.line());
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

void Construction() {
    char valid[] = "en_US";
    char actual[] = "en";
    for (const auto construct : {_ZN6icu_6811LocaleBasedC1EPcS1__nid_postfix, _ZN6icu_6811LocaleBasedC2EPcS1__nid_postfix}) {
        Icu::LocaleBased based{};
        construct(&based, valid, actual);
        Require(based.valid == valid && based.actual == actual);
        construct(&based, nullptr, valid);
        Require(!based.valid && based.actual == valid);
    }
    Icu::LocaleBased based{};
    _ZN6icu_6811LocaleBasedC1EPKcS2__nid_postfix(&based, valid, actual);
    Require(based.valid == valid && based.actual == actual);
    std::int32_t status = 0;
    Require(_ZNK6icu_6811LocaleBased11getLocaleIDE18ULocDataLocaleTypeR10UErrorCode_nid_postfix(&based, 0, &status) == actual && status == 0);
    Require(_ZNK6icu_6811LocaleBased11getLocaleIDE18ULocDataLocaleTypeR10UErrorCode_nid_postfix(&based, 1, &status) == valid && status == 0);
}

}

int main() {
    Construction();
    RequireRejected([] { _ZN6icu_6811LocaleBasedC1EPcS1__nid_postfix(Unmapped<Icu::LocaleBased>(), nullptr, nullptr); });
}
