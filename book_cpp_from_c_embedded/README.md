# C to Embedded C++ Book

This folder is a simple book for a person who already knows C and wants to learn C++ for embedded systems.

This book is made for this path:

`C -> clean C++ -> embedded-safe C++`

This book is not for:

- desktop app first learning
- competitive programming
- using big STL features from day one

This book is for:

- firmware work
- driver design
- safe object use
- clear code
- fixed memory thinking

## Main Goal

The goal is not:

`I know all of C++`

The goal is:

`I can write clean embedded C++ code without losing control of memory, timing, and hardware behavior.`

## How To Read This Book

Read the chapters in order at least once.

Good way to study:

1. Read one chapter.
2. Type the examples by hand.
3. Take one old C example and rewrite it in that style.
4. Test it on your PC first.
5. Then think about the embedded limits.

## Chapter List

1. [01 - Mindset Shift: From C To Embedded C++](01_mindset_shift.md)
2. [02 - Program Structure, Headers, Namespaces, And Translation Units](02_program_structure_and_build_model.md)
3. [03 - References, Pointers, And Const Correctness](03_references_pointers_const.md)
4. [04 - Classes, Structs, Access Control, And The Object Model](04_classes_structs_and_object_model.md)
5. [05 - Constructors, Destructors, Initialization, And Special Members](05_constructors_destructors_initialization.md)
6. [06 - Lifetime, Scope, RAII, And Ownership Thinking](06_lifetime_raii_and_ownership.md)
7. [07 - Member Functions, `this`, Static Members, `enum class`, And `constexpr`](07_member_functions_static_enum_constexpr.md)
8. [08 - API Design, Composition, Overloading, And C++ Style For Drivers](08_api_design_and_composition.md)
9. [09 - Inheritance, Interfaces, Virtual Functions, And When To Avoid Them](09_inheritance_virtual_functions.md)
10. [10 - Templates For Zero-Cost Embedded Abstractions](10_templates_for_embedded.md)
11. [11 - Memory Layout, Static Allocation, Copy/Move Semantics, And No-Heap Design](11_memory_layout_and_no_heap_design.md)
12. [12 - C Interoperability, Register Wrappers, Startup, And Toolchain Reality](12_c_interop_registers_startup_toolchain.md)
13. [13 - Embedded Driver Case Studies And Design Patterns](13_driver_case_studies.md)
14. [14 - 30-Day Plan, Exercises, Review Checklists, And Interview Drills](14_plan_exercises_and_interview_drills.md)

## What This Book Focuses On

- classes
- constructors
- destructors
- references
- `const`
- RAII
- `enum class`
- `constexpr`
- simple templates
- driver-style design
- no-heap or low-heap thinking

## What This Book Does Not Push Early

- exceptions
- RTTI-heavy code
- `iostream`
- big STL use
- complex template tricks
- multiple inheritance

These topics are not bad forever.
They are just not the best place to start for your use case.

## Small Practice Ideas

- `Led` class
- `Button` class
- `Uart` class
- `CriticalSectionGuard`
- `CircularBuffer<T, N>`
- `Eeprom` class
- `StateMachine` class

## One Simple Rule

Use your C knowledge as a base.
But do not force C thinking on every C++ problem.
