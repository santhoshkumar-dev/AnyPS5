// Derived from icu4c/source/common/unicode/locid.h@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/unicode/locid.h
//
// The upstream file's notice, verbatim:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (C) 1996-2015, International Business Machines
//   Corporation and others.  All Rights Reserved.

#include "prx/libSceIcu/LocaleState.hpp"
#include "prx/libSceIcu/include/InventoryExports.hpp"
#include "prx/libc/include/GuestWindow.hpp"

extern "C" {

std::int8_t APS5_VABI _ZNK6icu_686Locale7isBogusEv_nid_postfix(const Icu::Locale* self) {
    std::int8_t bogus;
    GuestCopyInOrThrow(&bogus, &self->isBogus, sizeof(bogus), __func__);
    return bogus;
}

std::int8_t APS5_VABI _ZNK6icu_686Locale13isRightToLeftEv_nid_postfix(const Icu::Locale* self) {
    const char* baseName;
    GuestCopyInOrThrow(&baseName, &self->baseName, sizeof(baseName), __func__);
    return uloc_isRightToLeft_nid_postfix(baseName);
}

}
