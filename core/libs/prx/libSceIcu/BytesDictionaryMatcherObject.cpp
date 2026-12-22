// Derived from icu4c/source/common/dictionarydata.cpp@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/dictionarydata.cpp
//
// The upstream file's notice, verbatim:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (C) 2014-2016, International Business Machines
//   Corporation and others.  All Rights Reserved.

#include "prx/libSceIcu/BytesDictionaryMatcherObject.hpp"
#include "prx/libc/include/GuestWindow.hpp"
#include <cstddef>
#include <cstdint>

namespace {

constexpr std::size_t TransformConstantOffset = 16;
constexpr std::int32_t BytesTrieType = 0;
constexpr std::int32_t TransformTypeMask = 0x7f000000;
constexpr std::int32_t TransformTypeOffset = 0x1000000;
constexpr std::int32_t TransformOffsetMask = 0x1fffff;
constexpr std::int32_t ZeroWidthNonJoiner = 0x200c;
constexpr std::int32_t ZeroWidthJoiner = 0x200d;

}

extern "C" {

std::int32_t APS5_VABI _ZNK6icu_6822BytesDictionaryMatcher7getTypeEv_nid_postfix(const void*) {
    return BytesTrieType;
}

std::int32_t APS5_VABI _ZNK6icu_6822BytesDictionaryMatcher9transformEi_nid_postfix(const void* self, std::int32_t codePoint) {
    std::int32_t constant;
    GuestCopyInOrThrow(&constant, static_cast<const unsigned char*>(self) + TransformConstantOffset, sizeof(constant), __func__);
    if ((constant & TransformTypeMask) != TransformTypeOffset) return codePoint;
    if (codePoint == ZeroWidthJoiner) return 0xff;
    if (codePoint == ZeroWidthNonJoiner) return 0xfe;
    const auto delta = static_cast<std::int64_t>(codePoint) - (constant & TransformOffsetMask);
    return delta < 0 || delta > 0xfd ? -1 : static_cast<std::int32_t>(delta);
}

}
