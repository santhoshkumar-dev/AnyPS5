#include "prx/libSceIcu/CharStringObject.hpp"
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
    std::fprintf(stderr, "ICU CharString check failed at line %u\n", location.line());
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
    Icu::CharString string;
    std::memset(&string, 0x5a, sizeof(string));
    _ZN6icu_6810CharStringC1Ev_nid_postfix(&string);
    Require(string.data == string.stackBuffer && string.capacity == 40 && string.needToRelease == 0);
    Require(string.length == 0 && string.stackBuffer[0] == '\0' && string.stackBuffer[1] == 0x5a);
    Require(_ZNK6icu_6810CharString4dataEv_nid_postfix(&string) == string.stackBuffer && _ZNK6icu_6810CharString6lengthEv_nid_postfix(&string) == 0);
    Require(_ZNK6icu_6810CharStringeqENS_11StringPieceE_nid_postfix(&string, {nullptr, 0}));
}

void Contents() {
    std::string text(10000, 'a');
    text[9999] = 'b';
    Icu::CharString string{text.data(), 10001, 1, {}, 10000};
    Require(_ZNK6icu_6810CharString4dataEv_nid_postfix(&string) == text.data() && _ZNK6icu_6810CharString6lengthEv_nid_postfix(&string) == 10000);
    Require(_ZNK6icu_6810CharStringixEi_nid_postfix(&string, 9998) == 'a' && _ZNK6icu_6810CharStringixEi_nid_postfix(&string, 9999) == 'b');
    std::string other = text;
    Require(_ZNK6icu_6810CharStringeqENS_11StringPieceE_nid_postfix(&string, {other.data(), 10000}));
    Require(!_ZNK6icu_6810CharStringneENS_11StringPieceE_nid_postfix(&string, {other.data(), 10000}));
    Require(!_ZNK6icu_6810CharStringeqENS_11StringPieceE_nid_postfix(&string, {other.data(), 9999}));
    other[9999] = 'c';
    Require(!_ZNK6icu_6810CharStringeqENS_11StringPieceE_nid_postfix(&string, {other.data(), 10000}));
    Require(_ZNK6icu_6810CharStringneENS_11StringPieceE_nid_postfix(&string, {other.data(), 10000}));
}

void Unreadable() {
    RequireRejected([] { _ZN6icu_6810CharStringC1Ev_nid_postfix(Unmapped<Icu::CharString>()); });
    RequireRejected([] { _ZNK6icu_6810CharString6lengthEv_nid_postfix(Unmapped<Icu::CharString>()); });
    char text[] = "abc";
    const Icu::CharString string{text, 4, 0, {}, 3};
    RequireRejected([&] { _ZNK6icu_6810CharStringeqENS_11StringPieceE_nid_postfix(&string, {Unmapped<char>(), 3}); });
}

}

int main() {
    Construction();
    Contents();
    Unreadable();
}
