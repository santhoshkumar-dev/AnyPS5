// Derived from icu4c/source/common/resource.h and uresdata.cpp@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/resource.h
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/uresdata.cpp
//
// The upstream files' notices, verbatim (resource.h):
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (C) 2015-2016, International Business Machines
//   Corporation and others.  All Rights Reserved.
// uresdata.cpp:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (C) 1999-2016, International Business Machines Corporation
//                 and others. All Rights Reserved.

#include "prx/libSceIcu/ResourceContainers.hpp"
#include "prx/libc/include/GuestWindow.hpp"
#include <cstddef>
#include <cstdint>

static_assert(offsetof(Icu::ResourceArrayObject, items32) == 8);
static_assert(offsetof(Icu::ResourceArrayObject, length) == 16);
static_assert(sizeof(Icu::ResourceArrayObject) == 24);
static_assert(offsetof(Icu::ResourceTableObject, keys32) == 8);
static_assert(offsetof(Icu::ResourceTableObject, items16) == 16);
static_assert(offsetof(Icu::ResourceTableObject, items32) == 24);
static_assert(offsetof(Icu::ResourceTableObject, length) == 32);
static_assert(sizeof(Icu::ResourceTableObject) == 40);
static_assert(offsetof(Icu::ResourceDataObject, root) == 8);
static_assert(offsetof(Icu::ResourceDataObject, poolBundleKeys) == 24);
static_assert(offsetof(Icu::ResourceDataObject, localKeyLimit) == 36);
static_assert(offsetof(Icu::ResourceDataObject, poolStringIndexLimit) == 48);
static_assert(offsetof(Icu::ResourceDataObject, poolStringIndex16Limit) == 52);
static_assert(sizeof(Icu::ResourceDataObject) == 64);
static_assert(offsetof(Icu::ResourceDataValueObject, data) == 8);
static_assert(offsetof(Icu::ResourceDataValueObject, resource) == 72);
static_assert(sizeof(Icu::ResourceDataValueObject) == 80);

namespace {

constexpr std::uint32_t StringV2Type = 6;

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

template<class TObject>
void Write(TObject* self, const TObject& object, const char* function) {
    GuestCopyOutOrThrow(self, &object, offsetof(TObject, length) + sizeof(object.length), function);
}

std::uint32_t Item(const Icu::ResourceDataObject* data, const std::uint16_t* items16, const std::uint32_t* items32, std::int32_t index,
                   const char* function) {
    if (!items16) return Load(items32 + index, function);
    std::int32_t item = Load(items16 + index, function);
    const std::int32_t limit16 = Load(&data->poolStringIndex16Limit, function);
    if (item >= limit16) item = item - limit16 + Load(&data->poolStringIndexLimit, function);
    return StringV2Type << 28 | static_cast<std::uint32_t>(item);
}

const char* Key(const Icu::ResourceDataObject* data, const Icu::ResourceTableObject& table, std::int32_t index, const char* function) {
    if (table.keys16) {
        const std::int32_t offset = Load(table.keys16 + index, function);
        const std::int32_t limit = Load(&data->localKeyLimit, function);
        if (offset < limit) return reinterpret_cast<const char*>(Load(&data->root, function)) + offset;
        return Load(&data->poolBundleKeys, function) + (offset - limit);
    }
    const std::int32_t offset = Load(table.keys32 + index, function);
    if (offset >= 0) return reinterpret_cast<const char*>(Load(&data->root, function)) + offset;
    return Load(&data->poolBundleKeys, function) + (offset & 0x7fffffff);
}

int Compare(const char* left, const char* right, const char* function) {
    for (;; ++left, ++right) {
        const auto a = static_cast<unsigned char>(Load(left, function));
        const auto b = static_cast<unsigned char>(Load(right, function));
        if (a != b) return a < b ? -1 : 1;
        if (a == 0) return 0;
    }
}

void SetResource(Icu::ResourceDataValueObject* value, std::uint32_t resource, const char* function) {
    Store(&value->resource, resource, function);
}

}

extern "C" {

void APS5_VABI _ZN6icu_6813ResourceArrayC1Ev_nid_postfix(Icu::ResourceArrayObject* self) {
    Write(self, Icu::ResourceArrayObject{}, __func__);
}

void APS5_VABI _ZN6icu_6813ResourceArrayC2Ev_nid_postfix(Icu::ResourceArrayObject* self) {
    Write(self, Icu::ResourceArrayObject{}, __func__);
}

void APS5_VABI _ZN6icu_6813ResourceArrayC1EPKtPKjiRKNS_14ResourceTracerE_nid_postfix(Icu::ResourceArrayObject* self, const std::uint16_t* items16,
                                                                                      const std::uint32_t* items32, std::int32_t length, const void*) {
    Write(self, Icu::ResourceArrayObject{items16, items32, length}, __func__);
}

void APS5_VABI _ZN6icu_6813ResourceArrayC2EPKtPKjiRKNS_14ResourceTracerE_nid_postfix(Icu::ResourceArrayObject* self, const std::uint16_t* items16,
                                                                                      const std::uint32_t* items32, std::int32_t length, const void*) {
    Write(self, Icu::ResourceArrayObject{items16, items32, length}, __func__);
}

std::uint32_t APS5_VABI _ZNK6icu_6813ResourceArray19internalGetResourceEPK12ResourceDatai_nid_postfix(const Icu::ResourceArrayObject* self, const Icu::ResourceDataObject* data, std::int32_t index) {
    const Icu::ResourceArrayObject array = Load(self, __func__);
    return Item(data, array.items16, array.items32, index, __func__);
}

std::int8_t APS5_VABI _ZNK6icu_6813ResourceArray8getValueEiRNS_13ResourceValueE_nid_postfix(const Icu::ResourceArrayObject* self, std::int32_t index, Icu::ResourceDataValueObject* value) {
    const Icu::ResourceArrayObject array = Load(self, __func__);
    if (index < 0 || index >= array.length) return 0;
    SetResource(value, Item(&value->data, array.items16, array.items32, index, __func__), __func__);
    return 1;
}

void APS5_VABI _ZN6icu_6813ResourceTableC1Ev_nid_postfix(Icu::ResourceTableObject* self) {
    Write(self, Icu::ResourceTableObject{}, __func__);
}

void APS5_VABI _ZN6icu_6813ResourceTableC2Ev_nid_postfix(Icu::ResourceTableObject* self) {
    Write(self, Icu::ResourceTableObject{}, __func__);
}

void APS5_VABI _ZN6icu_6813ResourceTableC2EPKtPKiS2_PKjiRKNS_14ResourceTracerE_nid_postfix(Icu::ResourceTableObject* self, const std::uint16_t* keys16,
                                                                                          const std::int32_t* keys32, const std::uint16_t* items16,
                                                                                          const std::uint32_t* items32, std::int32_t length, const void*) {
    Write(self, Icu::ResourceTableObject{keys16, keys32, items16, items32, length}, __func__);
}

std::int32_t APS5_VABI _ZNK6icu_6813ResourceTable7getSizeEv_nid_postfix(const Icu::ResourceTableObject* self) {
    return Load(&self->length, __func__);
}

std::int8_t APS5_VABI _ZNK6icu_6813ResourceTable14getKeyAndValueEiRPKcRNS_13ResourceValueE_nid_postfix(const Icu::ResourceTableObject* self, std::int32_t index, const char** key,
                                                                                            Icu::ResourceDataValueObject* value) {
    const Icu::ResourceTableObject table = Load(self, __func__);
    if (index < 0 || index >= table.length) return 0;
    Store(key, Key(&value->data, table, index, __func__), __func__);
    SetResource(value, Item(&value->data, table.items16, table.items32, index, __func__), __func__);
    return 1;
}

std::int8_t APS5_VABI _ZNK6icu_6813ResourceTable9findValueEPKcRNS_13ResourceValueE_nid_postfix(const Icu::ResourceTableObject* self, const char* key, Icu::ResourceDataValueObject* value) {
    const Icu::ResourceTableObject table = Load(self, __func__);
    std::int32_t start = 0;
    std::int32_t limit = table.length;
    while (start < limit) {
        const std::int32_t middle = (start + limit) / 2;
        const int order = Compare(key, Key(&value->data, table, middle, __func__), __func__);
        if (order < 0) {
            limit = middle;
        } else if (order > 0) {
            start = middle + 1;
        } else {
            SetResource(value, Item(&value->data, table.items16, table.items32, middle, __func__), __func__);
            return 1;
        }
    }
    return 0;
}

}
