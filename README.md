# making_embeded_systems
# Embedded Systems & Systems C Architecture

A collection of C23 implementations exploring embedded design patterns, memory ownership models, and decoupling trade-offs. 

Before porting peripherals to bare-metal microcontrollers, this repository uses **host-based prototypes** compiled with strict warnings and runtime sanitizers (`-Wall -Wextra -Wpedantic -fsanitize=address,undefined`) to verify memory safety, encapsulation boundaries, and architectural trade-offs.

## Engineering Focus

* **Memory Ownership & Determinism:** Comparing static file-scope allocation against dynamic heap allocation (`malloc`/`free`) to understand RAM footprint, lifecycle management, and fragmentation risks on systems without an MMU.
* **Encapsulation in Procedural C:** Using `static` linkage, header boundaries, and pointer-based APIs to decouple data structures from caller code without C++ class overhead.
* **Cost-Aware Abstractions:** Evaluating when plain structs and free functions outperform runtime polymorphism (`vtable` indirection) in readability, cache locality, and memory usage.
* **Tooling & Verification:** Standardized formatting (`.clang-format`), GCC 14 C23 builds, and AddressSanitizer / UndefinedBehaviorSanitizer checks on every target.

## Repository Contents

| Directory | Pattern | Key Implementation Details |
| :--- | :--- | :--- |
| `ch02_logger` | Static Encapsulated Module | Hides state inside `logger.c` via `static struct sLogStruct gLogData`, preventing external direct mutation while guaranteeing zero heap usage. |
| `ch02_logger_dynamic` | Opaque Pointer & Dynamic Allocation | Forward-declares `struct sLogStruct` in `logger.h` (hiding internal layout from callers) and allocates instances on the heap (`Log_Create` / `Log_Destroy`) with ASan leak verification. |
| `ch02_singleton` | Lazy Static Singleton | Combines static storage (`gLogData` + `isInitialized` guard) with a `Logger_GetInstance()` pointer API—avoiding dynamic allocation while sharing state across modules. |
| `c_basics_vtable_polymorphism` | Vtable Runtime Polymorphism | Separates shared `const` function pointer tables (`DOG_VTABLE`, `CAT_VTABLE`) from instance state (`struct Animal`) to avoid duplicating method pointers per object. |

## Build & Sanitizers

All examples are configured for **GCC 14 (`-std=c23`)** with AddressSanitizer and UndefinedBehaviorSanitizer enabled (`.vscode/tasks.json`):

```bash
gcc-14 -std=c23 -Wall -Wextra -Wpedantic -fsanitize=address,undefined -g ch02_logger/*.c -o ch02_logger/main
./ch02_logger/main
```

## Study References

* ***Making Embedded Systems*** — Elecia White (Architecture patterns, hardware interfaces, and resource constraints)
* ***Beej's Guide to C Programming*** — Brian "Beej" Hall (Pointers, memory layout, and core language mechanics)
* ***Modern C*** — Jens Gustedt (Modern C standards, type safety, and idiomatic C11–C23 design)

## Roadmap

* [x] Static, dynamic, and singleton module patterns (`ch02_*`)
* [x] Vtable memory layout and runtime polymorphism (`c_basics_vtable_polymorphism`)
* [x] Opaque pointer (`PImpl`-style) encapsulation in C
* [ ] Lock-free / ISR-safe ring buffers and state machines
* [ ] Bare-metal microcontroller port (GPIO, UART, and timer drivers)

