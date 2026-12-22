# libSceIcu

## add Functional

- [CharString accessors](../../../core/libs/prx/libSceIcu/CharStringObject.cpp) - the default constructor, `data`, `length`, `operator[]` and the comparisons with a `StringPiece` follow ICU 68.2 on its 64-byte object layout. Unreadable or unwritable guest memory throws, where ICU faults. `append` and the copy constructor still throw.
