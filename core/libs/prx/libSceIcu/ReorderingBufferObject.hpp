#pragma once
#include "prx/libc/include/general/VabiMacros.hpp"
#include <cstdint>

namespace Icu {

struct ReorderingBufferObject {
    const void* impl;
    void* destination;
    char16_t* start;
    char16_t* reorderStart;
    char16_t* limit;
    std::int32_t remainingCapacity;
    std::uint8_t lastCC;
    char16_t* codePointStart;
    char16_t* codePointLimit;
};

}

extern "C" {
void APS5_VABI _ZN6icu_6816ReorderingBufferC1ERKNS_15Normalizer2ImplERNS_13UnicodeStringE_nid_postfix(Icu::ReorderingBufferObject* self, const void* impl, void* destination);
void APS5_VABI _ZN6icu_6816ReorderingBufferC2ERKNS_15Normalizer2ImplERNS_13UnicodeStringE_nid_postfix(Icu::ReorderingBufferObject* self, const void* impl, void* destination);
std::int8_t APS5_VABI _ZNK6icu_6816ReorderingBuffer7isEmptyEv_nid_postfix(const Icu::ReorderingBufferObject* self);
std::int32_t APS5_VABI _ZNK6icu_6816ReorderingBuffer6lengthEv_nid_postfix(const Icu::ReorderingBufferObject* self);
std::uint8_t APS5_VABI _ZNK6icu_6816ReorderingBuffer9getLastCCEv_nid_postfix(const Icu::ReorderingBufferObject* self);
void APS5_VABI _ZN6icu_6816ReorderingBuffer18setReorderingLimitEPDs_nid_postfix(Icu::ReorderingBufferObject* self, char16_t* limit);
void APS5_VABI _ZN6icu_6816ReorderingBuffer11setIteratorEv_nid_postfix(Icu::ReorderingBufferObject* self);
}
