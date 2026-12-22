# libSceIcu

## add Functional

- [LocaleBased constructors](../../../core/libs/prx/libSceIcu/LocaleBasedObject.cpp) - the constructors store the two borrowed locale ID pointers, as in ICU 68.2. Unwritable guest memory throws, where ICU faults.
