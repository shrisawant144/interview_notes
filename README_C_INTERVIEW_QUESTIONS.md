# C Interview Questions

This is a detailed C interview recall sheet.

Use it for:

- core language revision
- pointer and memory revision
- system-level and embedded interviews
- live coding and debugging practice

## 1. Core Language Basics

### 1. What is the difference between a declaration and a definition?

A strong answer should cover:

- A declaration introduces a name and type to the compiler.
- A definition creates the actual object or function body.
- `extern int x;` is a declaration.
- `int x = 0;` is a definition.

### 2. What is the difference between scope, lifetime, and linkage?

A strong answer should cover:

- Scope is where a name can be used in source code.
- Lifetime is how long an object exists in memory.
- Linkage controls whether the same identifier refers to the same entity across translation units.
- Linkage can be external, internal, or none.

### 3. What does `static` mean in C?

A strong answer should cover:

- For local variables, `static` gives static storage duration.
- The value persists across function calls.
- For file-scope objects or functions, `static` gives internal linkage.
- Internal linkage hides the symbol from other translation units.

### 4. What does `const` mean in different positions?

A strong answer should cover:

- `const int *p` means do not modify the pointed-to value through `p`.
- `int *const p` means the pointer itself cannot change after initialization.
- `const int *const p` means both are restricted.
- `const` improves API clarity and compiler checking.

### 5. What does `volatile` mean, and what does it not mean?

A strong answer should cover:

- `volatile` tells the compiler that the object may change outside normal program flow.
- Typical uses include memory-mapped registers, ISR-shared flags, and hardware state.
- The compiler should not optimize away required reads or writes to a volatile object.
- `volatile` does not make code atomic, thread-safe, or ordered across CPUs by itself.

### 6. How does pass-by-value work in C?

A strong answer should cover:

- All function parameters are passed by value in C.
- Pointer parameters are copied addresses.
- To modify caller-owned data, pass a pointer to that data.
- Reassigning a local pointer parameter does not change the caller's pointer.

### 7. What is the difference between an array and a pointer?

A strong answer should cover:

- An array is a real object with fixed size in its declared context.
- A pointer is a variable that stores an address.
- In many expressions, an array decays to a pointer to its first element.
- `sizeof(array)` and `sizeof(pointer)` are very different.
- Arrays are not assignable; pointers are.

### 8. What are lvalues and rvalues in practical C terms?

A strong answer should cover:

- An lvalue refers to an object location that can often appear on the left side of assignment.
- An rvalue is a value that is not a persistent assignable object in that context.
- This matters for expressions, assignment targets, and API design.

### 9. What are integer promotions and usual arithmetic conversions?

A strong answer should cover:

- Small integer types are often promoted to `int` or `unsigned int` in expressions.
- Mixed signed and unsigned arithmetic can change results unexpectedly.
- This is a common source of comparison bugs and overflow surprises.

### 10. Why is mixing signed and unsigned values dangerous?

A strong answer should cover:

- Negative signed values can convert to large unsigned values.
- Comparisons can behave unexpectedly.
- Loops and bounds checks can silently break.
- Use clear types for sizes, indexes, and arithmetic.

### 11. What is undefined behavior? Give examples.

A strong answer should cover:

- Undefined behavior means the C standard imposes no requirements on the result.
- Examples include out-of-bounds access, use-after-free, dereferencing invalid pointers, signed overflow, and reading uninitialized values.
- UB may appear to work until compiler options, architecture, or optimization changes.

### 12. What is implementation-defined behavior?

A strong answer should cover:

- The compiler must document the chosen behavior.
- Examples include sizes of integer types, signedness of `char`, and some shift behaviors.
- Portable code should avoid relying on compiler-specific choices unless documented.

## 2. Pointers, Arrays, Strings, and Memory

### 13. What are wild pointers, dangling pointers, and null pointers?

A strong answer should cover:

- A wild pointer is uninitialized.
- A dangling pointer points to memory that is no longer valid.
- A null pointer points to no object.
- Each causes different classes of bugs and should be handled differently.

### 14. What are the most common pointer bugs in C?

A strong answer should cover:

- Dereferencing null or invalid pointers.
- Use-after-free.
- Double free.
- Returning addresses of local variables.
- Pointer arithmetic errors.
- Ownership confusion.

### 15. What is pointer arithmetic, and why is it scaled?

A strong answer should cover:

- Adding 1 to a pointer advances by `sizeof(*pointer)`.
- Pointer arithmetic is based on element type, not raw bytes.
- Byte-level access should use `char *`, `unsigned char *`, or `uint8_t *` where appropriate.

### 16. What is the difference between `char *s = "abc";` and `char s[] = "abc";`?

A strong answer should cover:

- The first usually points to a string literal.
- The second creates a writable array copy.
- Modifying a string literal is undefined behavior.
- `sizeof` behaves differently for the two forms.

### 17. Why are C strings error-prone?

A strong answer should cover:

- Strings are just null-terminated byte arrays.
- Buffer sizes must be managed manually.
- Missing terminators cause over-read bugs.
- Copying and concatenation can overflow fixed buffers.

### 18. What are the differences between `malloc`, `calloc`, `realloc`, and `free`?

A strong answer should cover:

- `malloc` allocates raw bytes with indeterminate contents.
- `calloc` allocates and zero-initializes memory.
- `realloc` resizes an existing allocation and may move it.
- `free` releases allocated memory.
- The return value of `realloc` must be handled carefully to avoid leaks.

### 19. What memory bugs come from incorrect `malloc` and `free` usage?

A strong answer should cover:

- Memory leaks.
- Double free.
- Use-after-free.
- Writing beyond allocation size.
- Losing the only pointer to an allocation.
- Freeing non-heap memory.

### 20. What is the difference between shallow copy and deep copy?

A strong answer should cover:

- A shallow copy copies field values directly, including pointer addresses.
- A deep copy also duplicates owned heap data.
- Shallow copies can cause aliasing, double free, and accidental shared mutation.

### 21. What are alignment and padding in a struct?

A strong answer should cover:

- Members are placed with alignment rules chosen by the ABI/compiler.
- Padding may appear between members and at the end.
- Member order affects total size.
- Alignment can affect performance and sometimes correctness.

### 22. What is a union, and when is it useful?

A strong answer should cover:

- A union allows multiple members to share the same storage.
- It is useful for alternative views of the same memory or tagged data patterns.
- Only one interpretation is logically active at a time.
- Type-punning with unions should be handled carefully for portability.

### 23. What is endianness, and why does it matter?

A strong answer should cover:

- Endianness describes byte order in multi-byte values.
- Common forms are little-endian and big-endian.
- It matters for protocols, file formats, networking, and hardware registers.

### 24. What is the difference between stack allocation and heap allocation?

A strong answer should cover:

- Stack memory is usually automatic and tied to scope exit.
- Heap memory is dynamic and manually managed in C.
- Stack allocation is simpler and usually faster.
- Heap usage adds ownership and failure-handling complexity.

## 3. Functions, Headers, Preprocessor, and Build

### 25. Why are function prototypes important?

A strong answer should cover:

- They allow the compiler to type-check calls.
- They prevent argument and return-type mismatches.
- They make interfaces explicit.

### 26. What is the difference between a macro and an `inline` function?

A strong answer should cover:

- Macros are preprocessor text substitution.
- `inline` functions are real functions checked by the compiler.
- Macros can evaluate arguments multiple times.
- `inline` functions are usually safer and easier to debug.

### 27. What macro pitfalls should you remember?

A strong answer should cover:

- Missing parentheses around parameters or the full expression.
- Repeated evaluation of side-effect expressions.
- Namespace pollution.
- Hidden type assumptions.
- Debugging difficulty.

### 28. What are header guards, and why do we need them?

A strong answer should cover:

- They prevent multiple inclusion in one translation unit.
- They avoid redefinition errors.
- The common form uses `#ifndef`, `#define`, and `#endif`.

### 29. What is a translation unit?

A strong answer should cover:

- It is a source file after preprocessing plus included header expansions.
- Each translation unit is compiled separately before linking.
- Poor header hygiene can create duplicate definitions or coupling problems.

### 30. What is the difference between internal and external linkage?

A strong answer should cover:

- Internal linkage limits visibility to one translation unit.
- External linkage allows use across translation units.
- `static` at file scope is the common internal-linkage tool.

### 31. What are the main build stages from source to executable?

A strong answer should cover:

- Preprocessing.
- Compilation.
- Assembling.
- Linking.
- Debug and optimization flags influence both behavior and diagnosability.

### 32. What is the role of a linker?

A strong answer should cover:

- It resolves symbol references across object files and libraries.
- It lays out sections in the final binary.
- It reports duplicate or missing symbol issues.

### 33. Why separate declarations into headers and definitions into source files?

A strong answer should cover:

- It exposes interfaces while limiting implementation dependencies.
- It reduces recompilation and duplicate-definition problems.
- It helps modular design.

## 4. Structs, Enums, Typedefs, and API Design

### 34. When should you use `enum`?

A strong answer should cover:

- For named integral constants representing states or modes.
- It improves readability over raw numbers.
- It helps document valid values.

### 35. What are the pros and cons of `typedef`?

A strong answer should cover:

- It can improve readability for repeated complex types.
- It can hide pointer-ness too much if misused.
- It is useful for function-pointer types and portability aliases.

### 36. How would you design a C API that is easy to use correctly?

A strong answer should cover:

- Clear ownership rules.
- Explicit input and output parameters.
- Error returns that are hard to ignore.
- Minimal hidden global state.
- Predictable lifetime requirements.
- Good header documentation.

### 37. Why is `size_t` commonly used for sizes and indexes?

A strong answer should cover:

- It is the standard unsigned type for object sizes.
- It matches the result type of `sizeof`.
- It is appropriate for memory sizes and array lengths, though signed/unsigned interaction must still be handled carefully.

## 5. Practical Low-Level and Systems Questions

### 38. Why are bitwise operations important in C interviews?

A strong answer should cover:

- They show whether you understand low-level data representation.
- They are used for masks, flags, permissions, protocols, and register control.
- You should be able to set, clear, toggle, and test bits confidently.

### 39. What is a read-modify-write sequence, and why can it be risky?

A strong answer should cover:

- Code reads a value, changes selected bits, then writes it back.
- It can be unsafe with shared state, hardware side effects, interrupts, or concurrent writers.
- Some hardware registers require special handling.

### 40. What is memory-mapped I/O?

A strong answer should cover:

- Hardware registers are exposed at fixed addresses in the memory map.
- Software reads and writes them like ordinary memory, usually through volatile-qualified access.
- Correct typing, alignment, and access width matter.

### 41. Why doesn't `volatile` solve concurrency problems?

A strong answer should cover:

- It only affects optimization around accesses.
- It does not make compound operations atomic.
- It does not provide locking or ordering guarantees needed for threads.

### 42. How would you share data between an ISR and main code safely?

A strong answer should cover:

- Keep shared data minimal.
- Use volatile for simple shared flags when appropriate.
- Protect multi-step updates with interrupt masking or atomic mechanisms where required.
- Prefer short ISRs and move work to the main loop when possible.

### 43. What is reentrancy?

A strong answer should cover:

- Reentrant code can be safely interrupted and called again before the previous invocation completes.
- It avoids unsafe shared mutable state unless properly protected.
- This matters for signal handlers, ISRs, and multithreaded code.

### 44. What is the difference between `FILE *` and a file descriptor?

A strong answer should cover:

- `FILE *` is the buffered stdio abstraction from the C library.
- A file descriptor is the lower-level OS handle, common in POSIX systems.
- Buffered vs unbuffered behavior and portability differ.

### 45. What is the difference between a system call and a library call?

A strong answer should cover:

- A system call transitions into the kernel for OS services.
- A library call may be pure user-space code or may wrap one or more system calls.
- Understanding the boundary helps with performance and debugging.

### 46. Why do many embedded projects avoid dynamic allocation?

A strong answer should cover:

- Fragmentation risk.
- Unclear worst-case timing.
- Allocation failure handling complexity.
- Harder postmortem debugging.
- Fixed-size pools or static allocation are often preferred.

## 6. Data Structures, Algorithms, and Problem Solving

### 47. When would you prefer an array over a linked list?

A strong answer should cover:

- Arrays have better cache locality and lower per-element overhead.
- Random access is fast.
- Linked lists help only in specific insertion/removal patterns.
- In low-level work, arrays are often simpler and safer.

### 48. What is a ring buffer, and where is it useful?

A strong answer should cover:

- It is a fixed-size circular buffer using head/tail indices.
- It is useful for UART, logs, producer-consumer queues, and streaming data.
- Correct full/empty handling is important.

### 49. What time complexities should you know for common operations?

A strong answer should cover:

- Array indexing is O(1).
- Linear search is O(n).
- Binary search is O(log n) on sorted data.
- Linked-list traversal is O(n).
- Appending to a dynamic array is amortized O(1).

### 50. What common mistakes happen in binary search implementations?

A strong answer should cover:

- Off-by-one boundaries.
- Midpoint overflow in some languages or types.
- Infinite loops from incorrect update logic.
- Not defining the exact search invariant.

### 51. How do you choose between iterative and recursive solutions in C?

A strong answer should cover:

- Iterative solutions often give better control over stack usage.
- Recursion can be elegant but risks stack growth and hidden costs.
- In embedded C, recursion is often restricted or avoided.

### 52. How would you implement a memory pool in C, and why?

A strong answer should cover:

- Use fixed-size blocks managed through a free list or bitmap.
- It gives deterministic allocation behavior.
- It reduces fragmentation compared with a general heap.

## 7. Debugging, Testing, and Code Review

### 53. What would you check first if a C program crashes intermittently?

A strong answer should cover:

- Out-of-bounds writes.
- Use-after-free or double free.
- Uninitialized memory.
- Race conditions or ISR/signal interaction.
- Stack corruption.
- Compiler warnings and sanitizer results.

### 54. Which compiler warnings are especially valuable in C?

A strong answer should cover:

- Unused variables and parameters.
- Sign conversion issues.
- Implicit conversions.
- Missing prototypes.
- Uninitialized variable use.
- Suspicious pointer or format mismatches.

### 55. What do AddressSanitizer and UndefinedBehaviorSanitizer help catch?

A strong answer should cover:

- AddressSanitizer helps catch buffer overflows, use-after-free, and similar memory bugs.
- UndefinedBehaviorSanitizer helps catch some forms of UB such as signed overflow or invalid shifts.
- They are powerful during development, especially on host builds.

### 56. How would you make a C module testable?

A strong answer should cover:

- Separate pure logic from hardware or OS access.
- Use narrow interfaces and dependency injection through function pointers or wrappers where appropriate.
- Minimize hidden globals.
- Keep state explicit.

### 57. What do you look for in a C code review?

A strong answer should cover:

- Lifetime and ownership clarity.
- Bounds safety.
- Correct signed/unsigned handling.
- Clear error handling.
- Portability concerns.
- Hidden UB.
- Readability under pressure.

### 58. How do you answer "write safe C" in an interview?

A strong answer should cover:

- Validate sizes and indexes.
- Keep ownership obvious.
- Prefer simple control flow.
- Compile with warnings.
- Test edge cases.
- Avoid unnecessary dynamic allocation.
- Be explicit about assumptions and failure paths.

## 8. Common Live Coding and Follow-Up Prompts

Be ready for these:

- Reverse a string in place.
- Implement `strcpy` or a safer bounded copy routine.
- Find duplicates in an array.
- Implement a linked-list reversal.
- Detect a loop in a linked list.
- Write a ring buffer.
- Parse a CSV-like line into fields.
- Write a function to count set bits.
- Implement a simple state machine.
- Explain how you would debug a segmentation fault.
