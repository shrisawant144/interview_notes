# C Memory Layout: Alignment, Padding, ABI, and Platform - Detailed Discussion

This note goes deeper than the usual "padding is extra bytes in a struct" explanation.

The real story is:

- the C language gives only part of the picture
- the target ABI fills in many layout details
- the compiler implements those ABI rules
- the final layout affects correctness, performance, binary compatibility, and hardware interaction

If you understand alignment, padding, and ABI well, you can reason much more confidently about:

- `struct` layout
- arrays of structs
- cross-platform behavior
- hardware register blocks
- DMA buffers
- file and network formats
- shared libraries and binary compatibility

---

## 1. Why This Topic Matters

Many bugs that look random are actually layout bugs:

- a `struct` is larger than expected
- a protocol parser works on one machine and breaks on another
- a DMA engine rejects a buffer because of alignment
- a packed struct causes a bus fault on one MCU
- a shared library compiled with one toolchain does not match a caller compiled with another

This topic matters because memory layout is not just a "compiler detail." It is part of how your program physically exists in memory.

---

## 2. Key Terms First

Before going into examples, fix these terms clearly.

| Term | Meaning |
| --- | --- |
| `size` | How many bytes an object occupies |
| `alignment` | Which addresses the object is allowed or expected to start at |
| `offset` | Byte position of a member inside a larger object |
| `padding` | Extra bytes inserted to satisfy alignment rules |
| `internal padding` | Padding between members |
| `tail padding` | Padding at the end of a struct |
| `ABI` | Application Binary Interface: binary-level rules for layout, calling, and interoperability |
| `platform` | Usually architecture plus OS plus ABI plus toolchain conventions |

Two ideas are easy to confuse:

- `size` tells you how much memory an object uses
- `alignment` tells you where that object may begin

These are related, but not the same.

---

## 3. What Alignment Actually Means

An object with alignment `N` is usually placed at an address that is a multiple of `N`.

Examples:

- alignment `1`: any address is valid
- alignment `2`: address must be divisible by 2
- alignment `4`: address must be divisible by 4
- alignment `8`: address must be divisible by 8

So if an `int` has alignment `4`, valid starting addresses are typically:

```text
0, 4, 8, 12, 16, ...
```

### Why CPUs care

Many CPUs fetch data most efficiently when it is naturally aligned.

Misaligned access may cause:

- extra memory cycles
- multiple bus transactions
- slower generated code
- alignment traps or faults on strict architectures

On some desktop CPUs, misaligned access is allowed but slower.
On some embedded CPUs, it may fault or require special handling.

That is why alignment is not just "wasted bytes." It exists for hardware and ABI reasons.

### Typical example values

These are common, not universal:

| Type | Typical size | Typical alignment |
| --- | --- | --- |
| `char` | 1 | 1 |
| `short` | 2 | 2 |
| `int` | 4 | 4 |
| `long` | 4 or 8 | 4 or 8 |
| `float` | 4 | 4 |
| `double` | 8 | 4 or 8 |
| pointer | 4 or 8 | 4 or 8 |

Important:

- the C standard does not fix all of these values
- the target ABI usually does

---

## 4. The Basic Struct Layout Rule

For a struct member:

1. take the current offset
2. round it up to the member's required alignment
3. place the member there
4. advance by the member's size

A useful mental formula is:

```text
aligned_offset = round_up(current_offset, member_alignment)
```

One common round-up formula is:

```text
round_up(x, a) = ((x + a - 1) / a) * a
```

This is the rule behind almost every ordinary struct layout question.

---

## 5. What Padding Is

Padding is the extra space inserted so that the next member starts at a legal aligned address.

Example:

```c
struct A {
    char c;
    int i;
};
```

Assume:

- `char`: size 1, alignment 1
- `int`: size 4, alignment 4

Layout:

```text
offset 0   : c
offset 1-3 : padding
offset 4-7 : i
```

So:

- logical member sizes add to `1 + 4 = 5`
- actual struct size becomes `8`

That extra 3 bytes is internal padding.

---

## 6. Internal Padding vs Tail Padding

There are two different kinds of padding.

### Internal padding

Inserted between members.

Example:

```c
struct A {
    char c;
    int i;
};
```

The bytes between `c` and `i` are internal padding.

### Tail padding

Inserted at the end of the struct so that the total struct size is a multiple of the struct's alignment.

Example:

```c
struct B {
    int i;
    char c;
};
```

Assume `int` alignment is 4.

Layout:

```text
offset 0-3 : i
offset 4   : c
offset 5-7 : tail padding
```

Total size is `8`, not `5`.

### Why tail padding exists

Because arrays of structs must keep every element properly aligned.

If `sizeof(struct B)` were only 5, then in:

```c
struct B arr[2];
```

the second element would start 5 bytes after the first, and its `int` would likely be misaligned.

So tail padding is not arbitrary.
It preserves alignment for arrays.

---

## 7. The Struct Alignment Rule

The alignment of a struct is usually the maximum alignment of any of its members, unless you explicitly override it.

Example:

```c
struct C {
    char c;
    double d;
    short s;
};
```

If `double` requires alignment 8, then the struct itself usually has alignment 8.

That means:

- each `struct C` object starts at an address divisible by 8
- `sizeof(struct C)` is rounded up to a multiple of 8

This is why a single highly aligned member can affect the whole struct.

---

## 8. Worked Example Step by Step

Consider:

```c
struct S {
    char a;
    int b;
    short c;
};
```

Assume:

- `char`: size 1, align 1
- `int`: size 4, align 4
- `short`: size 2, align 2

Step-by-step layout:

1. `a` goes at offset 0
2. next free offset is 1
3. `b` needs alignment 4, so offset 1 is rounded up to 4
4. bytes 1-3 become padding
5. `b` occupies offsets 4-7
6. next free offset is 8
7. `c` needs alignment 2, and 8 is already valid
8. `c` occupies offsets 8-9
9. next free offset is 10
10. struct alignment is 4, so total size rounds up to 12

Final layout:

```text
offset 0   : a
offset 1-3 : padding
offset 4-7 : b
offset 8-9 : c
offset 10-11 : tail padding
```

So:

- member bytes = `1 + 4 + 2 = 7`
- actual size = `12`

---

## 9. Reordering Members Can Change Size

The order of members matters.

Compare:

```c
struct Bad {
    char a;
    int b;
    short c;
};
```

and:

```c
struct Better {
    int b;
    short c;
    char a;
};
```

Typical layout:

- `struct Bad`: size 12
- `struct Better`: size 8

Why?

- larger-alignment members placed earlier often reduce internal gaps
- the compiler cannot usually reorder members for you

### Important warning

Member reordering is only safe when layout is purely internal.

Do not reorder members casually if the struct is part of:

- a wire protocol
- a file format
- a shared-memory contract
- a hardware register map
- a public binary interface

In those cases, layout may already be externally fixed.

---

## 10. Arrays of Structs: The Most Important Consequence

Alignment and tail padding become much clearer when you think about arrays.

Example:

```c
struct P {
    int i;
    char c;
};
```

If `sizeof(struct P)` is 8, then:

```c
struct P arr[3];
```

might look like:

```text
arr[0] at offset 0
arr[1] at offset 8
arr[2] at offset 16
```

Now every `i` inside each element stays aligned.

This is the deep reason behind the "struct size is rounded up" rule.

Without tail padding, arrays would break member alignment for later elements.

---

## 11. Nested Structs and Unions

### Nested structs

A nested struct keeps its own alignment rules.

Example:

```c
struct Inner {
    short x;
    short y;
};

struct Outer {
    char tag;
    struct Inner inner;
    int count;
};
```

`inner` is treated as a member with:

- its own size
- its own alignment

The compiler aligns `inner` just like any other member.

### Unions

A union overlays its members in the same storage.

Typical rules:

- union size is at least the size of its largest member
- union alignment is usually the maximum alignment of its members

Example:

```c
union U {
    char c;
    int i;
    double d;
};
```

Typical result:

- size at least 8
- alignment typically 8 if `double` alignment is 8

That means a union can become large because of one strongly aligned member, just like a struct.

---

## 12. Alignment Is About More Than Structs

Alignment applies to:

- standalone objects
- array elements
- dynamically allocated memory
- stack frames
- parameters passed between functions

For example:

- `malloc` must return memory suitably aligned for objects the implementation promises it can hold
- the stack pointer often must obey ABI-required alignment at call boundaries
- SIMD or DMA may require stronger alignment than the default language minimum

So alignment is a whole-program and whole-platform rule, not just a struct-layout rule.

---

## 13. Architecture, Platform, and ABI: What Each One Means

These words get mixed together often, but they are not identical.

### Architecture

Usually means CPU instruction set and machine-level behavior:

- ARM
- x86
- RISC-V

Architecture influences:

- supported load/store instructions
- endianness possibilities
- alignment faults or penalties
- register set

### Operating system

Usually defines the process environment:

- executable format
- system calls
- process memory model
- loader behavior

### ABI

The ABI is the binary contract.

It usually defines things like:

- sizes and alignments of fundamental types
- struct and union layout rules
- calling convention
- how arguments are passed
- how return values are returned
- stack alignment at function calls
- symbol naming and linkage conventions at the binary level
- varargs rules

### Platform

In practice, "platform" often means all of these taken together:

- CPU family
- OS
- ABI
- sometimes toolchain conventions

This is why "same C code" can behave differently across platforms even when it is perfectly valid C.

---

## 14. C Standard vs ABI: Who Decides What?

The C standard does **not** fully define:

- exact size of `int`, `long`, pointer, or `double`
- exact struct layout details beyond language constraints
- exact alignment values
- calling convention

The ABI and implementation do.

So you can think of it this way:

- C standard: legal language rules
- ABI: binary layout and calling rules for a target
- compiler: turns the language into binaries that obey the ABI

That is why layout questions are often really ABI questions.

---

## 15. Common ABI Data Models

One major source of confusion is the size of integer and pointer types on different targets.

Common data models:

| Model | `int` | `long` | pointer |
| --- | --- | --- | --- |
| ILP32 | 4 | 4 | 4 |
| LP64 | 4 | 8 | 8 |
| LLP64 | 4 | 4 | 8 |

Typical examples:

- many 32-bit Unix-like systems: ILP32
- Linux x86-64: LP64
- Windows x64: LLP64

This alone can change struct size and member offsets.

---

## 16. Example: Same Source, Different Layout

Consider:

```c
struct X {
    char a;
    long b;
};
```

### On a typical LP64 system

- `char`: size 1, align 1
- `long`: size 8, align 8

Layout:

```text
offset 0   : a
offset 1-7 : padding
offset 8-15 : b
sizeof(struct X) = 16
```

### On a typical LLP64 system

- `char`: size 1, align 1
- `long`: size 4, align 4

Layout:

```text
offset 0   : a
offset 1-3 : padding
offset 4-7 : b
sizeof(struct X) = 8
```

Same source.
Different ABI.
Different layout.

That is exactly why raw struct serialization is dangerous.

---

## 17. Example: Sometimes the Layout Does Not Change

Now consider:

```c
struct Y {
    char a;
    double b;
};
```

On many mainstream 64-bit ABIs:

- `double` size is 8
- `double` alignment is 8

Layout:

```text
offset 0   : a
offset 1-7 : padding
offset 8-15 : b
sizeof(struct Y) = 16
```

But you still should not assume this is universal across all targets.

Some 32-bit ABIs give `double` only 4-byte alignment.
So the exact rule is always target-dependent.

---

## 18. Padding Bytes Are Not Semantic Data

One subtle but important point:

Padding bytes are usually not meaningful program data.

That matters because:

- two logically equal structs may have different padding byte values
- `memcmp` on structs can give surprising results
- writing raw structs to disk can leak uninitialized padding bytes

Example problem areas:

- comparing structs with `memcmp`
- hashing raw struct bytes
- serializing raw struct memory

Safer approaches are:

- compare fields explicitly
- serialize fields explicitly
- initialize full storage carefully if raw-byte operations are required

---

## 19. Bitfields: Convenient but Tricky

Bitfields look tempting for tight layout control:

```c
struct Flags {
    unsigned ready : 1;
    unsigned error : 1;
    unsigned mode  : 2;
};
```

But bitfields are tricky because several details can be implementation- or ABI-dependent:

- allocation unit size
- bit ordering within storage
- packing strategy
- signedness surprises
- generated read-modify-write behavior

For that reason, bitfields are often a poor choice for:

- wire protocols
- file formats
- cross-compiler binary contracts
- low-level registers with strict access semantics

Manual masks and shifts are often safer and clearer at ABI boundaries.

---

## 20. Packed Structs: What They Do and Why They Are Risky

Compilers often let you reduce or remove padding with options such as:

- `#pragma pack(...)`
- `__attribute__((packed))`

These can be useful, but they are not free.

### What packing changes

Packing lowers alignment constraints for members or the whole struct so the compiler places fields more tightly.

Example:

```c
struct Normal {
    char c;
    int i;
};
```

Typical size: 8

Packed form:

```c
struct __attribute__((packed)) Packed {
    char c;
    int i;
};
```

Typical size: 5

### Why packed structs are dangerous

Because `i` may now sit at an address that is not aligned for `int`.

That can lead to:

- slower code
- extra byte-by-byte access sequences
- faults on strict-alignment targets
- UB or nonportable behavior if the compiler/platform cannot safely support the access style

### Good rule

Packed structs are acceptable only when you really mean "exact external byte layout matters more than natural alignment."

Even then, often the safest pattern is:

1. read bytes into a raw buffer
2. decode fields explicitly
3. copy into a normal host-native struct

That avoids unaligned dereferences.

---

## 21. Explicit Alignment

Sometimes you want **more** alignment, not less.

Compilers and standards provide tools such as:

- `_Alignas(...)` in C11
- `alignas(...)` in newer language/library contexts
- compiler extensions like `__attribute__((aligned(N)))`

Reasons to request stronger alignment:

- SIMD requirements
- DMA descriptors or buffers
- cache-line alignment
- hardware-specific requirements

Example:

```c
_Alignas(16) unsigned char dma_buffer[256];
```

This can be important when hardware requires a buffer to start on a 16-byte boundary.

---

## 22. Hardware Register Mapping: A Special Case

People often try to map hardware registers with structs, which can be useful, but it must be done carefully.

Example style:

```c
struct UartRegs {
    volatile unsigned int DR;
    volatile unsigned int SR;
    volatile unsigned int CR;
};
```

### What can go wrong

- wrong field sizes
- missing reserved gaps
- unexpected padding
- wrong alignment assumptions
- wrong access width

### Better mindset

For hardware register blocks:

- use exact-width integer types when appropriate
- represent reserved hardware gaps explicitly as reserved fields
- check offsets with `offsetof`
- use `_Static_assert` when the layout is part of the hardware contract

Important nuance:

- compiler-inserted padding is usually **not** a good substitute for hardware-defined gaps
- if the hardware manual says there is a reserved 4-byte gap, represent it explicitly

That makes the code auditable and less dependent on accidental layout.

---

## 23. DMA and Buffer Alignment

DMA engines often have alignment rules that are stricter than ordinary CPU data rules.

Examples:

- source address must be 4-byte aligned
- destination address must be 8-byte aligned
- descriptor table must be 16-byte aligned

If you violate those rules, symptoms can include:

- silent transfer failure
- corrupted data
- hardware fault flags
- board-specific intermittent bugs

This is why alignment in embedded work is often not merely about speed. It can be a hard correctness requirement.

---

## 24. Why Raw Struct Serialization Is Usually Wrong

Do **not** assume you can safely do this for portable data:

```c
write(fd, &obj, sizeof obj);
```

or:

```c
send(sock, &obj, sizeof obj, 0);
```

Why not?

- padding bytes may exist
- padding bytes may be uninitialized
- endianness may differ
- type sizes may differ
- alignment rules may differ
- ABI may differ

Portable serialization should usually:

- use fixed-width types like `uint32_t`
- define byte order explicitly
- encode/decode field by field

In other words:

- in-memory layout is for the host
- wire format is a separate contract

Do not confuse them.

---

## 25. API vs ABI

This distinction matters a lot.

### API

The source-level interface:

- function names
- parameter types in headers
- macros
- documented semantics

### ABI

The binary-level interface:

- calling convention
- symbol names and binary representation
- struct layout
- type sizes
- stack alignment
- register usage

You can keep the same API and still break ABI.

Example:

- changing a public struct member type from `int` to `long`
- reordering public struct members
- changing packing or alignment attributes

Source code may still compile, but old binaries may break.

That is an ABI break.

---

## 26. Calling Convention Is Part of ABI Too

ABI is not only about struct layout.

It also defines how functions are called at the binary level:

- which registers carry arguments
- which arguments spill to the stack
- stack alignment at call time
- who saves which registers
- how return values are delivered

This matters for:

- assembly interop
- FFI
- shared libraries
- debugging stack frames
- varargs functions

So "ABI discussion" is broader than "padding discussion," even though layout is one major part of it.

---

## 27. How the Compiler Fits Into the Picture

The compiler is not inventing layout arbitrarily.
It is usually following the target ABI.

You can think of the chain like this:

```text
Architecture -> what the machine can do
ABI          -> exact binary rules for this target
Compiler     -> generates code and layout that follow those rules
Program      -> relies on that generated reality
```

This is why changing:

- target triple
- architecture
- ABI
- compiler options

can change layout even if the source code stays the same.

---

## 28. How to Inspect Layout in Real Code

These are the most practical tools.

### `sizeof`

Use it to check total object size:

```c
sizeof(struct MyType)
```

### `offsetof`

Use it to inspect member offsets:

```c
offsetof(struct MyType, member)
```

### `_Alignof`

Use it to inspect required alignment:

```c
_Alignof(struct MyType)
_Alignof(double)
```

### `_Static_assert`

Use it to lock in layout assumptions:

```c
_Static_assert(sizeof(struct MyType) == 16, "unexpected size");
_Static_assert(offsetof(struct MyType, field) == 8, "unexpected offset");
```

### Compiler warnings and tools

Useful options and tools include:

- `-Wpadded` to warn about added padding
- debug-info inspection tools such as `pahole`
- compiler-specific record-layout dumps when available

These are excellent when you need proof rather than guesswork.

---

## 29. Small Layout Inspection Example

```c
#include <stddef.h>
#include <stdio.h>

struct Demo {
    char a;
    int b;
    short c;
};

int main(void) {
    printf("sizeof(struct Demo) = %zu\n", sizeof(struct Demo));
    printf("_Alignof(struct Demo) = %zu\n", _Alignof(struct Demo));
    printf("offsetof(a) = %zu\n", offsetof(struct Demo, a));
    printf("offsetof(b) = %zu\n", offsetof(struct Demo, b));
    printf("offsetof(c) = %zu\n", offsetof(struct Demo, c));
    return 0;
}
```

This kind of tiny utility is often the fastest way to verify what your actual target is doing.

---

## 30. Common Bugs Caused by Poor Layout Assumptions

These show up often in real systems work:

### 1. Assuming `sizeof(struct)` equals sum of member sizes

Wrong because of internal and tail padding.

### 2. Writing raw structs to disk or network

Breaks because of padding, endianness, and ABI differences.

### 3. Comparing structs with `memcmp`

Can fail because padding bytes are not semantic fields.

### 4. Using packed structs and dereferencing them directly

May cause unaligned access problems.

### 5. Assuming `long` is the same size everywhere

False across LP64 vs LLP64 systems.

### 6. Using bitfields for external binary layouts

Often nonportable and compiler-sensitive.

### 7. Trusting compiler padding to match hardware reserved gaps

Very risky.
Represent hardware gaps explicitly.

---

## 31. Practical Rules for Portable Code

If layout is purely internal:

- reorder members to reduce wasted space when helpful
- prefer naturally aligned layouts
- profile before over-optimizing

If layout crosses a boundary:

- use fixed-width types
- define byte order explicitly
- do not serialize raw structs
- assert offsets and sizes if the layout is contractual
- avoid `long` in persistent binary formats
- avoid bitfields for portable external formats

If layout touches hardware:

- use exact register sizes
- use `volatile` only where it truly belongs
- represent reserved regions explicitly
- confirm offsets against the datasheet
- confirm alignment against bus and DMA rules

---

## 32. A Strong Mental Model

Keep this model in your head:

1. Every type has a size and an alignment requirement.
2. Each struct member starts at the next valid aligned offset.
3. Padding appears wherever needed to satisfy that rule.
4. The struct itself usually takes the maximum alignment of its members.
5. The final struct size is rounded up so arrays of that struct remain correctly aligned.
6. Exact values depend on the target ABI, not just on "the C language."

If you can reason through those six points, you can solve most alignment and padding questions.

---

## 33. Short Interview-Style Answers

### Why is struct size often larger than the sum of member sizes?

Because members must start at aligned offsets, and the compiler may add internal and tail padding to satisfy alignment and array-layout requirements.

### Why can the same struct have different size on Linux and Windows?

Because different ABIs may use different type sizes and alignment rules, such as LP64 vs LLP64.

### Why is tail padding needed?

So arrays of structs keep each element correctly aligned.

### Why is raw struct serialization unsafe?

Because padding, endianness, type sizes, and ABI rules can differ across machines.

### What is the difference between API and ABI?

API is the source-level interface; ABI is the binary-level contract.

---

## 34. One-Line Summary

> Alignment decides where data may start, padding is the space inserted to satisfy those rules, and the ABI decides the exact binary contract that your compiler follows on a given target.

---

## 35. Good Practice Checklist

- Use `sizeof`, `offsetof`, and `_Alignof` when verifying layout.
- Use `_Static_assert` when layout is contractual.
- Reorder members only for internal structs, not for externally fixed layouts.
- Do not serialize raw structs for portable formats.
- Be careful with packed structs.
- Treat bitfields as implementation-sensitive.
- Use fixed-width types for file, wire, and hardware-visible layouts.
- Confirm assumptions on every target that matters.

---

## 36. Suggested Practice

Try these exercises:

1. Write three structs with the same members in different orders and compare their sizes.
2. Print `sizeof`, `_Alignof`, and `offsetof` for each member.
3. Make an array of each struct and reason about element stride.
4. Replace `long` with fixed-width types and compare portability.
5. Create a packed struct and inspect how the compiler accesses it on your target.
6. Model a small hardware register block and assert every offset against a mock datasheet.

These exercises build real intuition quickly.
