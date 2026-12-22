#include "prx/libSceIcu/UnicodeStringSearch.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <source_location>
#include <exception>
#include <cstring>
#include <string>
#include <string_view>

namespace {

void Require(bool value, std::source_location location = std::source_location::current()) {
    if (value) return;
    std::fprintf(stderr, "ICU UnicodeString search check failed at line %u\n", location.line());
    std::abort();
}

template<class TCall>
void RequireThrows(TCall call, std::source_location location = std::source_location::current()) {
    try {
        call();
    } catch (const std::exception&) {
        return;
    }
    Require(false, location);
}

template<class TValue>
TValue* Unmapped() {
    return reinterpret_cast<TValue*>(std::uintptr_t{0x1000});
}

struct alignas(8) GuestString {
    unsigned char raw[64]{};

    template<class TValue>
    void Set(std::size_t offset, TValue value) {
        std::memcpy(raw + offset, &value, sizeof(value));
    }

    template<class TValue>
    TValue Get(std::size_t offset) const {
        TValue value;
        std::memcpy(&value, raw + offset, sizeof(value));
        return value;
    }
};

GuestString Stack(std::u16string_view text) {
    GuestString string;
    string.Set<std::int16_t>(8, static_cast<std::int16_t>((text.size() << 5) | 2));
    std::memcpy(string.raw + 10, text.data(), text.size() * sizeof(char16_t));
    return string;
}

GuestString Alias(std::u16string_view text) {
    GuestString string;
    const bool large = text.size() > 0x3ff;
    string.Set<std::int16_t>(8, static_cast<std::int16_t>((large ? 0xffe0 : text.size() << 5) | 8));
    if (large) string.Set<std::int32_t>(12, static_cast<std::int32_t>(text.size()));
    string.Set<std::int32_t>(16, static_cast<std::int32_t>(text.size()));
    string.Set<const char16_t*>(24, text.data());
    return string;
}

GuestString Bogus() {
    GuestString string;
    string.Set<std::int16_t>(8, 1);
    return string;
}

void Units() {
    for (const GuestString& string : {Stack(u"abcabc"), Alias(u"abcabc")}) {
        Require(_ZNK6icu_6813UnicodeString7indexOfEDs_nid_postfix(&string, u'b') == 1 && _ZNK6icu_6813UnicodeString7indexOfEDs_nid_postfix(&string, u'x') == -1);
        Require(_ZNK6icu_6813UnicodeString11lastIndexOfEDs_nid_postfix(&string, u'b') == 4 && _ZNK6icu_6813UnicodeString11lastIndexOfEDs_nid_postfix(&string, u'x') == -1);
        Require(_ZNK6icu_6813UnicodeString11lastIndexOfEi_nid_postfix(&string, u'c') == 5 && _ZNK6icu_6813UnicodeString11lastIndexOfEi_nid_postfix(&string, 0x110000) == -1);
    }
    const GuestString pairs = Stack(u"\U0001f600x\U0001f600");
    Require(_ZNK6icu_6813UnicodeString7indexOfEDs_nid_postfix(&pairs, 0xd83d) == -1 && _ZNK6icu_6813UnicodeString11lastIndexOfEDs_nid_postfix(&pairs, 0xde00) == -1);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfEi_nid_postfix(&pairs, 0x1f600) == 3);
}

void Strings() {
    const GuestString string = Stack(u"abcabcab");
    const GuestString text = Stack(u"abc");
    const GuestString empty = Stack(u"");
    Require(_ZNK6icu_6813UnicodeString7indexOfERKS0__nid_postfix(&string, &text) == 0 && _ZNK6icu_6813UnicodeString11lastIndexOfERKS0__nid_postfix(&string, &text) == 3);
    Require(_ZNK6icu_6813UnicodeString7indexOfERKS0__nid_postfix(&string, &empty) == -1 && _ZNK6icu_6813UnicodeString11lastIndexOfERKS0__nid_postfix(&string, &empty) == -1);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfERKS0_ii_nid_postfix(&string, &text, 0, 5) == 0);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfERKS0_ii_nid_postfix(&string, &text, 1, 100) == 3);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfERKS0_ii_nid_postfix(&string, &text, 4, 4) == -1);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfEPKDsii_nid_postfix(&string, u"abc", -1, 0) == 3);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfEPKDsii_nid_postfix(&string, u"abXX", 2, 0) == 6);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfEPKDsii_nid_postfix(&string, u"abc", 3, 4) == -1);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfEPKDsii_nid_postfix(&string, nullptr, 3, 0) == -1);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfEPKDsii_nid_postfix(&string, u"", -1, 0) == -1);
}

void BogusStrings() {
    const GuestString string = Stack(u"abc");
    const GuestString bogus = Bogus();
    Require(_ZNK6icu_6813UnicodeString7indexOfERKS0__nid_postfix(&string, &bogus) == -1 && _ZNK6icu_6813UnicodeString11lastIndexOfERKS0__nid_postfix(&string, &bogus) == -1);
    Require(_ZNK6icu_6813UnicodeString7indexOfERKS0__nid_postfix(&bogus, &string) == -1 && _ZNK6icu_6813UnicodeString11lastIndexOfERKS0__nid_postfix(&bogus, &string) == -1);
    Require(_ZNK6icu_6813UnicodeString7indexOfEDs_nid_postfix(&bogus, u'a') == -1 && _ZNK6icu_6813UnicodeString11lastIndexOfEDs_nid_postfix(&bogus, u'a') == -1);
    Require(_ZNK6icu_6813UnicodeString11lastIndexOfEPKDsii_nid_postfix(&bogus, u"a", 1, 0) == -1);
}

void Unreadable() {
    const GuestString string = Stack(u"abc");
    RequireThrows([] { _ZNK6icu_6813UnicodeString7indexOfEDs_nid_postfix(Unmapped<void>(), u'a'); });
    RequireThrows([&] { _ZNK6icu_6813UnicodeString11lastIndexOfERKS0__nid_postfix(&string, Unmapped<void>()); });
    RequireThrows([&] { _ZNK6icu_6813UnicodeString11lastIndexOfEPKDsii_nid_postfix(&string, Unmapped<char16_t>(), 1, 0); });
}

}

int main() {
    Units();
    Strings();
    BogusStrings();
    Unreadable();
}
