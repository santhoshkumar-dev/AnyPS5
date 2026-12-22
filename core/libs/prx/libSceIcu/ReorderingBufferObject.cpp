// Derived from icu4c/source/common/normalizer2impl.h@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/normalizer2impl.h
//
// The upstream file's notice, verbatim:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (C) 2009-2014, International Business Machines
//   Corporation and others.  All Rights Reserved.

#include "prx/libSceIcu/ReorderingBufferObject.hpp"
#include "prx/libc/include/GuestWindow.hpp"
#include <cstddef>
#include <cstdint>

static_assert(offsetof(Icu::ReorderingBufferObject, impl) == 0);
static_assert(offsetof(Icu::ReorderingBufferObject, destination) == 8);
static_assert(offsetof(Icu::ReorderingBufferObject, start) == 16);
static_assert(offsetof(Icu::ReorderingBufferObject, reorderStart) == 24);
static_assert(offsetof(Icu::ReorderingBufferObject, limit) == 32);
static_assert(offsetof(Icu::ReorderingBufferObject, remainingCapacity) == 40);
static_assert(offsetof(Icu::ReorderingBufferObject, lastCC) == 44);
static_assert(offsetof(Icu::ReorderingBufferObject, codePointStart) == 48);
static_assert(offsetof(Icu::ReorderingBufferObject, codePointLimit) == 56);
static_assert(sizeof(Icu::ReorderingBufferObject) == 64);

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

void Construct(Icu::ReorderingBufferObject* self, const void* impl, void* destination, const char* function) {
    const Icu::ReorderingBufferObject buffer{impl, destination, nullptr, nullptr, nullptr, 0, 0, nullptr, nullptr};
    GuestCopyOutOrThrow(self, &buffer, offsetof(Icu::ReorderingBufferObject, codePointStart), function);
}

}

extern "C" {

void APS5_VABI _ZN6icu_6816ReorderingBufferC1ERKNS_15Normalizer2ImplERNS_13UnicodeStringE_nid_postfix(Icu::ReorderingBufferObject* self, const void* impl, void* destination) {
    Construct(self, impl, destination, __func__);
}

void APS5_VABI _ZN6icu_6816ReorderingBufferC2ERKNS_15Normalizer2ImplERNS_13UnicodeStringE_nid_postfix(Icu::ReorderingBufferObject* self, const void* impl, void* destination) {
    Construct(self, impl, destination, __func__);
}

std::int8_t APS5_VABI _ZNK6icu_6816ReorderingBuffer7isEmptyEv_nid_postfix(const Icu::ReorderingBufferObject* self) {
    return Load(&self->start, __func__) == Load(&self->limit, __func__);
}

std::int32_t APS5_VABI _ZNK6icu_6816ReorderingBuffer6lengthEv_nid_postfix(const Icu::ReorderingBufferObject* self) {
    return static_cast<std::int32_t>(Load(&self->limit, __func__) - Load(&self->start, __func__));
}

std::uint8_t APS5_VABI _ZNK6icu_6816ReorderingBuffer9getLastCCEv_nid_postfix(const Icu::ReorderingBufferObject* self) {
    return Load(&self->lastCC, __func__);
}

void APS5_VABI _ZN6icu_6816ReorderingBuffer18setReorderingLimitEPDs_nid_postfix(Icu::ReorderingBufferObject* self, char16_t* limit) {
    const auto removed = static_cast<std::int32_t>(Load(&self->limit, __func__) - limit);
    Store(&self->remainingCapacity, Load(&self->remainingCapacity, __func__) + removed, __func__);
    Store(&self->reorderStart, limit, __func__);
    Store(&self->limit, limit, __func__);
    Store(&self->lastCC, std::uint8_t{0}, __func__);
}

void APS5_VABI _ZN6icu_6816ReorderingBuffer11setIteratorEv_nid_postfix(Icu::ReorderingBufferObject* self) {
    Store(&self->codePointStart, Load(&self->limit, __func__), __func__);
}

}
