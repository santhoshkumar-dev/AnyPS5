#include "prx/libSceIcu/LocaleState.hpp"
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
    std::fprintf(stderr, "ICU Locale state check failed at line %u\n", location.line());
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

Icu::Locale Named(const char* name) {
    Icu::Locale locale{};
    std::strcpy(locale.fullNameBuffer, name);
    return locale;
}

void Direction() {
    const struct {
        const char* name;
        bool rightToLeft;
    } cases[] = {{"en", false}, {"en_US", false}, {"ja_JP", false}, {"ar", true}, {"he_IL", true},
                 {"en_Hebr", true}, {"ar_Latn_EG", false}, {"az_Arab", true}, {"uz_Latn", false}};
    for (const auto& value : cases) {
        Icu::Locale locale = Named(value.name);
        locale.fullName = locale.baseName = locale.fullNameBuffer;
        Require(_ZNK6icu_686Locale13isRightToLeftEv_nid_postfix(&locale) == value.rightToLeft);
    }
    Icu::Locale locale = Named("en");
    char baseName[] = "ar";
    locale.fullName = locale.fullNameBuffer;
    locale.baseName = baseName;
    Require(_ZNK6icu_686Locale13isRightToLeftEv_nid_postfix(&locale) == 1);
}

void State() {
    Icu::Locale locale{};
    Require(_ZNK6icu_686Locale7isBogusEv_nid_postfix(&locale) == 0);
    locale.isBogus = 1;
    Require(_ZNK6icu_686Locale7isBogusEv_nid_postfix(&locale) == 1);
}

}

int main() {
    Direction();
    State();
    RequireRejected([] { _ZNK6icu_686Locale7isBogusEv_nid_postfix(Unmapped<Icu::Locale>()); });
    RequireRejected([] { _ZNK6icu_686Locale13isRightToLeftEv_nid_postfix(Unmapped<Icu::Locale>()); });
}
