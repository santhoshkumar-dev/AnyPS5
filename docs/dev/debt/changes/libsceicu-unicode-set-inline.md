# libSceIcu

## add Functional

- [UnicodeSet inline members](../../../core/libs/prx/libSceIcu/UnicodeSetInline.cpp) - `toUSet` and `fromUSet` return the same pointer, `containsSome` is the negation of `containsNone`, and `getCodepoint` and `isString` read the code point of the 64-byte ICU 68.2 iterator, as ICU 68.2 does. Unreadable guest memory throws, where ICU faults.
