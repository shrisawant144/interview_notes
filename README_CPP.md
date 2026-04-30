# Embedded C++ Recall Roadmap

This guide is the C++ version of your hardware-oriented recall plan.

Target context:

- Bare-metal firmware on an STM32 Nucleo board
- System-level and host-side work on Linux

The goal is not "learn all of modern C++".
The goal is:

- Use C++ where it gives safer and cleaner firmware than C
- Keep generated code predictable
- Avoid desktop-style abstractions that hide cost
- Stay comfortable moving between bare-metal firmware and Linux-side C++

For an embedded developer, good C++ is still hardware-aware C++.

## 1. Where C++ Actually Helps in Embedded

C++ is valuable in embedded when it gives you:

- Better type safety than C
- Better encapsulation for drivers and modules
- Safer initialization
- Zero-cost abstractions
- Compile-time computation with `constexpr`
- Reusable fixed-size containers without heap usage
- RAII for scope-based cleanup, locks, and interrupt guards

C++ is not helpful when it brings:

- Hidden allocation
- Hidden exceptions
- Unclear object lifetime
- Large code size growth
- Hard-to-debug template complexity for no real gain

## 2. What C++ We Actually Use in Embedded

### Use heavily

- `<cstdint>` fixed-width types
- `class` and `struct`
- `enum class`
- Constructors for valid initialization
- `constexpr`
- `static constexpr`
- `template` for small reusable patterns
- `namespace`
- References
- `using`
- `std::array`
- `std::byte`
- `std::span` when your toolchain supports it cleanly
- `std::bitset`
- `std::string_view` when lifetime is obvious
- `std::optional` when the cost is understood
- `static_assert`
- RAII for scoped guards
- `= delete` and `= default`

### Use carefully

- `std::vector`
- `std::string`
- `std::function`
- `std::variant`
- Virtual functions
- Inheritance-heavy designs
- Move semantics in low-level register-facing code
- Lambdas that capture too much state
- Exceptions
- RTTI

### Avoid by default on bare metal

- Heap-driven designs
- Unbounded dynamic polymorphism
- `iostream`
- Exceptions in tiny firmware
- Large generic frameworks
- Clever templates that nobody can debug on the team

### Know very deeply

- Object lifetime
- Copy vs move behavior
- Initialization order
- Static initialization
- Layout and alignment
- ABI and C interoperability
- Template instantiation and code bloat
- When RAII is perfect and when it is dangerous
- What code the compiler actually emits

## 3. Toolchain and Runtime Reality

This is one of the most important embedded C++ topics, because good language knowledge is not enough if you do not understand what runtime support actually exists.

### Must know

- Freestanding vs hosted environments
- Which C++ standard your toolchain really supports
- Which standard library parts are available and practical
- What startup code does before `main`
- Whether global constructors are enabled and how they run
- Whether exceptions are enabled
- Whether RTTI is enabled
- Whether heap allocation is allowed by project policy
- Whether `new` or `delete` are redirected, banned, or custom
- How much code size each abstraction adds

### Toolchain topics you should not miss

- GCC or Clang version for your target
- `libstdc++` or other standard library support level
- `newlib` vs `newlib-nano`
- `nano.specs` and `nosys.specs`
- `-ffreestanding`
- `-fno-exceptions`
- `-fno-rtti`
- LTO and its effects
- Linker map inspection
- Symbol size inspection with `nm` or `objdump`
- Whether C++20 library pieces like `std::span` are fully usable on your exact toolchain

### Practical rule

Before adopting a C++ feature in firmware, answer these questions:

- What code does it generate?
- Does it allocate?
- Does it depend on exceptions or RTTI?
- Can the whole team debug it?
- Can it be tested on host?

If the answer depends on a fragile library or compiler version detail, document that policy before it spreads through the codebase.

## 4. Embedded C++ Mindset vs Application C++ Mindset

### Application-oriented C++

- Focuses on feature velocity and abstraction
- Often assumes heap, OS services, and exceptions
- Often tolerates larger binaries and more dynamic behavior

### Embedded-oriented C++

- Focuses on memory control, timing, and generated code shape
- Prefers compile-time decisions over runtime machinery
- Prefers fixed-size objects over heap growth
- Uses abstraction only when its cost is visible and justified
- Treats constructors, destructors, and templates as tools, not magic

## 5. What You Should Relearn First

Learn in this order.

### Phase 1: Safe C++ subset for firmware

- `class` vs `struct`
- Constructors and member initialization
- `enum class`
- References
- `const`
- `static`
- `constexpr`
- `static_assert`
- `namespace`
- Deleted copy or assignment where needed

### Phase 2: Cost-aware abstractions

- Small templates
- Non-type template parameters
- Fixed-capacity containers
- RAII guards
- `std::array`, `std::span`, `std::bitset`
- Compile-time configuration

### Phase 3: Firmware-facing design

- Register wrappers
- Peripheral classes
- State machines
- ISR-safe interfaces
- No-heap policies
- Explicit ownership

### Phase 4: Linux and systems C++

- RAII around file descriptors
- Thread-safe queues
- `std::thread`, `std::mutex`, `std::condition_variable`
- C++ wrappers over POSIX APIs
- Parser and tooling code shared with firmware

## 6. Bare-Metal: What Changes in C++?

On bare metal, C++ is still close to the machine.

### Must know well

- Startup and static initialization costs
- Which constructors run before `main`
- How to keep objects out of hidden dynamic initialization paths
- How to write register wrappers with zero runtime overhead
- How to avoid exceptions, RTTI, and unnecessary virtual dispatch
- How to inspect map file and disassembly when using templates

### Good uses of C++ on bare metal

- Type-safe pin or peripheral identifiers
- Fixed-size ring buffers
- Scoped interrupt disable guards
- Compile-time register masks
- Small driver classes
- Table-driven state machines

### Bad uses of C++ on bare metal

- Deep inheritance for drivers
- Heap-backed containers without policy
- Virtual everything
- `std::function` on hot paths without measuring cost
- Fancy metaprogramming that blocks debugging

## 7. Do Data Structures Matter in Embedded C++?

Yes, and C++ gives you better tools for them than C if you stay disciplined.

### Very important

- `std::array`
- `std::span`
- Ring buffer template
- Fixed-size queue
- State machine representation
- Bitmap and flags
- Lookup table
- Fixed-block pool

### Useful when the policy is clear

- `std::optional`
- `std::variant`
- `std::bitset`
- `std::tuple`

### Use only with control

- `std::vector`
- `std::string`
- `std::map`
- `std::unordered_map`

For embedded C++, fixed-capacity designs matter much more than container variety.

## 8. Project Policy You Must Define

If you want embedded C++ to stay healthy in a team, define the policy before the codebase grows.

### Firmware policy checklist

- C++ standard version: `c++17`, `c++20`, or project-specific
- Exceptions: on or off
- RTTI: on or off
- Heap allocation: allowed, banned, or restricted
- Virtual functions: allowed where and why
- Global objects with constructors: allowed or restricted
- Standard library subset: what is approved
- ISR coding rules: what is allowed inside ISR-visible code
- Logging and assertion policy
- Error-handling strategy
- Unit-test strategy on host
- Static-analysis or coding-standard strategy

### C and CMSIS interoperability topics

- `extern "C"` for ISR names and C APIs
- C headers included in C++ with correct guards
- Opaque handles at boundaries when useful
- C register definitions wrapped in thin C++ layers
- Avoiding name mangling surprises

### Lifetime and memory topics you must not miss

- Initialization order across translation units
- Static local initialization cost
- Placement `new` and when it is appropriate
- Custom allocators or fixed-block pools
- Avoiding ownership confusion in driver objects
- Avoiding temporaries in hot paths

## 9. Smart Recall Plan

### Week 1: Core firmware-safe C++

- Constructors
- Member initialization
- `enum class`
- `constexpr`
- `static_assert`
- `std::array`

### Week 2: Zero-cost abstractions

- Small templates
- `std::span`
- RAII guards
- Compile-time masks and configuration

### Week 3: Hardware-facing classes

- GPIO wrapper
- UART wrapper
- Register field helpers
- Fixed-size buffer classes

### Week 4: ISR and concurrency design

- Ring buffer template
- Main-loop and ISR interface
- Critical section guard
- Event queue

### Week 5: Linux-side C++

- File descriptor wrapper
- Serial parser
- Thread-safe queues
- Shared modules between target and host

### Week 6: Integration

- One bridge project
- Map file inspection
- Code size comparison
- Disassembly inspection on one hot path

## 10. Practice Rules for Embedded C++

- Prefer fixed-size storage.
- Make ownership obvious.
- Keep constructors cheap and deterministic.
- Avoid hidden work in destructors used in critical paths.
- Keep virtual dispatch out of hot or tiny low-level code unless justified.
- Treat template use as a code-generation tool, not a style badge.
- Use `constexpr` when it removes runtime work.
- Check map file and assembly when abstraction level rises.
- Keep C interoperability easy for low-level boundaries.
- If a C solution is clearer and safer, use C style inside C++.

Suggested bare-metal build preferences when appropriate:

```sh
-std=c++20 -Wall -Wextra -Wshadow -Wconversion -Wsign-conversion -Werror
```

Often disabled for tiny targets:

```sh
-fno-exceptions -fno-rtti
```

Good host-side verification habits:

```sh
-fsanitize=address,undefined
```

## 11. Coding Challenges

Do these in order. Prefer no dynamic allocation unless explicitly required.

### Level 1: Core embedded C++ subset

1. Write a `StrongPinId` type using `enum class` instead of raw integers.
2. Replace a macro constant with `static constexpr`.
3. Write a `BitMask` helper using `constexpr` functions.
4. Create a `RegisterField` helper that can insert and extract a field value.
5. Write a small `Status` type that prevents invalid states.
6. Build a `FixedBuffer<N>` with size tracking and bounds checks.
7. Add `= delete` to prevent copying a hardware-owner object.
8. Use `static_assert` to verify structure size and layout assumptions.
9. Build a small `Span`-based parser over a byte buffer.
10. Compare generated code for a macro-based register write and a `constexpr` helper.

### Level 2: Abstractions with visible cost

11. Write a scoped interrupt guard using RAII.
12. Implement a `RingBuffer<T, N>` with no heap use.
13. Build a fixed-size event queue class.
14. Write a `GpioPin` class with `set`, `clear`, `toggle`, and `read`.
15. Build a `UartTx` class with polling transmit.
16. Add a non-blocking `try_read()` style API for UART RX.
17. Write a small `StateMachine` table using `enum class` states and events.
18. Create a compile-time lookup table with `constexpr`.
19. Write a fixed-size moving average filter template.
20. Create a `ScopedFlag` or health guard that updates status at scope exit.

### Level 3: Bare-metal firmware design

21. Wrap a timer peripheral in a class and generate a 1 ms tick.
22. Implement a PWM driver class with bounded duty-cycle updates.
23. Write an ADC wrapper class that returns averaged samples.
24. Build an SPI transfer class using `std::span`.
25. Build an I2C register interface using strongly typed register ids.
26. Add a watchdog service class with health-check gating.
27. Store configuration data in a typed struct with version and CRC.
28. Build a packet encoder and decoder using fixed-size buffers.
29. Write a fault record object for postmortem diagnostics.
30. Port one driver so the same high-level API works on fake host registers.

### Level 4: Linux and host-side C++

31. Write an RAII wrapper for a file descriptor.
32. Build a serial-port class over `termios`.
33. Parse board packets into typed C++ objects.
34. Implement a thread-safe queue using `std::mutex` and `std::condition_variable`.
35. Build a logger thread that writes structured messages to disk.
36. Compare blocking vs non-blocking serial reads.
37. Share one parser module between firmware and Linux host build.
38. Write host-side tests for noise, partial packet, bad CRC, and timeout handling.
39. Bridge a CMSIS-style C ISR entry point to a C++ class-owned handler using `extern "C"`.
40. Compare code size for a virtual driver interface and a template-based policy interface.
41. Demonstrate a static initialization order hazard and then redesign to avoid it.
42. Build a no-heap object pool using placement `new` into preallocated storage.
43. Add host-side sanitizer builds and use them on one shared parser or queue module.
44. Create a small `Result` or status-return type instead of relying on exceptions.
45. Build a compile-time pin configuration table and validate it with `static_assert`.
46. Wrap a C peripheral driver with a thin C++ façade and compare generated code.
47. Write a lock-free single-producer single-consumer queue only if you can explain its memory-order assumptions.
48. Build a tiny boot diagnostics packet type shared by board and host.

## 12. Setup-Specific Coding Statements

This section matches your setup:

- STM32 Nucleo for bare-metal C++
- Linux laptop for system-level C++

### A. Nucleo Bare-Metal C++ Statements

1. LED blink with a `GpioPin` class
Statement: Write a tiny `GpioPin` abstraction that configures the onboard LED pin and blinks it forever.
Rules: No HAL. Constructor must not hide expensive work unexpectedly.
What you learn: type-safe hardware wrappers.

2. SysTick-based delay service
Statement: Create a `SystemClock` or `TickTimer` module that maintains a millisecond tick.
Rules: Shared tick counter access must be explicit and simple.
What you learn: ISR-safe shared state and timebase design.

3. Button debounce module
Statement: Build a small debouncer class and use it to toggle the LED once per valid press.
Rules: Keep the sampling policy obvious.
What you learn: stateful object design for hardware inputs.

4. UART TX class
Statement: Build a polling UART transmitter class with `write_byte` and `write_span`.
Rules: No heap, no `iostream`.
What you learn: low-level I/O in idiomatic embedded C++.

5. UART RX ring buffer
Statement: Create a `RingBuffer<uint8_t, N>` and feed it from a receive ISR.
Rules: ISR only stores data. Parsing stays outside the ISR.
What you learn: template containers with deterministic behavior.

6. Command console
Statement: Build a command handler using `enum class` for command ids and fixed-size buffers.
Rules: Reject malformed commands cleanly.
What you learn: strongly typed protocol handling.

7. Timer and PWM wrapper
Statement: Wrap a timer channel and fade an LED using bounded duty updates.
Rules: Generated code must remain simple enough to inspect.
What you learn: hardware abstraction without cost explosion.

8. ADC sampler class
Statement: Implement averaged ADC sampling and send results over UART.
Rules: Avoid floating point unless there is a clear reason.
What you learn: typed conversion and fixed-size data handling.

9. SPI or I2C device driver class
Statement: Write a small sensor-style driver using typed register ids.
Rules: Keep transport and device logic separate.
What you learn: class boundaries that map well to hardware.

10. Scoped interrupt guard
Statement: Use RAII to protect a small critical section around shared queue access.
Rules: Keep the scope tight and obvious.
What you learn: one of the best real uses of RAII in firmware.

11. Watchdog-aware app supervisor
Statement: Build a health-report mechanism where modules must report alive status before watchdog refresh.
Rules: No hidden global magic.
What you learn: robust system-level firmware structure.

12. Portable driver layer
Statement: Compile one driver class against both Nucleo registers and fake Linux-host registers.
Rules: Hardware-specific details stay in a thin backend layer.
What you learn: portable embedded C++ design.

### B. Linux System-Level C++ Statements

1. Serial terminal in C++
Statement: Build a small tool that opens the Nucleo serial port and prints received frames.
Rules: Use `termios` with an RAII wrapper.
What you learn: C++ around POSIX APIs.

2. Packet parser library
Statement: Create a reusable packet parser with typed packet structs.
Rules: Must build for both host and firmware.
What you learn: shared modules across environments.

3. Command CLI
Statement: Build a CLI that sends typed commands to the board.
Rules: No dynamic parsing framework needed.
What you learn: lightweight tooling patterns.

4. Logger daemon
Statement: Create a process that timestamps and stores board telemetry to files.
Rules: Handle reconnect and partial reads.
What you learn: operational robustness.

5. Threaded pipeline
Statement: Separate read, parse, and log into different threads.
Rules: Use a bounded queue between stages.
What you learn: concurrency with controlled memory use.

6. Host-side simulation
Statement: Run packet parsing and scheduler-like logic on Linux using fake time.
Rules: Do not duplicate the core logic.
What you learn: testability and design reuse.

7. Config manager
Statement: Store tool configuration with explicit defaults and safe load or save behavior.
Rules: Keep failure paths observable.
What you learn: systems-style robustness in utility code.

8. Test harness
Statement: Write host tests for parser, queue, timeout, and reconnect paths.
Rules: Tests must not require board hardware for core logic.
What you learn: confidence-building around shared code.

### C. Bridge Projects

1. Shared protocol library
Statement: Use one packet encoder or decoder library in both firmware and Linux C++.

2. Shared ring buffer validation
Statement: Use the same fixed-size ring buffer in firmware UART RX and host-side tests.

3. Telemetry viewer
Statement: Board sends structured packets and Linux C++ app logs and summarizes them.

4. Boot report chain
Statement: Firmware emits boot diagnostics and the host tool stores boot history.

## 13. What "Good Enough" Looks Like

You are in a strong place if you can:

- Write small driver classes without hiding hardware behavior
- Use `constexpr` and templates to remove runtime overhead
- Use RAII where it truly improves safety
- Keep heap use controlled or absent in firmware paths
- Share parser or protocol code between board and host
- Inspect map file and disassembly when abstractions get heavier
- Explain why one C++ abstraction is worth its cost and another is not

## 14. Must-Not-Miss Checklist

If you skip these, the C++ refresh is incomplete:

- `extern "C"` and C interoperability
- Global constructor behavior before `main`
- Static initialization order risks
- Heap policy and allocation audit
- Exception and RTTI policy
- Map file and disassembly review
- Host-side unit tests for shared logic
- Sanitizers on Linux-host builds
- Clear team rules for templates and the standard library subset
- ISR-safe coding rules
- Code-size comparison when abstraction level increases
- Error-handling strategy that does not rely on desktop assumptions

## 15. Final Advice

For embedded work, C++ should make firmware safer and cleaner, not more mysterious.

Use C++ to get:

- Better types
- Better interfaces
- Better compile-time checking
- Better reuse

Do not use C++ to hide:

- Allocation
- Timing cost
- Lifetime
- Hardware behavior

If a teammate can read the disassembly, map file, and class design and still understand what is happening, you are using C++ well.
