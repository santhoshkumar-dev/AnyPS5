# libSceIcu

## add Functional

- [Resource arrays and tables](../../../core/libs/prx/libSceIcu/ResourceContainers.cpp) - `ResourceArray` and `ResourceTable` follow ICU 68.2 on its object layouts without resource tracing (24 and 40 bytes; `ResourceDataValue` is 80). The console module exports no `ResourceTracer` destructor and no `FileTracer`, which a build with tracing has, but its layouts are unmeasured. The value passed in is taken as a `ResourceDataValue`, as ICU does. Unreadable or unwritable guest memory throws, where ICU faults.
