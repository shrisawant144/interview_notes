# 11 - Memory Layout, Static Allocation, Copy/Move Semantics, And No-Heap Design

## Why This Chapter Matters

Embedded work always comes back to memory.

You still care about:

- RAM size
- flash size
- stack use
- object size
- timing
- startup behavior

C++ does not remove these concerns.
It only gives you better tools.

## Object Layout Still Matters

C++ classes still use memory like real objects.

You still need to think about:

- member size
- alignment
- padding
- memory sections

That C knowledge still matters.

## Object Size

For simple classes, object size mostly depends on:

- data members
- alignment
- padding

Member functions do not get copied into each object.

So a class is not heavy just because it has functions.

## Padding

```cpp
class Example {
private:
    std::uint8_t a_;
    std::uint32_t b_;
    std::uint8_t c_;
};
```

There may be extra padding here.

Sometimes reordering members can help.
But do not destroy code clarity for tiny gains unless memory is really tight.

## Static Allocation Mindset

For many embedded systems, good default design is:

- local stack objects for temporary work
- static objects for long-life data when needed
- fixed-size buffers
- little or no heap use

C++ works very well with this style.

## Fixed-Size Containers

Good examples:

- `std::array<T, N>`
- `CircularBuffer<T, N>`
- fixed packet structs
- compile-time tables

These keep memory use clear.

## Copy Semantics

When an object is copied, its members are copied too.

This is fine for:

- config structs
- IDs
- small value-like types

But not always fine for:

- lock guards
- handle owners
- unique hardware owners

So always ask:

`Should this type be copyable?`

## Move Semantics

Move means transfer instead of full copy.

This is useful for some owning types.
But you do not need to force move logic into every embedded class.

Simple rule:

if a type owns something special, think about copy and move clearly.

## Rule Of Zero

Very good default idea:

if your class does not own a special resource, let compiler defaults do the work.

Example:

```cpp
struct DriverConfig {
    std::uint32_t baud;
    bool parity;
};
```

This kind of type usually does not need custom copy logic.

## Non-Copyable Types

Some types should not be copied.

Examples:

- lock guard
- file descriptor owner
- unique DMA session owner

Use:

```cpp
Type(const Type&) = delete;
Type& operator=(const Type&) = delete;
```

## Heap In Embedded Systems

C++ supports `new` and `delete`.
But the real question is:

`Should this project use heap here?`

Heap risks:

- fragmentation
- fail cases
- timing unpredictability
- harder ownership rules

Many embedded projects use one of these rules:

- no heap at all
- heap only at startup
- heap only in special subsystems

## C++ Is Still Useful Without Heap

Even with no heap, C++ still gives you:

- constructors
- destructors
- RAII
- templates
- `constexpr`
- stronger types

So good C++ does not require heavy dynamic allocation.

## `std::array` Is Very Useful

```cpp
std::array<std::uint8_t, 64> buffer{};
```

Why it is nice:

- size is part of the type
- works well with templates
- no heap
- value-like behavior

## Value Type Vs Resource Owner

It helps to split types into simple groups.

### Value type

Examples:

- config
- packet
- measurement
- ID

These are often easy to copy.

### Resource owner

Examples:

- lock guard
- file handle owner
- session guard

These need clear copy and move rules.

## Stack Use Still Matters

Watch for:

- big local arrays
- deep call chains
- big objects passed by value
- recursion

C++ can hide stack growth if you stop looking.
Do not stop looking.

## Common Mistakes

### Mistake 1

Thinking classes are heavy by default.

### Mistake 2

Ignoring copy behavior.

### Mistake 3

Using heap because online examples do.

### Mistake 4

Forgetting to check code size when templates grow.

## Small Exercises

1. Pick three types and say if they are value types or resource owners.
2. Decide which types should not be copied.
3. Replace one raw array with `std::array`.
4. Write your own project rule for heap use.

## End Of Chapter

Good embedded C++ still respects memory deeply.
The language helps you, but it does not replace careful thinking.
