#pragma once
#include "prx/libc/include/general/VabiMacros.hpp"
#include <cstdint>

extern "C" {
void* APS5_VABI _ZN6icu_6810UnicodeSet8fromUSetEP4USet_nid_postfix(void* set);
const void* APS5_VABI _ZN6icu_6810UnicodeSet8fromUSetEPK4USet_nid_postfix(const void* set);
const void* APS5_VABI _ZNK6icu_6810UnicodeSet6toUSetEv_nid_postfix(const void* self);
std::int8_t APS5_VABI _ZNK6icu_6810UnicodeSet12containsSomeERKS0__nid_postfix(const void* self, const void* other);
std::int32_t APS5_VABI _ZNK6icu_6818UnicodeSetIterator12getCodepointEv_nid_postfix(const void* self);
std::int8_t APS5_VABI _ZNK6icu_6818UnicodeSetIterator8isStringEv_nid_postfix(const void* self);
}
