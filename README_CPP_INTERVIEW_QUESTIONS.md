# C++ Interview Questions

This is a detailed C++ interview recall sheet.

Use it for:

- core and modern C++ revision
- OOP and design discussion
- STL and template recall
- performance, concurrency, and system-level follow-ups

## 1. Core C++ Basics

### 1. What does C++ add on top of C?

A strong answer should cover:

- Classes and access control.
- Constructors and destructors.
- References.
- Function overloading.
- Templates.
- RAII.
- Standard library containers and algorithms.
- Better abstraction and stronger type safety when used well.

### 2. What is the difference between `class` and `struct` in C++?

A strong answer should cover:

- The language difference is mainly the defaults.
- `struct` members and inheritance are public by default.
- `class` members and inheritance are private by default.
- Both can have methods, constructors, templates, and inheritance.

### 3. What are references, and how are they different from pointers?

A strong answer should cover:

- A reference is an alias and must be initialized.
- A pointer can be null and can be reseated.
- References are common for non-owning required parameters.
- Pointers are common when null or reseating is meaningful.

### 4. What is function overloading?

A strong answer should cover:

- Multiple functions can share a name if parameter lists differ.
- Overload resolution is done at compile time.
- Return type alone is not enough to overload a function.

### 5. What is the purpose of namespaces?

A strong answer should cover:

- They prevent name collisions.
- They help organize code into logical domains.
- They are especially useful in large codebases and libraries.

### 6. What is `const` correctness in C++?

A strong answer should cover:

- It prevents unintended mutation.
- Member functions marked `const` promise not to modify observable object state through that interface.
- It improves API clarity and compiler checking.

## 2. Constructors, Destructors, and Object Lifetime

### 7. What are constructors and destructors?

A strong answer should cover:

- Constructors initialize objects into valid states.
- Destructors release resources owned by the object.
- Stack object destruction happens automatically on scope exit.

### 8. What is RAII, and why is it central to C++?

A strong answer should cover:

- Resource lifetime is tied to object lifetime.
- Acquire resources in constructors, release in destructors.
- RAII simplifies cleanup on early returns and exceptions.
- It applies to memory, file handles, locks, sockets, and more.

### 9. What is the Rule of Three?

A strong answer should cover:

- If a class needs a custom destructor, copy constructor, or copy assignment operator, it often needs all three.
- This usually arises when the class owns a raw resource.

### 10. What is the Rule of Five?

A strong answer should cover:

- It extends the Rule of Three with move constructor and move assignment operator.
- Move support matters when resource ownership can be transferred efficiently.

### 11. What is the Rule of Zero?

A strong answer should cover:

- Prefer designs where you do not write custom special member functions at all.
- Compose with RAII-owning standard types so the compiler-generated defaults are correct.

### 12. What is copy construction vs copy assignment?

A strong answer should cover:

- Copy construction creates a new object from an existing one.
- Copy assignment replaces the contents of an already existing object.
- The two may have different edge cases and performance considerations.

### 13. What is move semantics?

A strong answer should cover:

- Move semantics transfer resources instead of copying them.
- They improve performance for temporary objects and ownership transfers.
- Moved-from objects must remain valid but need not retain their old value.

### 14. What does `std::move` actually do?

A strong answer should cover:

- It is a cast to an rvalue reference.
- It does not move anything by itself.
- Actual moving depends on move-enabled constructors or assignment operators.

### 15. What is copy elision?

A strong answer should cover:

- The compiler can omit some copies or moves and construct directly in the target storage.
- It improves performance and is guaranteed in some cases in modern C++.

### 16. What is initialization order in a class?

A strong answer should cover:

- Base classes are initialized before derived members.
- Members are initialized in the order of declaration, not initializer-list order.
- Misunderstanding this can cause subtle bugs.

## 3. OOP, Inheritance, and Polymorphism

### 17. What is inheritance?

A strong answer should cover:

- A derived class reuses and extends a base class interface or implementation.
- It should represent a genuine is-a relationship.
- Poor inheritance design causes tight coupling and fragile APIs.

### 18. What is polymorphism?

A strong answer should cover:

- Different types can be used through a common interface.
- In C++, runtime polymorphism usually means virtual functions.
- Compile-time polymorphism often comes from templates.

### 19. What are virtual functions?

A strong answer should cover:

- They enable runtime dispatch through a base interface.
- The actual function called depends on the dynamic type of the object.
- This is useful when behavior varies behind a common abstraction.

### 20. Why do polymorphic base classes often need a virtual destructor?

A strong answer should cover:

- Deleting through a base pointer must run the derived destructor too.
- Without a virtual destructor, that deletion is undefined behavior.

### 21. What is object slicing?

A strong answer should cover:

- Copying a derived object into a base object by value discards the derived part.
- Polymorphic objects should usually be handled by reference, pointer, or suitable wrappers.

### 22. What is the difference between overloading, overriding, and hiding?

A strong answer should cover:

- Overloading is same name with different parameters in one scope.
- Overriding is a derived virtual function replacing a matching base virtual function.
- Hiding happens when a derived declaration with the same name hides base overloads.

### 23. What is an abstract class?

A strong answer should cover:

- It has at least one pure virtual function.
- You cannot instantiate it directly.
- It models an interface or incomplete shared concept.

### 24. When is inheritance a bad choice?

A strong answer should cover:

- When composition is simpler.
- When the relationship is not truly is-a.
- When you only want code reuse rather than substitutability.
- When virtual dispatch and coupling add unnecessary complexity.

## 4. Templates and Generic Programming

### 25. What are templates?

A strong answer should cover:

- They let you write generic code parameterized by type or value.
- The compiler generates concrete instantiations when needed.
- Templates support zero-cost abstractions when used well.

### 26. What is the difference between function templates and class templates?

A strong answer should cover:

- Function templates generate functions.
- Class templates generate types.
- Type deduction often helps function templates more directly.

### 27. What is compile-time polymorphism?

A strong answer should cover:

- Behavior is selected at compile time, often using templates or overloading.
- It can remove runtime dispatch cost and improve optimization.

### 28. What is `constexpr`, and how is it different from `const`?

A strong answer should cover:

- `const` means read-only through that name.
- `constexpr` means a value or function can participate in compile-time evaluation in constant-expression contexts.
- `constexpr` is powerful for lookup tables, sizes, and zero-runtime-cost helpers.

### 29. What is `auto`, and when can it hurt readability?

A strong answer should cover:

- `auto` asks the compiler to deduce the type.
- It reduces repetition and helps with complex iterator or lambda-heavy types.
- It can hurt readability when the deduced type is not obvious from the right-hand side.

### 30. What are some template downsides?

A strong answer should cover:

- Harder error messages.
- Larger binaries from many instantiations.
- Longer compile times.
- Overly clever abstractions that are hard for teams to maintain.

## 5. STL, Containers, Iterators, and Algorithms

### 31. When would you use `std::vector`?

A strong answer should cover:

- For dynamic contiguous storage.
- It has strong cache locality.
- It is usually the default sequence container unless another need dominates.

### 32. When would you use `std::array`?

A strong answer should cover:

- For fixed-size storage known at compile time.
- It behaves like a value type and works well with standard algorithms.

### 33. What is the difference between `std::vector`, `std::list`, and `std::deque`?

A strong answer should cover:

- `std::vector` is contiguous and usually fastest for general use.
- `std::list` is node-based with poor cache locality and is less useful than many people assume.
- `std::deque` supports efficient push/pop at both ends.

### 34. What is the difference between `std::map` and `std::unordered_map`?

A strong answer should cover:

- `std::map` is ordered, usually tree-based, with O(log n) lookup.
- `std::unordered_map` is hash-based with average O(1) lookup.
- Memory use, iteration order, worst-case behavior, and key requirements differ.

### 35. What are iterators?

A strong answer should cover:

- They generalize traversal across different containers.
- Algorithms operate on iterator ranges rather than container-specific APIs.
- Iterator category affects what operations are valid and efficient.

### 36. What is iterator invalidation?

A strong answer should cover:

- Some container operations make existing iterators, pointers, or references invalid.
- For example, `vector` reallocation can invalidate them.
- This is a common source of subtle bugs.

### 37. Why are standard algorithms important?

A strong answer should cover:

- They are reusable, expressive, and well-tested.
- They often produce clearer intent than hand-written loops.
- They work across containers through iterators.

### 38. What are lambdas, and where are they useful?

A strong answer should cover:

- Lambdas are unnamed function objects.
- They are useful for callbacks, local custom behavior, and algorithms.
- Capture behavior should be understood clearly.

### 39. What is the difference between `emplace_back` and `push_back`?

A strong answer should cover:

- `push_back` inserts an existing object.
- `emplace_back` constructs the object directly in place.
- The difference matters most when avoiding temporary construction, but readability still matters.

## 6. Smart Pointers and Resource Ownership

### 40. What is the difference between `unique_ptr`, `shared_ptr`, and `weak_ptr`?

A strong answer should cover:

- `unique_ptr` means exclusive ownership.
- `shared_ptr` means reference-counted shared ownership.
- `weak_ptr` is a non-owning observer for `shared_ptr`-managed objects.

### 41. When is `shared_ptr` a bad default?

A strong answer should cover:

- It can hide ownership mistakes.
- Reference counting has overhead.
- Cycles can leak memory.
- Exclusive ownership is usually clearer when possible.

### 42. What do smart pointers not solve?

A strong answer should cover:

- They do not fix poor ownership modeling.
- They do not make every lifetime safe automatically.
- They do not replace stack allocation when automatic lifetime is simpler.

### 43. Why prefer RAII objects over raw `new` and `delete`?

A strong answer should cover:

- Cleanup becomes automatic.
- Failure paths are safer.
- Ownership intent is clearer.
- Manual `delete` is easy to forget or misuse.

## 7. Exceptions, Error Handling, and API Design

### 44. What is exception safety?

A strong answer should cover:

- Code should remain correct when exceptions occur.
- Important guarantees are basic, strong, and no-throw.
- RAII is the main tool for maintaining correctness during unwinding.

### 45. What is `noexcept`, and why does it matter?

A strong answer should cover:

- It declares that a function does not throw exceptions.
- It affects optimization and sometimes overload behavior.
- Move operations are often more valuable when marked `noexcept`.

### 46. When would you use exceptions vs return-status errors?

A strong answer should cover:

- Exceptions are good for separating error handling from normal flow when the codebase allows them.
- Return-status approaches may be preferred in low-level, embedded, or exception-free codebases.
- Consistency within a project matters.

### 47. What makes a C++ API pleasant to use correctly?

A strong answer should cover:

- Clear ownership.
- Strong invariants.
- Minimal surprise around lifetime.
- Good const correctness.
- Appropriate value vs reference semantics.
- Narrow interfaces and meaningful types.

## 8. Modern C++ Features Worth Knowing

### 48. What problem does `enum class` solve?

A strong answer should cover:

- Stronger scoping.
- Fewer accidental implicit conversions to integers.
- Better type safety than old unscoped enums.

### 49. What are `std::optional` and `std::variant` used for?

A strong answer should cover:

- `std::optional` models presence or absence of a value.
- `std::variant` models one value from a fixed set of types.
- They make intent clearer than ad hoc sentinel values or raw unions in many cases.

### 50. What is `std::string_view`, and what is the main lifetime caveat?

A strong answer should cover:

- It is a non-owning view into character data.
- It avoids copies.
- The referenced data must outlive the view.

### 51. What is `std::span`?

A strong answer should cover:

- It is a non-owning view over contiguous memory.
- It helps represent pointer-plus-length pairs more safely.
- It does not own the underlying storage.

## 9. Concurrency and Multithreading

### 52. What is a data race?

A strong answer should cover:

- Two or more threads access the same memory concurrently.
- At least one access is a write.
- There is no proper synchronization.
- In C++, this is undefined behavior.

### 53. What are `std::thread`, `std::mutex`, and `std::lock_guard` used for?

A strong answer should cover:

- `std::thread` creates a thread of execution.
- `std::mutex` protects shared state.
- `std::lock_guard` uses RAII to lock and unlock automatically.

### 54. What is `std::atomic` for?

A strong answer should cover:

- It supports atomic operations on shared variables without traditional mutex locking for some patterns.
- It is not a blanket replacement for all synchronization design.
- Compound invariants may still require locks.

### 55. What is a condition variable?

A strong answer should cover:

- It lets threads wait efficiently for a condition to become true.
- It should be used with a predicate and a mutex.
- Spurious wakeups mean waiting in a loop is important.

## 10. Performance, Systems, and Debugging

### 56. Why can virtual dispatch be a performance or design concern?

A strong answer should cover:

- It adds indirection.
- It may reduce inlining opportunities.
- It can complicate layout and reasoning in low-level code.
- It is still a good tool when the abstraction need is real.

### 57. Why are stack allocation and value semantics often preferred?

A strong answer should cover:

- Lifetime is simpler and clearer.
- Fewer allocations often means better performance.
- Less ownership complexity reduces bugs.

### 58. What can make a C++ program unexpectedly slow?

A strong answer should cover:

- Unnecessary copies.
- Hidden allocations.
- Poor container choice.
- Cache-unfriendly layout.
- Excessive locking.
- String churn.
- Virtual dispatch in hot paths.
- Failure to profile before optimizing.

### 59. What would you inspect first in a C++ crash or memory corruption bug?

A strong answer should cover:

- Lifetime issues.
- Iterator invalidation.
- Out-of-bounds access.
- Use-after-free.
- Bad ownership transfer.
- Thread-safety problems.
- Sanitizer and debugger evidence.

### 60. What do you look for in a C++ code review?

A strong answer should cover:

- Ownership and lifetime clarity.
- Correct copy and move behavior.
- API clarity and const correctness.
- Avoidable complexity in templates or inheritance.
- Safe concurrency patterns.
- Good tests and edge-case handling.

## 11. Common Live Coding and Follow-Up Prompts

Be ready for these:

- Implement a small string or buffer class and discuss why you probably should not ship it over `std::string`.
- Write a fixed-capacity stack or queue.
- Reverse a linked list.
- Design an LRU cache.
- Build a class hierarchy and then discuss why composition may be better.
- Write a thread-safe queue.
- Explain move constructor vs copy constructor with a resource-owning class.
- Compare `vector` and `list` for a specific use case.
- Explain iterator invalidation for a chosen container.
- Design a small RAII wrapper for a file descriptor or mutex.
