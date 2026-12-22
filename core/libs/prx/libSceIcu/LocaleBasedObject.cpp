// Derived from icu4c/source/common/locbased.h@84e1f26ea77152936e70d53178a816dbfbf69989 (ICU 68.2):
// https://github.com/unicode-org/icu/blob/84e1f26ea77152936e70d53178a816dbfbf69989/icu4c/source/common/locbased.h
//
// The upstream file's notice, verbatim:
//   © 2016 and later: Unicode, Inc. and others.
//   License & terms of use: http://www.unicode.org/copyright.html
//   Copyright (c) 2004-2014, International Business Machines
//   Corporation and others.  All Rights Reserved.

#include "prx/libSceIcu/LocaleBasedObject.hpp"
#include "prx/libc/include/GuestWindow.hpp"

namespace {

void Construct(Icu::LocaleBased* self, char* valid, char* actual, const char* function) {
    const Icu::LocaleBased based{valid, actual};
    GuestCopyOutOrThrow(self, &based, sizeof(based), function);
}

}

extern "C" {

void APS5_VABI _ZN6icu_6811LocaleBasedC1EPcS1__nid_postfix(Icu::LocaleBased* self, char* valid, char* actual) {
    Construct(self, valid, actual, __func__);
}

void APS5_VABI _ZN6icu_6811LocaleBasedC2EPcS1__nid_postfix(Icu::LocaleBased* self, char* valid, char* actual) {
    Construct(self, valid, actual, __func__);
}

void APS5_VABI _ZN6icu_6811LocaleBasedC1EPKcS2__nid_postfix(Icu::LocaleBased* self, const char* valid, const char* actual) {
    Construct(self, const_cast<char*>(valid), const_cast<char*>(actual), __func__);
}

}
