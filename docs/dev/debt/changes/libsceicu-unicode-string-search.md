# libSceIcu

## add Functional

- [UnicodeString search](../../../core/libs/prx/libSceIcu/UnicodeStringSearch.cpp) - `indexOf` and `lastIndexOf` read the guest string into a host copy and search it with the bundled ICU. Unreadable guest memory throws, where ICU faults.
