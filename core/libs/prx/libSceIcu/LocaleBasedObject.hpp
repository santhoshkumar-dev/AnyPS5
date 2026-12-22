#pragma once
#include "prx/libSceIcu/LocaleInstance.hpp"
#include "prx/libc/include/general/VabiMacros.hpp"
#include <cstdint>

extern "C" {
void APS5_VABI _ZN6icu_6811LocaleBasedC1EPcS1__nid_postfix(Icu::LocaleBased* self, char* valid, char* actual);
void APS5_VABI _ZN6icu_6811LocaleBasedC2EPcS1__nid_postfix(Icu::LocaleBased* self, char* valid, char* actual);
void APS5_VABI _ZN6icu_6811LocaleBasedC1EPKcS2__nid_postfix(Icu::LocaleBased* self, const char* valid, const char* actual);
}
