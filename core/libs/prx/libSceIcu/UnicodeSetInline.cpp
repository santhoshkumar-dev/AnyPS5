// Derived from icu4c/source/common/unicode/uniset.h and unicode/usetiter.h@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/unicode/uniset.h
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/unicode/usetiter.h
//
// The upstream files' notices, verbatim (unicode/uniset.h):
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (C) 1999-2016, International Business Machines Corporation
//   and others. All Rights Reserved.
// unicode/usetiter.h:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (c) 2002-2014, International Business Machines
//   Corporation and others.  All Rights Reserved.

#include "prx/libSceIcu/UnicodeSetInline.hpp"
#include "prx/libSceIcu/UnicodeSetObject.hpp"
#include "prx/libc/include/GuestWindow.hpp"
#include <cstddef>
#include <cstdint>

namespace {

constexpr std::size_t CodePointOffset = 8;
constexpr std::int32_t IsString = -1;

std::int32_t CodePoint(const void* iterator, const char* function) {
    std::int32_t codePoint;
    GuestCopyInOrThrow(&codePoint, static_cast<const unsigned char*>(iterator) + CodePointOffset, sizeof(codePoint), function);
    return codePoint;
}

}

extern "C" {

void* APS5_VABI _ZN6icu_6810UnicodeSet8fromUSetEP4USet_nid_postfix(void* set) {
    return set;
}

const void* APS5_VABI _ZN6icu_6810UnicodeSet8fromUSetEPK4USet_nid_postfix(const void* set) {
    return set;
}

const void* APS5_VABI _ZNK6icu_6810UnicodeSet6toUSetEv_nid_postfix(const void* self) {
    return self;
}

std::int8_t APS5_VABI _ZNK6icu_6810UnicodeSet12containsSomeERKS0__nid_postfix(const void* self, const void* other) {
    return !_ZNK6icu_6810UnicodeSet12containsNoneERKS0__nid_postfix(self, other);
}

std::int32_t APS5_VABI _ZNK6icu_6818UnicodeSetIterator12getCodepointEv_nid_postfix(const void* self) {
    return CodePoint(self, __func__);
}

std::int8_t APS5_VABI _ZNK6icu_6818UnicodeSetIterator8isStringEv_nid_postfix(const void* self) {
    return CodePoint(self, __func__) == IsString;
}

}
