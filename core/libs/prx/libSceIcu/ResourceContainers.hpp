#pragma once
#include "prx/libc/include/general/VabiMacros.hpp"
#include <cstdint>

namespace Icu {

struct ResourceArrayObject {
    const std::uint16_t* items16;
    const std::uint32_t* items32;
    std::int32_t length;
};

struct ResourceTableObject {
    const std::uint16_t* keys16;
    const std::int32_t* keys32;
    const std::uint16_t* items16;
    const std::uint32_t* items32;
    std::int32_t length;
};

struct ResourceDataObject {
    const void* memory;
    const std::int32_t* root;
    const std::uint16_t* units;
    const char* poolBundleKeys;
    std::uint32_t rootResource;
    std::int32_t localKeyLimit;
    const std::uint16_t* poolBundleStrings;
    std::int32_t poolStringIndexLimit;
    std::int32_t poolStringIndex16Limit;
    std::int8_t noFallback;
    std::int8_t isPoolBundle;
    std::int8_t usesPoolBundle;
    std::int8_t useNativeStrcmp;
};

struct ResourceDataValueObject {
    const void* vtable;
    ResourceDataObject data;
    std::uint32_t resource;
};

}

extern "C" {
void APS5_VABI _ZN6icu_6813ResourceArrayC1Ev_nid_postfix(Icu::ResourceArrayObject* self);
void APS5_VABI _ZN6icu_6813ResourceArrayC2Ev_nid_postfix(Icu::ResourceArrayObject* self);
void APS5_VABI _ZN6icu_6813ResourceArrayC1EPKtPKjiRKNS_14ResourceTracerE_nid_postfix(Icu::ResourceArrayObject* self, const std::uint16_t* items16,
                                                                                      const std::uint32_t* items32, std::int32_t length, const void*);
void APS5_VABI _ZN6icu_6813ResourceArrayC2EPKtPKjiRKNS_14ResourceTracerE_nid_postfix(Icu::ResourceArrayObject* self, const std::uint16_t* items16,
                                                                                      const std::uint32_t* items32, std::int32_t length, const void*);
std::uint32_t APS5_VABI _ZNK6icu_6813ResourceArray19internalGetResourceEPK12ResourceDatai_nid_postfix(const Icu::ResourceArrayObject* self, const Icu::ResourceDataObject* data, std::int32_t index);
std::int8_t APS5_VABI _ZNK6icu_6813ResourceArray8getValueEiRNS_13ResourceValueE_nid_postfix(const Icu::ResourceArrayObject* self, std::int32_t index, Icu::ResourceDataValueObject* value);
void APS5_VABI _ZN6icu_6813ResourceTableC1Ev_nid_postfix(Icu::ResourceTableObject* self);
void APS5_VABI _ZN6icu_6813ResourceTableC2Ev_nid_postfix(Icu::ResourceTableObject* self);
void APS5_VABI _ZN6icu_6813ResourceTableC2EPKtPKiS2_PKjiRKNS_14ResourceTracerE_nid_postfix(Icu::ResourceTableObject* self, const std::uint16_t* keys16,
                                                                                          const std::int32_t* keys32, const std::uint16_t* items16,
                                                                                          const std::uint32_t* items32, std::int32_t length, const void*);
std::int32_t APS5_VABI _ZNK6icu_6813ResourceTable7getSizeEv_nid_postfix(const Icu::ResourceTableObject* self);
std::int8_t APS5_VABI _ZNK6icu_6813ResourceTable14getKeyAndValueEiRPKcRNS_13ResourceValueE_nid_postfix(const Icu::ResourceTableObject* self, std::int32_t index, const char** key,
                                                                                            Icu::ResourceDataValueObject* value);
std::int8_t APS5_VABI _ZNK6icu_6813ResourceTable9findValueEPKcRNS_13ResourceValueE_nid_postfix(const Icu::ResourceTableObject* self, const char* key, Icu::ResourceDataValueObject* value);
}
