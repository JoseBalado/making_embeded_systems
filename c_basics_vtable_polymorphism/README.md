# C Vtable Polymorphism Example

This example demonstrates how to implement runtime polymorphism in C using a **virtual method table (vtable)**—the same underlying mechanism C++ compilers use to implement virtual functions.

## How It Works

1. **The Vtable (`struct AnimalVTable`):** A single, shared `const` struct holding function pointers for a specific implementation (e.g., `DOG_VTABLE`, `CAT_VTABLE`).
2. **The Object (`struct Animal`):** Holds instance-specific data (like `name`) plus **one** pointer to its shared vtable.
3. **Explicit `self`:** Because C has no implicit `this` pointer, the struct instance is passed explicitly as the first argument (`buddy.vtable->speak(&buddy)`).

## Why Use a Vtable Instead of Inline Function Pointers?

* **Saves RAM:** Storing function pointers directly inside every struct instance duplicates those memory addresses for every object created. A vtable stores all function pointers once in read-only memory (`const`), costing each object instance only a single pointer (4 bytes on 32-bit MCUs, 8 bytes on 64-bit systems).
* **Faster Initialization:** Creating an instance only requires pointing to one pre-built table rather than assigning every function pointer individually.
* **Embedded Use Case:** Commonly used in Hardware Abstraction Layers (HALs) and device drivers where a generic interface (e.g., SPI, UART, or flash storage) needs to swap implementations at runtime.

## When to Avoid It

In idiomatic C, keeping data (`struct`) and behavior (plain functions like `dog_speak(&buddy)`) completely separate is simpler, faster, and avoids pointer indirection. Only reach for vtables when you genuinely need runtime polymorphism (such as storing different concrete types in the same array or swapping hardware drivers dynamically).

## Build and Run

```bash
gcc -Wall -Wextra -std=c99 vtable_polymorphism.c -o vtable_polymorphism
./vtable_polymorphism
