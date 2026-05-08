# 14 - 30-Day Plan, Exercises, Review Checklists, And Interview Drills

## Why This Chapter Matters

Reading is not enough.
You learn this material by:

- reading
- writing code
- changing old C code
- explaining ideas in your own words

This chapter helps you do that.

## 30-Day Plan

Use about 60 to 90 minutes a day.

### Week 1

Day 1:

- read Chapter 1
- write your own short summary of C vs C++ thinking

Day 2:

- read Chapter 2
- make one header and one source file

Day 3:

- read Chapter 3
- practice reference, pointer, and `const`

Day 4:

- add `const` member functions to a small class

Day 5:

- read Chapter 4
- convert one `struct + functions` design into a class

Day 6:

- write the rules that should stay true for that class

Day 7:

- read Chapter 5
- make a small `Led` or `Timer` class

### Week 2

Day 8:

- keep practicing constructors
- practice initializer lists

Day 9:

- read Chapter 6
- build one RAII guard

Day 10:

- draw lifetime notes for two or three objects

Day 11:

- read Chapter 7
- replace integers with `enum class`

Day 12:

- write two or three `constexpr` helpers

Day 13:

- use one `static_assert`

Day 14:

- review Chapters 1 to 7

### Week 3

Day 15:

- read Chapter 8
- redesign one driver API

Day 16:

- simplify that API more

Day 17:

- read Chapter 9
- write one tiny interface and one fake version for test

Day 18:

- compare composition and inheritance in one design

Day 19:

- read Chapter 10
- build a fixed-size template buffer

Day 20:

- try it with two data types

Day 21:

- read Chapter 11
- classify your types as value or resource owner

### Week 4

Day 22:

- read Chapter 12
- write your startup flow from reset to `main`

Day 23:

- wrap one C HAL function in a C++ class

Day 24:

- write one register helper

Day 25:

- read Chapter 13
- build two case-study examples

Day 26:

- revise memory and lifetime rules

Day 27:

- answer interview questions aloud

Day 28:

- write your own embedded C++ rules

Day 29:

- build a mini project with GPIO, UART, buffer, or state machine

Day 30:

- full review
- write what changed in your thinking

## Good Practice Projects

- `Led`
- `Button`
- `CriticalSectionGuard`
- `Uart`
- `CircularBuffer<T, N>`
- `Eeprom`
- `Controller`

## Review Checklist

Ask yourself:

- Can I explain why C++ is not just C with classes?
- Can I choose between value, reference, const reference, and pointer on purpose?
- Can I explain why constructor is better than `init` in many cases?
- Can I explain what RAII gives me?
- Can I tell who owns what in a design?
- Can I use `enum class` and `constexpr` well?
- Can I say when composition is better than inheritance?
- Can I write one small useful template?
- Can I explain my project rules for heap, exceptions, and RTTI?

## Interview Questions

1. Why is learning C++ only as "C with classes" a mistake?
2. What problem does a constructor solve?
3. When should you use reference instead of pointer?
4. What is `const` correctness?
5. What is the difference between `struct` and `class` in C++?
6. What is RAII?
7. Why is RAII useful in firmware?
8. What is the danger of storing a reference member?
9. Why might a guard type be non-copyable?
10. Why is composition often better than inheritance?
11. When are virtual functions useful?
12. Why are templates useful in embedded code?
13. Why should firmware developers care about startup before `main`?
14. What does `extern "C"` do?
15. Why do map file and assembly still matter?

## Short Model Answers

### What is the big mindset change?

`In C I think a lot about functions working on data. In C++ I also think about types, valid state, lifetime, and ownership.`

### Why is RAII useful?

`It makes cleanup automatic when scope ends, so early return bugs become less likely.`

### Why prefer composition first?

`Because it is often simpler, clearer, and cheaper than inheritance.`

### What is a good embedded C++ feature set?

`Classes, constructors, destructors, references, const, enum class, constexpr, RAII, and small templates.`

## After This Book

Good next topics are:

- deeper move semantics
- useful STL subset for your toolchain
- unit testing in C++
- Linux-side modern C++
- map file and assembly reading in more detail

## End Of Book

Your first goal is not to master every corner of C++.

Your real first goal is this:

`I can write clean embedded C++ code without losing control of memory, timing, and hardware behavior.`
