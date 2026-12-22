// Derived from icu4c/source/common/unicode/unistr.h@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/unicode/unistr.h
//
// The upstream file's notice, verbatim:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (C) 1998-2016, International Business Machines
//   Corporation and others.  All Rights Reserved.

#include "prx/libSceIcu/UnicodeStringSearch.hpp"
#include "prx/libSceIcu/GuestUnicodeString.hpp"
#include "prx/libc/include/GuestWindow.hpp"
#include "unicode/unistr.h"
#include <cstddef>
#include <cstdint>
#include <string>

namespace {

icu::UnicodeString Read(const void* object, const char* function) {
    icu::UnicodeString string;
    Icu::ReadGuestUnicodeString_nid_no_patch(string, object, function);
    return string;
}

std::u16string Units(const char16_t* source, std::int32_t length, const char* function) {
    const std::size_t limit = length < 0 ? SIZE_MAX / sizeof(char16_t) : static_cast<std::size_t>(length);
    GuestSourceWindow<char16_t> window(source, limit, function);
    std::u16string units;
    while (units.size() < limit) {
        const char16_t unit = window[units.size()];
        if (length < 0 && unit == 0) break;
        units.push_back(unit);
    }
    return units;
}

}

extern "C" {

std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString7indexOfEDs_nid_postfix(const void* self, char16_t unit) {
    return Read(self, __func__).indexOf(unit);
}

std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString7indexOfERKS0__nid_postfix(const void* self, const void* text) {
    return Read(self, __func__).indexOf(Read(text, __func__));
}

std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfEDs_nid_postfix(const void* self, char16_t unit) {
    return Read(self, __func__).lastIndexOf(unit);
}

std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfEi_nid_postfix(const void* self, std::int32_t character) {
    return Read(self, __func__).lastIndexOf(static_cast<UChar32>(character));
}

std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfERKS0__nid_postfix(const void* self, const void* text) {
    return Read(self, __func__).lastIndexOf(Read(text, __func__));
}

std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfERKS0_ii_nid_postfix(const void* self, const void* text, std::int32_t start, std::int32_t length) {
    return Read(self, __func__).lastIndexOf(Read(text, __func__), start, length);
}

std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfEPKDsii_nid_postfix(const void* self, const char16_t* text, std::int32_t textLength, std::int32_t start) {
    const icu::UnicodeString string = Read(self, __func__);
    if (string.isBogus() || !text || textLength == 0) return -1;
    const std::u16string units = Units(text, textLength, __func__);
    return string.lastIndexOf(units.data(), static_cast<std::int32_t>(units.size()), start);
}

}
