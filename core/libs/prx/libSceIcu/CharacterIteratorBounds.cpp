// Derived from icu4c/source/common/unicode/chariter.h@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/unicode/chariter.h
//
// The upstream file's notice, verbatim:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (C) 1997-2011, International Business Machines
//   Corporation and others.  All Rights Reserved.

#include "prx/libSceIcu/CharacterIteratorBounds.hpp"
#include "prx/libc/include/GuestWindow.hpp"
#include <cstddef>
#include <cstdint>

namespace {

constexpr std::size_t BeginOffset = 16;
constexpr std::size_t EndOffset = 20;

std::int32_t Load(const void* object, std::size_t offset, const char* function) {
    std::int32_t value;
    GuestCopyInOrThrow(&value, static_cast<const unsigned char*>(object) + offset, sizeof(value), function);
    return value;
}

}

extern "C" {

std::int32_t APS5_VABI _ZNK6icu_6817CharacterIterator10startIndexEv_nid_postfix(const void* self) {
    return Load(self, BeginOffset, __func__);
}

std::int32_t APS5_VABI _ZNK6icu_6817CharacterIterator8endIndexEv_nid_postfix(const void* self) {
    return Load(self, EndOffset, __func__);
}

void* APS5_VABI _ZN6icu_6824ForwardCharacterIteratoraSERKS0__nid_postfix(void* self, const void*) {
    return self;
}

}
