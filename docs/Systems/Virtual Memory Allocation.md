# [#4](https://github.com/ArcaneDevelopments/ArcaneEngine/issues/4) Virtual Memory Allocation
## Purpose
The virtual memory allocation API lets the engine request memory directly from the operating system in whole pages, instead of going through ```malloc``` or ```new```. It is the lowest layer of memory management in the engine: allocators, arenas and pools are meant to be built on top of it, so that the engine decides how memory is dividded and the operating system only hands out pages.
The API is declared in ```Arcane.Core``` and implemented per platform in a backend project, so engine code calls the same functions on every operating system.

Include the API using:
```cpp
#include <Arcane/System/Memory.hpp>
```
