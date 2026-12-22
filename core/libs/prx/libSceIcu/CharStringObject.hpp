#pragma once
#include "prx/libSceIcu/LocaleBuilder.hpp"
#include "prx/libSceIcu/include/StringPiece.hpp"
#include "prx/libc/include/general/VabiMacros.hpp"
#include <cstdint>

extern "C" {
void APS5_VABI _ZN6icu_6810CharStringC1Ev_nid_postfix(Icu::CharString* self);
const char* APS5_VABI _ZNK6icu_6810CharString4dataEv_nid_postfix(const Icu::CharString* self);
std::int32_t APS5_VABI _ZNK6icu_6810CharString6lengthEv_nid_postfix(const Icu::CharString* self);
char APS5_VABI _ZNK6icu_6810CharStringixEi_nid_postfix(const Icu::CharString* self, std::int32_t index);
bool APS5_VABI _ZNK6icu_6810CharStringeqENS_11StringPieceE_nid_postfix(const Icu::CharString* self, Icu::StringPiece other);
bool APS5_VABI _ZNK6icu_6810CharStringneENS_11StringPieceE_nid_postfix(const Icu::CharString* self, Icu::StringPiece other);
}
