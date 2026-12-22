#pragma once
#include "prx/libc/include/general/VabiMacros.hpp"
#include <cstdint>

namespace Icu {

struct ParsePositionObject {
    const void* vtable;
    std::int32_t index;
    std::int32_t errorIndex;
};

}

extern "C" {
std::int32_t APS5_VABI _ZNK6icu_6813ParsePosition13getErrorIndexEv_nid_postfix(const Icu::ParsePositionObject* self);
std::int8_t APS5_VABI _ZNK6icu_6813ParsePositioneqERKS0__nid_postfix(const Icu::ParsePositionObject* self, const Icu::ParsePositionObject* other);
Icu::ParsePositionObject* APS5_VABI _ZN6icu_6813ParsePositionaSERKS0__nid_postfix(Icu::ParsePositionObject* self, const Icu::ParsePositionObject* other);
}
