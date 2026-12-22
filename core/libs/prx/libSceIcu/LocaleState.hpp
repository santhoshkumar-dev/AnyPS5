#pragma once
#include "prx/libSceIcu/LocaleInstance.hpp"
#include "prx/libc/include/general/VabiMacros.hpp"
#include <cstdint>

extern "C" {
std::int8_t APS5_VABI _ZNK6icu_686Locale7isBogusEv_nid_postfix(const Icu::Locale* self);
std::int8_t APS5_VABI _ZNK6icu_686Locale13isRightToLeftEv_nid_postfix(const Icu::Locale* self);
}
