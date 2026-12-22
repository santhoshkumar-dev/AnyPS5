// Derived from icu4c/source/common/unicode/parsepos.h@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/unicode/parsepos.h
//
// The upstream file's notice, verbatim:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (C) 1997-2005, International Business Machines Corporation and others. All Rights Reserved.

#include "prx/libSceIcu/ParsePositionObject.hpp"
#include "prx/libc/include/GuestWindow.hpp"
#include <cstddef>
#include <cstdint>

static_assert(offsetof(Icu::ParsePositionObject, index) == 8);
static_assert(offsetof(Icu::ParsePositionObject, errorIndex) == 12);
static_assert(sizeof(Icu::ParsePositionObject) == 16);

namespace {

template<class TValue>
TValue Load(const TValue* source, const char* function) {
    TValue value;
    GuestCopyInOrThrow(&value, source, sizeof(value), function);
    return value;
}

template<class TValue>
void Store(TValue* destination, const TValue& value, const char* function) {
    GuestCopyOutOrThrow(destination, &value, sizeof(value), function);
}

}

extern "C" {

std::int32_t APS5_VABI _ZNK6icu_6813ParsePosition13getErrorIndexEv_nid_postfix(const Icu::ParsePositionObject* self) {
    return Load(&self->errorIndex, __func__);
}

std::int8_t APS5_VABI _ZNK6icu_6813ParsePositioneqERKS0__nid_postfix(const Icu::ParsePositionObject* self, const Icu::ParsePositionObject* other) {
    const Icu::ParsePositionObject left = Load(self, __func__);
    const Icu::ParsePositionObject right = Load(other, __func__);
    return left.index == right.index && left.errorIndex == right.errorIndex;
}

Icu::ParsePositionObject* APS5_VABI _ZN6icu_6813ParsePositionaSERKS0__nid_postfix(Icu::ParsePositionObject* self, const Icu::ParsePositionObject* other) {
    const Icu::ParsePositionObject source = Load(other, __func__);
    Store(&self->index, source.index, __func__);
    Store(&self->errorIndex, source.errorIndex, __func__);
    return self;
}

}
