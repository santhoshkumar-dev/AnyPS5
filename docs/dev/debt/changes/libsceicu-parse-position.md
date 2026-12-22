# libSceIcu

## add Functional

- [ParsePosition members](../../../core/libs/prx/libSceIcu/ParsePositionObject.cpp) - `operator==`, `operator=` and `getErrorIndex` follow ICU 68.2 on its 16-byte object layout; assignment keeps the virtual table. Unreadable or unwritable guest memory throws, where ICU faults. The constructors still throw: they need the class's virtual table.
