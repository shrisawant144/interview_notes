# Python Interview Questions

This is a detailed Python interview recall sheet.

Use it for:

- core Python revision
- scripting and backend-style interview prep
- practical coding, testing, and debugging recall
- concurrency and tooling follow-ups

## 1. Core Python Basics

### 1. What is the difference between `list`, `tuple`, `set`, and `dict`?

A strong answer should cover:

- `list` is ordered and mutable.
- `tuple` is ordered and usually immutable.
- `set` stores unique elements and supports fast membership testing.
- `dict` stores key-value pairs with fast average lookup.
- Container choice affects correctness, readability, and performance.

### 2. What is the difference between mutability and immutability?

A strong answer should cover:

- Mutable objects can change after creation.
- Immutable objects cannot.
- This affects hashing, sharing, copying, and API behavior.
- Common immutable examples include `int`, `str`, and `tuple` of immutable elements.

### 3. What is the difference between `is` and `==`?

A strong answer should cover:

- `==` checks value equality.
- `is` checks object identity.
- `is` is commonly used with `None`.
- Using `is` for normal value comparison is usually a bug.

### 4. Why is `def f(items=[]):` a problem?

A strong answer should cover:

- Default arguments are evaluated once when the function is defined.
- The same list instance is reused across calls.
- Mutations persist into later calls.
- The usual safe pattern is `None` and then create a new list inside the function.

### 5. What is truthiness in Python?

A strong answer should cover:

- Objects can be treated as true or false in boolean contexts.
- Empty containers, `0`, `0.0`, `None`, and `False` are falsey.
- Custom classes can define truth behavior.

### 6. What is the LEGB rule?

A strong answer should cover:

- Name lookup searches Local, Enclosing, Global, then Built-in scopes.
- This matters for closures, nested functions, and shadowing.

### 7. What is the difference between shallow copy and deep copy?

A strong answer should cover:

- Shallow copy copies the outer object only.
- Nested objects remain shared.
- Deep copy recursively duplicates nested objects.
- Shallow copies are common and efficient, but can surprise with nested mutable structures.

### 8. What does "everything is an object" mean in Python?

A strong answer should cover:

- Functions, classes, modules, and values are all objects.
- Objects have identity, type, and value/state.
- Behavior is often customized through special methods.

## 2. Strings, Bytes, and Data Handling

### 9. What is the difference between `str`, `bytes`, and `bytearray`?

A strong answer should cover:

- `str` represents text as Unicode.
- `bytes` is immutable binary data.
- `bytearray` is mutable binary data.
- Confusing text and bytes causes many real-world bugs.

### 10. Why is Unicode important in Python interviews?

A strong answer should cover:

- Text is not the same as raw bytes.
- Encoding and decoding boundaries must be explicit.
- Bugs often appear at file, network, and subprocess boundaries.

### 11. What are common string performance mistakes?

A strong answer should cover:

- Repeated string concatenation in loops.
- Unnecessary conversions between bytes and text.
- Ignoring normalization or encoding assumptions.

### 12. When would you use list comprehension vs generator expression?

A strong answer should cover:

- List comprehensions build the full list immediately.
- Generator expressions are lazy and more memory-efficient.
- Choose based on whether you need all results at once.

## 3. Functions, Closures, Decorators, and Iteration

### 13. What are `*args` and `**kwargs`?

A strong answer should cover:

- `*args` collects extra positional arguments into a tuple.
- `**kwargs` collects extra keyword arguments into a dictionary.
- They are useful for wrappers and flexible APIs.

### 14. What is a first-class function?

A strong answer should cover:

- Functions can be passed around, stored, returned, and assigned like other objects.
- This enables decorators, callbacks, and functional patterns.

### 15. What is a closure?

A strong answer should cover:

- An inner function retains access to variables from an enclosing scope even after the outer function returns.
- This is useful for decorators, factories, and partial behavior configuration.

### 16. What is a decorator?

A strong answer should cover:

- A decorator takes a function or class and returns a wrapped or modified version.
- Common uses include logging, caching, validation, registration, and access control.
- `@name` syntax is just readable transformation syntax.

### 17. What is the difference between an iterator and an iterable?

A strong answer should cover:

- An iterable can return an iterator.
- An iterator implements `__next__()` and returns successive values until exhaustion.
- Many interview bugs come from mixing the concepts.

### 18. What is a generator?

A strong answer should cover:

- It is a concise way to create iterators using `yield`.
- Generators are lazy and can reduce memory use.
- They are useful for streaming, pipelines, and large datasets.

### 19. When should you avoid a list comprehension?

A strong answer should cover:

- When the logic becomes hard to read.
- When side effects are the real goal.
- When a normal loop expresses the intent more clearly.

### 20. What are lambdas good for, and what are they bad for?

A strong answer should cover:

- They are good for short anonymous behavior, such as sort keys.
- They should remain simple.
- Complex logic belongs in named functions.

## 4. OOP and Data Modeling

### 21. What is the purpose of `__init__`?

A strong answer should cover:

- It initializes an instance after creation.
- It should establish valid object state.
- It is not the same as object allocation itself.

### 22. What is `self`?

A strong answer should cover:

- It is the instance passed explicitly to instance methods by convention.
- It is not a keyword, but the convention is universal.

### 23. What is the difference between instance attributes and class attributes?

A strong answer should cover:

- Instance attributes belong to each object.
- Class attributes are shared at the class level unless shadowed.
- Mutable class attributes can cause bugs if used carelessly.

### 24. What are `@classmethod` and `@staticmethod`?

A strong answer should cover:

- `@classmethod` receives the class as `cls`.
- It is often used for alternate constructors or class-level operations.
- `@staticmethod` is a namespaced function inside the class with no automatic `self` or `cls`.

### 25. What is a property?

A strong answer should cover:

- A property provides attribute-style access with getter/setter logic.
- It helps preserve API simplicity while adding validation or computed behavior.

### 26. What is a dataclass, and when is it useful?

A strong answer should cover:

- It reduces boilerplate for data-focused classes.
- It can generate `__init__`, `__repr__`, equality, and more.
- It is good for config objects, records, protocol messages, and test results.

### 27. What are dunder methods?

A strong answer should cover:

- They are special methods that integrate with Python syntax and protocols.
- Examples include `__repr__`, `__str__`, `__len__`, `__iter__`, and `__eq__`.

### 28. What is multiple inheritance, and why should you be careful?

A strong answer should cover:

- Python supports it.
- It can be useful for mixins.
- It can also create complexity around method resolution order and initialization.

## 5. Exceptions, Context Managers, and Resource Handling

### 29. Why is exception handling important?

A strong answer should cover:

- It makes failure paths explicit.
- It separates error handling from normal flow.
- Good exception handling improves robustness and diagnosability.

### 30. What makes bad exception handling?

A strong answer should cover:

- Bare `except:` with no good reason.
- Swallowing errors silently.
- Catching exceptions you cannot meaningfully handle.
- Losing useful context in logs or rethrows.

### 31. What is a context manager?

A strong answer should cover:

- It manages setup and cleanup around a block of code.
- The `with` statement guarantees cleanup even if exceptions occur.
- Common examples are files, locks, and temporary resources.

### 32. What are `__enter__` and `__exit__`?

A strong answer should cover:

- They define the context manager protocol.
- `__enter__` runs on entry.
- `__exit__` runs on exit and can handle exception information.

### 33. Why prefer `with open(...)` over manual open/close?

A strong answer should cover:

- It guarantees cleanup.
- It reduces resource leaks.
- It makes intent clearer.

## 6. Modules, Packaging, and Environment Management

### 34. What is a module, and what is a package?

A strong answer should cover:

- A module is a Python file.
- A package is a directory structure that organizes modules.
- Imports let code be split into reusable units.

### 35. What is a virtual environment, and why is it important?

A strong answer should cover:

- It isolates dependencies for a project.
- It reduces version conflicts.
- It improves reproducibility across systems.

### 36. What is the difference between `requirements.txt` and `pyproject.toml` in practice?

A strong answer should cover:

- `requirements.txt` is often used for pinned install lists.
- `pyproject.toml` is the modern project metadata and build configuration file for many tools.
- Teams may use one or both depending on workflow.

### 37. Why use `if __name__ == "__main__":`?

A strong answer should cover:

- It separates importable module behavior from direct script execution.
- It improves reuse and testability.

## 7. Iteration, Collections, and Built-in Tools

### 38. When would you use `enumerate`, `zip`, and `sorted`?

A strong answer should cover:

- `enumerate` gives index-value pairs cleanly.
- `zip` combines iterables positionally.
- `sorted` returns a new sorted list and supports `key` and `reverse`.

### 39. What is the difference between `sort()` and `sorted()`?

A strong answer should cover:

- `list.sort()` sorts in place and returns `None`.
- `sorted()` returns a new sorted list from any iterable.

### 40. What are common dictionary interview topics?

A strong answer should cover:

- Fast average lookup.
- Key hashability and immutability expectations.
- Typical uses for counting, grouping, memoization, and indexing.

### 41. When are sets useful?

A strong answer should cover:

- Membership tests.
- Removing duplicates.
- Set operations like union, intersection, and difference.

## 8. Concurrency and Parallelism

### 42. What is the GIL?

A strong answer should cover:

- In CPython, only one thread executes Python bytecode at a time per process.
- This limits CPU-bound multithreaded scaling in CPython.
- Threads still work well for I/O-bound tasks.

### 43. What is the difference between `threading`, `multiprocessing`, and `asyncio`?

A strong answer should cover:

- `threading` is useful for I/O-bound concurrency and shared-memory coordination.
- `multiprocessing` uses separate processes and helps with CPU-bound parallelism.
- `asyncio` is cooperative concurrency for async I/O workloads.

### 44. When is `asyncio` a good fit?

A strong answer should cover:

- When handling many I/O-bound tasks concurrently.
- When the libraries involved support async usage.
- It is less useful for pure CPU-bound work without offloading.

### 45. What is a race condition in Python?

A strong answer should cover:

- It is still possible despite the GIL.
- Shared mutable state accessed unsafely can produce inconsistent behavior.
- The GIL is not a substitute for synchronization design.

## 9. Memory, Performance, and Internals

### 46. How does Python manage memory?

A strong answer should cover:

- CPython primarily uses reference counting.
- It also has cyclic garbage collection.
- Cleanup timing can differ across Python implementations.

### 47. What are common Python performance mistakes?

A strong answer should cover:

- Wrong data structure choice.
- Repeated expensive operations in loops.
- Unnecessary conversions.
- Loading huge data eagerly.
- Ignoring algorithmic complexity.
- Optimizing without profiling.

### 48. How would you improve a slow Python program?

A strong answer should cover:

- Measure first with profiling.
- Improve algorithmic complexity.
- Choose better data structures.
- Reduce repeated work and allocation churn.
- Move hot paths to more efficient libraries or implementations if justified.

### 49. Why does big-O still matter in Python?

A strong answer should cover:

- Interpreter overhead does not eliminate algorithmic cost.
- A bad algorithm can dominate performance regardless of language convenience.

### 50. What is memoization?

A strong answer should cover:

- Caching function results for repeated inputs.
- It can greatly improve repeated expensive pure computations.
- It uses extra memory and should be applied deliberately.

## 10. Testing, Logging, and Practical Engineering

### 51. What should you test first in a Python module?

A strong answer should cover:

- Public behavior.
- Edge cases and invalid inputs.
- Error paths.
- Deterministic logic such as parsing, transformation, and validation.

### 52. Why is `pytest` popular?

A strong answer should cover:

- Simple syntax.
- Strong fixture system.
- Good parameterization and plugin ecosystem.
- Readable test failures.

### 53. What makes logging more useful than printing?

A strong answer should cover:

- Levels, formatting, timestamps, and destinations.
- Better control in production and debugging.
- Cleaner separation between diagnostics and normal output.

### 54. How would you structure a medium-sized Python project?

A strong answer should cover:

- Separate modules by responsibility.
- Keep business logic away from CLI or framework glue.
- Add tests, configuration boundaries, and dependency management.
- Prefer clarity over clever nesting.

### 55. What would you look for in a Python code review?

A strong answer should cover:

- Readability.
- Correct handling of text vs bytes.
- Clear error handling.
- Good resource management.
- Sensible data structures.
- Test coverage for realistic scenarios.

## 11. Practical System and Tooling Questions

### 56. How do you safely run external commands from Python?

A strong answer should cover:

- Use `subprocess` carefully.
- Prefer argument lists over shell strings when possible.
- Handle timeouts, exit codes, stdout, and stderr explicitly.
- Avoid shell injection risks.

### 57. What are common file I/O interview topics in Python?

A strong answer should cover:

- Text vs binary mode.
- Context managers.
- Iterating line by line for large files.
- Encoding assumptions.
- Error handling.

### 58. How would you parse structured data safely?

A strong answer should cover:

- Validate assumptions.
- Separate parsing from business logic.
- Handle malformed input explicitly.
- Add tests for boundary and failure cases.

## 12. Common Live Coding and Follow-Up Prompts

Be ready for these:

- Count character or word frequencies.
- Group anagrams.
- Merge intervals.
- Find duplicates efficiently.
- Implement an iterator or generator.
- Parse log lines into structured records.
- Design a small class with validation.
- Explain shallow vs deep copy with a nested example.
- Compare threading and asyncio for a given scenario.
- Write tests for a parser or transformation function.
