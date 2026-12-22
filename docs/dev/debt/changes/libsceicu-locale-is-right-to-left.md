# libSceIcu

## add Functional

- [Locale::isRightToLeft and isBogus](../../../core/libs/prx/libSceIcu/LocaleState.cpp) - `isBogus` reads the flag of the ICU 68.2 object, and `isRightToLeft` passes the object's base name to `uloc_isRightToLeft`, whose limits it shares: a locale without a script whose language is not in ICU's built-in list throws, as the likely subtags data is not available.
