# libSceIcu

## add Functional

- [BytesDictionaryMatcher transform and getType](../../../core/libs/prx/libSceIcu/BytesDictionaryMatcherObject.cpp) - both follow ICU 68.2 on its 32-byte object layout. Unreadable guest memory throws, where ICU faults. The constructors, destructors and `matches` still throw.
