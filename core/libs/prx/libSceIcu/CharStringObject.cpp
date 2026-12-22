// Derived from icu4c/source/common/charstr.h@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/charstr.h
//
// The upstream file's notice, verbatim:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (c) 2001-2015, International Business Machines
//   Corporation and others.  All Rights Reserved.

#include "prx/libSceIcu/CharStringObject.hpp"
#include "prx/libc/include/GuestWindow.hpp"
#include <cstddef>
#include <cstdint>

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

bool Equal(const Icu::CharString* self, Icu::StringPiece other, const char* function) {
    const std::int32_t length = Load(&self->length, function);
    if (length != other.length) return false;
    if (length <= 0) return true;
    const auto count = static_cast<std::size_t>(length);
    GuestSourceWindow<char> left(Load(&self->data, function), count, function);
    GuestSourceWindow<char> right(other.data, count, function);
    for (std::size_t index = 0; index < count; ++index) {
        if (left[index] != right[index]) return false;
    }
    return true;
}

}

extern "C" {

void APS5_VABI _ZN6icu_6810CharStringC1Ev_nid_postfix(Icu::CharString* self) {
    Store<char*>(&self->data, self->stackBuffer, __func__);
    Store<std::int32_t>(&self->capacity, Icu::CharStringStackCapacity, __func__);
    Store<std::int8_t>(&self->needToRelease, 0, __func__);
    Store<std::int32_t>(&self->length, 0, __func__);
    Store(self->stackBuffer, '\0', __func__);
}

const char* APS5_VABI _ZNK6icu_6810CharString4dataEv_nid_postfix(const Icu::CharString* self) {
    return Load(&self->data, __func__);
}

std::int32_t APS5_VABI _ZNK6icu_6810CharString6lengthEv_nid_postfix(const Icu::CharString* self) {
    return Load(&self->length, __func__);
}

char APS5_VABI _ZNK6icu_6810CharStringixEi_nid_postfix(const Icu::CharString* self, std::int32_t index) {
    return Load(Load(&self->data, __func__) + index, __func__);
}

bool APS5_VABI _ZNK6icu_6810CharStringeqENS_11StringPieceE_nid_postfix(const Icu::CharString* self, Icu::StringPiece other) {
    return Equal(self, other, __func__);
}

bool APS5_VABI _ZNK6icu_6810CharStringneENS_11StringPieceE_nid_postfix(const Icu::CharString* self, Icu::StringPiece other) {
    return !Equal(self, other, __func__);
}

}
