# Embedded C Recall Roadmap

This README is a hardware-oriented refresher for an embedded developer who already knows C, but wants to recall it in a smarter way.

Companion guides:

- `C++`: see `README_CPP.md`
- `Python`: see `README_PYTHON.md`

The main idea is simple:

- Application-oriented C focuses on features and general software structure.
- Embedded-oriented C focuses on hardware, memory layout, timing, registers, interrupts, determinism, and debug visibility.

In embedded work, "good C" is not only code that compiles and works. It is code that is predictable, resource-aware, safe around hardware, and easy to inspect in a debugger, map file, or disassembly.

## 1. What C We Actually Use in Embedded

### Use heavily

- Fixed-width integers: `uint8_t`, `uint16_t`, `uint32_t`, `int32_t`
- Bitwise operations: `&`, `|`, `^`, `~`, `<<`, `>>`
- Pointers and arrays
- `struct`, `union`, `enum`, `typedef`
- `const`, `volatile`, `static`, `inline`
- Macros for registers, masks, and compile-time constants
- Function pointers for callbacks, driver tables, and ISR-related abstractions
- Fixed-size buffers
- `sizeof`, `_Static_assert`, `offsetof`
- Simple memory functions: `memcpy`, `memset`, `memcmp`

### Use carefully

- Bitfields
Reason: layout and behavior can be compiler-dependent.

- Dynamic allocation: `malloc`, `free`
Reason: fragmentation, failure paths, non-determinism.

- Recursion
Reason: stack growth is harder to control.

- Floating point
Reason: cost, latency, code size, FPU availability.

- Standard library features that assume a full runtime
Reason: some targets do not provide full libc support.

### Know very deeply

- Integer promotions and signed/unsigned conversions
- Alignment and padding
- Storage duration and linkage
- Header hygiene and translation units
- Undefined behavior
- Stack vs data vs bss vs heap
- Compiler optimization side effects
- How `volatile` helps, and where it does not help

## 2. Embedded C Mindset vs Application C Mindset

### Application-oriented thinking

- Inputs come from files, sockets, databases, or UI
- Memory is usually abundant
- OS services hide a lot of complexity
- Timing is often flexible
- Failures are often recoverable at software level

### Hardware-oriented thinking

- Inputs come from registers, pins, peripherals, DMA, interrupts
- Memory is limited and layout matters
- Boot order matters
- Timing and determinism matter
- Concurrency may happen between main code, ISRs, DMA, and tasks
- A single bad pointer can crash the whole system
- Debugging often uses scope, logic analyzer, JTAG, trace, and map file

## 3. What You Should Relearn First

Learn in this order so the refresh stays practical.

### Phase 1: Core C that directly affects hardware

- Integer types and width guarantees
- Bit masking and field extraction
- Pointers and pointer arithmetic
- Arrays vs pointers
- `struct` layout, padding, alignment
- `const`, `volatile`, `static`
- `enum` and state modeling
- Macros vs `static inline`
- `sizeof`, `offsetof`, `_Static_assert`
- Signed/unsigned bugs

### Phase 2: Hardware-facing C

- Memory-mapped I/O
- Register access patterns
- Read-modify-write hazards
- Polling
- Busy-wait delays
- Endianness
- Peripheral register maps from datasheets
- Interrupt flags and status registers

### Phase 3: Build and memory model

- Preprocessing
- Compilation units
- Linking
- Startup code
- Linker script basics
- Vector table
- `.text`, `.rodata`, `.data`, `.bss`, stack, heap
- Map file reading
- Looking at generated assembly

### Phase 4: Bare-metal runtime behavior

- Reset flow
- Clock initialization
- GPIO
- Timers
- UART
- SPI
- I2C
- ADC/PWM
- Interrupt service routines
- Watchdog
- Fault handling
- Low-power modes

### Phase 5: Concurrency in embedded

- Main loop plus ISR interaction
- Critical sections
- Atomicity
- Volatile flags
- Producer-consumer patterns
- Ring buffers
- DMA completion handling
- RTOS concepts if applicable

### Phase 6: OS-based embedded work

For embedded Linux or RTOS environments, add:

- File descriptors
- `open`, `read`, `write`, `ioctl`, `mmap`
- POSIX threads and synchronization
- IPC basics
- Device drivers and device tree at a working level
- Userspace-hardware boundary
- Scheduling, latency, and blocking behavior

## 4. Bare-Metal: What Changes?

If the scenario is bare metal, the priority becomes even more hardware-oriented.

### Must know well

- Reset handler and startup sequence
- Vector table and interrupt entry points
- Stack initialization
- Data and bss initialization
- Linker script basics
- Register-level peripheral control
- Polling vs interrupt-driven design
- Timing without OS help
- Watchdog strategy
- Fault recovery or safe shutdown path
- Flash programming basics
- Clock tree basics

### Must practice often

- Bit manipulation
- Reading datasheets
- Writing tiny drivers
- Sharing data safely between ISR and main loop
- Measuring timing with hardware tools
- Estimating stack and RAM use
- Debugging "nothing happens" startup bugs

### Must avoid by default

- Unbounded dynamic allocation
- Hidden blocking behavior
- Long ISRs
- Complex logic inside interrupt handlers
- Blind register writes without understanding reset values and side effects

## 5. Have We Covered All Important Things?

Almost all of the core foundation is covered by:

- C language behavior that affects hardware
- Memory layout
- Register access
- Interrupts
- Bare-metal bring-up
- RTOS/Linux additions
- Practical data structures

To go deeper, do not skip these topics:

- Linker scripts
- Startup files
- Map files
- Disassembly reading
- Compiler warnings and optimization behavior
- Static analysis
- MISRA or CERT-style defensive rules
- Unit tests on host
- Hardware-in-loop testing
- Fault injection and error handling
- Bootloader/update flow
- Power modes and wakeup behavior
- Cache and MMU effects on larger systems

If you know the theory but cannot do bring-up from reset, write a UART driver, debug an interrupt issue, and explain the memory map, then the refresh is not complete yet.

## 6. Do Data Structures Matter in Embedded C?

Yes, but not in the same way they matter in interview-style programming.

You do not need every academic data structure equally. You need the ones that solve real embedded problems with predictable cost.

### Very important

- Ring buffer
Used for UART RX/TX, logging, streaming data.

- Queue
Used for events, task handoff, message passing.

- Stack
Used for parsers, command handling, explicit state tracking.

- State machine
Used everywhere: protocol handling, UI, motor control, bring-up, power sequencing.

- Lookup table
Used for calibration, conversion, fixed-point approximation.

- Bitmap/bitset
Used for flags, resource tracking, status maps.

- Fixed-size memory pool
Used when dynamic behavior is needed without general heap use.

### Sometimes useful

- Linked list
Useful in kernels, RTOS internals, buffer lists, scheduler internals.

- Priority queue
Useful for timers, schedulers, event ordering.

- Tree/hash table
Useful more in Linux, protocol stacks, config systems, or complex firmware.

### Less important than people think

- Fancy recursive tree problems
- Interview-style graph algorithms
- Generic object-heavy abstractions

For embedded C, mastering 6 to 8 practical structures is more valuable than memorizing 20 theoretical ones.

## 7. Smart Recall Plan

If you already learned all this before, recall it in layers instead of rereading entire books.

### Week 1: C semantics refresher

- Integer types
- Bitwise operations
- Signed/unsigned issues
- Arrays and pointers
- `struct`, `union`, alignment, padding
- `const`, `volatile`, `static`

### Week 2: Hardware mapping

- Register macros
- Memory-mapped I/O
- Datasheet reading
- GPIO and timer exercises
- Read-modify-write patterns

### Week 3: Bring-up basics

- Startup flow
- Vector table
- Linker script overview
- Interrupts
- UART and timer driver work

### Week 4: Concurrency and robustness

- ISR/main interaction
- Ring buffers
- Critical sections
- Fault logging
- Watchdog strategy

### Week 5: Peripherals and protocols

- SPI
- I2C
- ADC
- PWM
- Simple framed protocol with CRC

### Week 6: OS-based embedded refresh

- POSIX C
- Threads
- `mmap`
- Driver interaction
- Linux userspace tools

### Best recall method

- Read a small concept
- Write a small exercise immediately
- Compile with strict warnings
- Inspect the assembly for key exercises
- Test logic on host first
- Then connect it to real or simulated hardware

## 8. Practice Rules for Embedded C

- Prefer fixed-size buffers unless there is a strong reason not to.
- Make memory ownership obvious.
- Keep ISRs short.
- Push work out of ISRs into main loop or tasks.
- Document units: ticks, us, ms, Hz, bytes.
- Make timeout behavior explicit.
- Validate assumptions with `_Static_assert`.
- Build with warnings enabled.
- Read the map file for non-trivial projects.
- Do not treat `volatile` as a synchronization solution for everything.

Suggested host-side warning profile:

```sh
-std=c11 -Wall -Wextra -Wshadow -Wconversion -Wsign-conversion -Werror
```

Useful when testing on host:

```sh
-fsanitize=address,undefined
```

## 9. Coding Challenges

Do these in order. Prefer no dynamic allocation unless the challenge explicitly asks for it.

### Level 1: Bits, bytes, and integer control

1. Write `set_bit`, `clear_bit`, `toggle_bit`, and `read_bit` helpers for a `uint32_t`.
2. Write macros or inline functions to insert and extract a bitfield from a register value.
3. Write a function that packs 4 one-byte flags into a single `uint32_t`.
4. Write a function that serializes a `uint16_t` and `uint32_t` to little-endian byte arrays.
5. Write a function that parses little-endian bytes back into integers.
6. Write a saturating add for `uint16_t`.
7. Write a fixed-point temperature conversion function without using floating point.
8. Write a checksum and a CRC-16 function for a byte stream.
9. Write tests that expose signed/unsigned comparison bugs.
10. Use `_Static_assert` to verify integer widths and assumptions.

### Level 2: Pointers, memory, and layout

11. Write your own bounded buffer copy function with clear error handling.
12. Compare manual byte parsing against `struct` casting and explain why manual parsing is safer for protocols.
13. Create a `struct` and inspect its size and member offsets; then reorder fields to reduce padding.
14. Write a `container_of` style macro and demonstrate it with an intrusive node.
15. Build a fixed-size string formatter for a small command response buffer.
16. Write a function that safely walks a buffer using pointer arithmetic and bounds checks.
17. Create a packed protocol header representation and explain where packing is risky.
18. Write unit tests for alignment and buffer boundary edge cases.

### Level 3: Register-oriented C

19. Create fake memory-mapped registers using a struct and write GPIO set/clear functions.
20. Write a register mask helper for setting a field without disturbing other bits.
21. Implement a read-modify-write helper and list cases where it is unsafe.
22. Model a peripheral status register and write polling code with timeout handling.
23. Write code that waits for a bit to become set, then clears it correctly.
24. Build a minimal register abstraction using `static inline` instead of macros where possible.
25. Write a driver stub that uses `volatile` register access and explain each use of `volatile`.
26. Create a fake peripheral block and test register code on host without real hardware.

### Level 4: Basic bare-metal drivers

27. Write a GPIO driver for output pin init, set, clear, and toggle.
28. Write a GPIO input reader and add simple software debounce logic.
29. Write a polling UART transmit routine.
30. Write a polling UART receive routine with timeout.
31. Write a timer-based delay function and document its accuracy limits.
32. Write a PWM duty-cycle setter with range checking.
33. Write a simple ADC sampling wrapper that averages N samples.
34. Write an SPI transfer function for one byte and then for a buffer.
35. Write I2C register read/write wrappers for a sensor-style interface.

### Level 5: ISR and concurrency challenges

36. Write a ring buffer for UART RX with head/tail indices and wraparound handling.
37. Feed that ring buffer from a simulated ISR and consume data from the main loop.
38. Share a flag between ISR and main loop safely and document why it works.
39. Write a critical-section helper that disables and restores interrupts.
40. Build a simple event queue for ISR-to-main communication.
41. Write a periodic software timer scheduler driven by a tick interrupt.
42. Add watchdog refresh logic that is performed only when the system is healthy.
43. Write fault counters and a sticky error register for postmortem inspection.

### Level 6: Practical data structures for firmware

44. Implement a fixed-size queue using an array.
45. Implement a bitmap allocator for a small pool of resources.
46. Implement a fixed-block memory pool allocator.
47. Write a table-driven finite state machine for a protocol parser.
48. Write a moving average filter using a ring buffer.
49. Write a lookup-table interpolation function for sensor calibration.
50. Implement a small priority queue for software timers or events.

### Level 7: Protocols and robustness

51. Parse a framed UART packet with start byte, length, payload, and CRC.
52. Handle partial packets and corrupted packets without losing stream synchronization.
53. Build a command-line parser over UART for commands like `led on`, `led off`, `status`.
54. Store a configuration structure in flash-like memory with version and CRC checks.
55. Write a boot image header validator that checks magic, version, size, and checksum.
56. Design a fault log record that survives reset and can be printed at boot.

### Level 8: Bare-metal system understanding

57. Sketch the startup sequence from reset to `main`.
58. Write a minimal vector table example and explain each entry.
59. Explain how `.data` gets initialized and `.bss` gets zeroed.
60. Read a linker map file and identify code size, data size, bss size, and stack location.
61. Compare code size with and without optimization for one small driver.
62. Inspect generated assembly for a register write function and explain what the compiler emitted.

### Level 9: RTOS and Linux-related C

63. Implement producer-consumer with a queue, mutex, and condition variable in POSIX threads.
64. Write a Linux userspace program that talks to a device using `open`, `read`, `write`, and `ioctl` style APIs.
65. Write a small `mmap` example that models register access from userspace.
66. Compare blocking I/O vs non-blocking I/O behavior for a UART-like file descriptor.
67. Build a thread-safe circular buffer and measure contention points.
68. Port one bare-metal parser module so it also builds cleanly on Linux host for testing.

### Capstone projects

69. Sensor logger firmware
Requirements: timer-triggered acquisition, ring buffer, UART output, fault handling, watchdog.

70. UART command console
Requirements: interrupt-driven RX, parser, GPIO control commands, status output, timeout handling.

71. Simple bootloader skeleton
Requirements: image header validation, jump decision logic, rollback-safe behavior notes.

72. Mini cooperative scheduler
Requirements: periodic tasks, event flags, no dynamic allocation, timing documentation.

73. Driver portability layer
Requirements: same high-level driver API working with fake host registers and embedded target registers.

74. Embedded Linux bridge app
Requirements: userspace app reading a device, parsing frames, logging data, and exposing errors clearly.

## 10. Setup-Specific Coding Statements

This section lays down concrete coding statements for your setup:

- Bare metal on an STM32 Nucleo board
- System-level C on your Linux laptop

Assumptions:

- You have a generic STM32 Nucleo board
- You can use the onboard LED and button
- You can use the ST-LINK virtual COM port over USB
- You want mostly register-level C, not framework-heavy code

If your exact Nucleo part differs, keep the problem statement the same and only change the register names, clock tree details, and pin mappings from your reference manual and datasheet.

### A. Nucleo Bare-Metal Coding Statements

Do these in order. Avoid HAL where possible for the learning path. If you use CMSIS headers for register definitions, that is fine.

1. LED blink from reset
Statement: Write a program that turns on the required GPIO clock, configures the onboard LED pin as output, and blinks it forever.
Rules: No HAL delay helper. Use either a crude busy loop or a timer counter.
What you learn: clock enable, GPIO mode register, output register, reset-to-main flow.

2. Software delay calibration
Statement: Create `delay_ms()` using a loop, then measure the blink period and estimate how wrong it is.
Rules: Document why compiler optimization changes the delay.
What you learn: optimization effects, timing uncertainty, why timer-based delays are better.

3. SysTick-based delay
Statement: Replace the crude delay with a SysTick-driven millisecond counter.
Rules: `delay_ms()` must timeout based on the counter, not on instruction-count assumptions.
What you learn: core timer, interrupt tick, shared volatile counters.

4. Button input with debounce
Statement: Read the user button and toggle the LED only once per valid press.
Rules: Implement software debounce and explain the chosen debounce time.
What you learn: GPIO input mode, pull-up or pull-down behavior, noisy signals.

5. Polled UART transmit
Statement: Initialize one UART peripheral and print `"boot ok"` repeatedly once per second.
Rules: Use register-level baud setup and TX-ready polling.
What you learn: alternate-function pins, baud-rate register, status polling.

6. Polled UART command parser
Statement: Accept one-character commands over UART such as `l` for LED toggle and `s` for status.
Rules: Handle unknown commands cleanly. Keep the command set intentionally small.
What you learn: serial input, state handling, simple command interfaces.

7. Interrupt-driven UART RX
Statement: Move UART receive to an ISR and store incoming bytes in a ring buffer.
Rules: The ISR only pushes bytes into the buffer. Parsing happens in the main loop.
What you learn: ISR design, ring buffer, main-loop and ISR separation.

8. Timer interrupt heartbeat
Statement: Use a hardware timer interrupt to toggle a heartbeat flag every fixed interval.
Rules: Main loop observes the flag and performs work; do not put heavy logic in the ISR.
What you learn: timer setup, periodic interrupts, event-driven structure.

9. PWM LED dimming
Statement: Configure a timer channel for PWM and fade the LED brightness up and down.
Rules: Duty-cycle update must be bounded and glitch-free.
What you learn: timer prescaler, auto-reload, compare register, PWM basics.

10. ADC single-channel acquisition
Statement: Sample one analog channel periodically and send the raw value over UART.
Rules: Take multiple samples and report min, max, and average.
What you learn: ADC start, end-of-conversion flag, basic signal conditioning.

11. SPI loopback or sensor transaction
Statement: Implement `spi_transfer_byte()` and then `spi_transfer_buffer()`.
Rules: If no SPI device is available, do loopback or validate using a logic analyzer.
What you learn: full-duplex transfer, clock polarity and phase, status flags.

12. I2C register read and write
Statement: Read a register from a simple I2C peripheral or mock the transaction structure if hardware is unavailable.
Rules: Separate `i2c_write_reg()` and `i2c_read_reg()` APIs.
What you learn: start, address, register index, repeated start, error states.

13. Cooperative scheduler
Statement: Build a tiny scheduler using a periodic tick and task flags.
Rules: No dynamic allocation. Tasks must be short and non-blocking.
What you learn: deterministic structure, task decomposition, timing design.

14. Watchdog-protected application
Statement: Refresh the watchdog only if key modules report healthy status.
Rules: Add one intentionally failing condition to verify watchdog reset behavior.
What you learn: health monitoring, fail-safe thinking, recovery paths.

15. Fault capture stub
Statement: Add a fault handler that stores basic diagnostic data in RAM before reset or halt.
Rules: Capture at least a fault code, a small counter, and last known state.
What you learn: postmortem thinking, structured error reporting.

16. Flash-backed configuration block
Statement: Store a configuration struct with magic number, version, payload, and CRC.
Rules: Verify before use. Fall back to defaults on invalid content.
What you learn: persistence, versioning, integrity checks.

17. Bare-metal framed protocol
Statement: Design a UART packet format with start byte, length, command, payload, and CRC.
Rules: Parser must recover after corrupted bytes.
What you learn: stream parsing, synchronization, robustness.

18. Driver portability exercise
Statement: Write one driver interface that can build against real Nucleo registers and against host-side fake registers.
Rules: Keep hardware-specific code behind a thin layer.
What you learn: testability, separation of concerns, portable embedded C design.

### B. Linux System-Level Coding Statements

Use your Linux laptop for host-side logic, tooling, validation, and system-programming practice.

1. Strict-warning build template
Statement: Create a small C project with `Makefile` support and strict warnings.
Rules: Build with `-std=c11 -Wall -Wextra -Wshadow -Wconversion -Wsign-conversion -Werror`.
What you learn: disciplined C build setup.

2. UART logger for the Nucleo board
Statement: Open `/dev/ttyACM0` or the correct TTY and print all incoming bytes with timestamps.
Rules: Configure the port with `termios`.
What you learn: file descriptors, serial configuration, blocking I/O.

3. Host-side packet parser
Statement: Parse the framed UART protocol from the Nucleo into a clean C struct.
Rules: Reject invalid CRC, invalid length, and unknown command ids.
What you learn: robust byte-stream parsing on Linux.

4. CLI shell for board commands
Statement: Build a command-line utility that sends commands like `led on`, `led off`, `status`, `sample`.
Rules: Convert human-readable commands into protocol frames.
What you learn: interface design, argument parsing, host-to-target control flow.

5. Logging daemon
Statement: Build a long-running process that reads serial data and writes rotating log files.
Rules: Handle reconnect if the board disappears and comes back.
What you learn: resilience, file I/O, operational behavior.

6. Producer-consumer with threads
Statement: One thread reads bytes from serial, another parses packets, and a third logs results.
Rules: Use mutex plus condition variable or a thread-safe ring buffer.
What you learn: POSIX threads, synchronization, queue design.

7. Non-blocking I/O experiment
Statement: Compare blocking and non-blocking reads from the serial port.
Rules: Measure CPU usage and responsiveness differences.
What you learn: readiness model, practical latency tradeoffs.

8. `select` or `poll` based multiplexer
Statement: Monitor serial input and a control pipe or socket in the same process.
Rules: One process must respond to both without busy waiting.
What you learn: event-driven Linux system programming.

9. `mmap` learning exercise
Statement: Write a Linux-only demo that maps a file and uses it like a shared memory block.
Rules: Use it to store fake register values or packet counters.
What you learn: memory mapping and low-level data sharing concepts.

10. Crash-safe config file manager
Statement: Store a host-side configuration for baud rate, log path, and board id.
Rules: Write updates safely using temp file plus rename semantics.
What you learn: robust persistence on Linux.

11. Unit-test the parser on host
Statement: Create tests for valid packet, bad CRC, partial packet, and noise-before-start-byte cases.
Rules: Tests must run without real hardware.
What you learn: hardware-independent validation.

12. Host simulator for board firmware logic
Statement: Run the same parser or scheduler logic on Linux with fake time and fake registers.
Rules: Do not fork the logic into a separate implementation.
What you learn: reusability and high-confidence testing.

### C. Bridge Projects Using Both

These are the highest-value statements because they connect bare-metal practice with Linux system-level practice.

1. Board-to-host telemetry chain
Statement: Nucleo samples a signal and sends framed packets; Linux tool decodes and logs them.
Minimum pieces: ADC or timer-generated sample source, UART framing, CRC, Linux parser, log file.

2. Interactive debug console
Statement: Linux CLI sends commands to the board and the board responds with structured status frames.
Minimum pieces: command parser on both sides, timeout handling, error reporting.

3. Portable ring-buffer module
Statement: Use the same ring buffer code in bare-metal UART RX and Linux threaded producer-consumer tests.
Minimum pieces: one shared module, one host test harness, one target integration.

4. Boot diagnostics project
Statement: Board reports reset reason, build version, and self-test results at boot; Linux logger stores boot history.
Minimum pieces: startup report packet, persistent host log, reboot analysis.

### D. How To Execute This Smartly

Do not try to do all statements randomly. Use this path:

1. Nucleo: statements 1 to 7
2. Linux: statements 1 to 4
3. Bridge project 1
4. Nucleo: statements 8 to 14
5. Linux: statements 5 to 12
6. Bridge projects 2 to 4

That order keeps your C refresh tied to real hardware behavior and real host-side tooling.

## 11. What "Good Enough" Looks Like

You have covered the fundamentals well if you can do the following without depending on templates:

- Write register-level C confidently
- Explain when and why to use `volatile`
- Handle ISR and main-loop shared data safely
- Build and test a ring buffer from scratch
- Write a UART driver and a timer-based module
- Read a datasheet and translate register fields into code
- Explain the memory sections of a firmware image
- Read a linker map at a practical level
- Debug a startup or interrupt problem methodically
- Move the same logic between bare-metal and Linux-host test environments

## 12. Recommended Study Style

- One concept
- One tiny implementation
- One host-side test
- One hardware-side validation
- One note about what could go wrong

That cycle is much better than reading theory for a long time without touching code.

## 13. Final Advice

If your goal is to become stronger in embedded C, do not study C in isolation for too long.

Study C together with:

- Registers
- Datasheets
- Memory maps
- Interrupt behavior
- Linker output
- Peripheral drivers
- Debug tools

That is what makes embedded C different from application C.
