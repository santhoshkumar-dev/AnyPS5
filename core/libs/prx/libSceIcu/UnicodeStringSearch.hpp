#pragma once
#include "prx/libc/include/general/VabiMacros.hpp"
#include <cstdint>

extern "C" {
std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString7indexOfEDs_nid_postfix(const void* self, char16_t unit);
std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString7indexOfERKS0__nid_postfix(const void* self, const void* text);
std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfEDs_nid_postfix(const void* self, char16_t unit);
std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfEi_nid_postfix(const void* self, std::int32_t character);
std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfERKS0__nid_postfix(const void* self, const void* text);
std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfERKS0_ii_nid_postfix(const void* self, const void* text, std::int32_t start, std::int32_t length);
std::int32_t APS5_VABI _ZNK6icu_6813UnicodeString11lastIndexOfEPKDsii_nid_postfix(const void* self, const char16_t* text, std::int32_t textLength, std::int32_t start);
}
