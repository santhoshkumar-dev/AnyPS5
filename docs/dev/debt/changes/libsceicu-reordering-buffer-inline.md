# libSceIcu

## add Functional

- [ReorderingBuffer constructor and accessors](../../../core/libs/prx/libSceIcu/ReorderingBufferObject.cpp) - the two-argument constructor, `isEmpty`, `length`, `getLastCC`, `setReorderingLimit` and `setIterator` follow ICU 68.2 on its 64-byte object layout. Unreadable or unwritable guest memory throws, where ICU faults. `init` and the members that append text still throw.
