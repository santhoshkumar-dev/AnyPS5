# libSceIcu

## add Functional

- [CharacterIterator bounds](../../../core/libs/prx/libSceIcu/CharacterIteratorBounds.cpp) - `startIndex` and `endIndex` read the bounds of the ICU 68.2 iterator base, and assigning a `ForwardCharacterIterator` copies nothing, as that class has no fields. Unreadable guest memory throws, where ICU faults.
