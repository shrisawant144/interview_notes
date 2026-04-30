# Embedded Python Tooling Recall Roadmap

This guide is the Python version of your recall plan.

Target context:

- Python on a Linux laptop
- Tooling, test, logging, automation, and analysis around your STM32 Nucleo board

For an embedded developer, Python is usually not the language that runs on bare-metal firmware.
It is the language that makes the embedded workflow faster.

Python is strongest for:

- Tooling
- Test automation
- Serial communication tools
- Log parsing
- Binary protocol work
- Data analysis
- Build orchestration
- Hardware-in-loop validation

So the mindset is different from C and C++.
With Python, you are usually improving the development system around the firmware.

## 1. Where Python Actually Helps in Embedded

Python is very useful for:

- Talking to the board over UART, USB, TCP, or CAN gateways
- Generating test vectors
- Flashing or wrapping programming tools
- Parsing logs, map files, and traces
- Automating build and test steps
- Building host-side simulators
- Plotting sensor data
- Running regression checks
- Stress-testing protocols

Python is less useful for:

- Bare-metal target firmware on a small MCU
- Hard real-time code paths
- Tight memory-control problems

If you later want MicroPython or CircuitPython, that is a separate target-side track.
It is not the same thing as bare-metal firmware development.

## 2. What Python We Actually Use

### Use heavily

- `bytes` and `bytearray`
- `struct`
- `argparse`
- `pathlib`
- `subprocess`
- `logging`
- `time`
- `serial` from `pyserial`
- `threading`
- `queue`
- `selectors`
- `dataclasses`
- `json`
- `tomllib` on Python 3.11+ or `tomli` on older hosts
- `csv`
- `re`
- `enum`
- `typing`
- `collections`
- `binascii`
- `tempfile`
- `shutil`
- `signal`
- `pytest`

### Use carefully

- `asyncio`
- `multiprocessing`
- Big frameworks for simple tools
- Dynamic monkey-patching
- Hidden global state
- Overuse of inheritance
- Threads without a clear ownership model

### Know very deeply

- `bytes` vs `str`
- Binary parsing with `struct`
- File handling
- Timeouts
- Exceptions and failure paths
- Virtual environments
- Packaging basics
- CLI design
- Testing
- How to make scripts maintainable as they grow

## 3. Python Tooling You Must Not Miss

Python becomes high-value in embedded work when the tooling is reproducible and dependable, not just quick to write.

### Environment and packaging topics

- `venv`
- A minimum Python version, such as 3.11
- Pinned dependencies
- `requirements.txt` or `pyproject.toml`
- Clear Python version policy
- Reproducible setup instructions
- Separate host-only dependencies from optional plotting or GUI extras

### Quality tools worth learning

- `ruff` for linting
- `black` if the team wants stable formatting
- `mypy` for type-checking larger tools
- `pytest` for tests
- Coverage on protocol and parser modules

### Operational topics you should not miss

- Exit codes
- Timeouts on every hardware interaction
- Structured logs
- Artifact directories
- Safe temp-file handling
- Retry limits
- Graceful shutdown on `SIGINT`
- Device reconnect handling

### Practical rule

If a Python tool talks to hardware, it should:

- fail clearly
- timeout clearly
- log clearly
- save artifacts clearly

## 4. Embedded Python Mindset vs General Python Mindset

### General Python mindset

- Rapid scripting
- Flexibility over strict structure
- Fast iteration even if the script is rough

### Embedded-workflow Python mindset

- Scripts must be dependable
- Binary data handling must be precise
- Timeouts and retry paths matter
- Logs and diagnostics matter
- Tools must survive missing devices and noisy inputs
- Test tooling must be reproducible

In short: for embedded work, Python should be simple, reliable, and observable.

## 5. What You Should Relearn First

Learn in this order.

### Phase 1: Core Python for tooling

- Functions
- Modules
- `pathlib`
- Exceptions
- `argparse`
- `logging`
- File I/O

### Phase 2: Binary and protocol handling

- `bytes`
- `bytearray`
- `struct.pack`
- `struct.unpack`
- Endianness
- CRC and checksums
- Framing and stream parsing

### Phase 3: Board interaction

- Serial communication
- `subprocess` wrappers for flash or debug tools
- Timeouts
- Retrying
- Structured logging

### Phase 4: Test and automation

- `pytest`
- Fixtures
- Parameterized tests
- Golden files
- Hardware-in-loop scripting

### Phase 5: Concurrency and long-running tools

- `threading`
- `queue.Queue`
- `select`-style I/O on Linux
- Graceful shutdown
- Reconnect handling

### Phase 6: Data and reporting

- CSV export
- JSON logs
- Simple plotting
- Result summaries
- Build or test dashboards

## 6. Do Data Structures Matter in Python for Embedded Work?

Yes, but only the practical ones.

### Very important

- `bytes`
- `bytearray`
- `list`
- `dict`
- `set`
- `deque`
- `queue.Queue`
- `dataclass`
- `namedtuple` or light structured records

### Especially useful in embedded tooling

- `collections.deque` for recent history
- `dict` for decoded fields and configuration
- `dataclass` for packets and test results
- `bytearray` for frame assembly
- `set` for tracking seen events or ids

### Less important than people think

- Fancy algorithm exercises
- Complex metaclass tricks
- Framework-specific patterns that do not help tooling

## 7. Board Automation Patterns You Must Know

These patterns show up again and again in embedded Python workflows.

### High-value patterns

- Serial open, configure, read, decode, log
- Build, flash, reset, wait for boot, verify output
- Capture raw bytes and decoded summaries together
- Save one folder per test run with logs and metadata
- Distinguish host-only tests from hardware-in-loop tests
- Tag flaky hardware failures separately from deterministic parser failures

### Linux-specific topics worth knowing

- `select` or `selectors`
- `termios` awareness, even when `pyserial` hides most of it
- `/dev/ttyACM*` and `/dev/ttyUSB*`
- File permissions and group access for serial devices
- Signal handling for clean exits
- `subprocess` for `openocd`, `st-flash`, `pyocd`, or vendor tools

### Good project structure

- `cli.py` or entrypoint module
- `protocol.py`
- `serial_io.py`
- `runner.py`
- `logging_utils.py`
- `tests/`
- `artifacts/`

## 8. Smart Recall Plan

### Week 1: Tooling basics

- `argparse`
- `logging`
- File I/O
- Exceptions
- `pathlib`

### Week 2: Binary data

- `bytes`
- `bytearray`
- `struct`
- CRC
- Framing logic

### Week 3: Board communication

- Serial port usage
- Command sending
- Packet parsing
- Timeout handling

### Week 4: Testing

- `pytest`
- Parser tests
- Golden logs
- Fault injection

### Week 5: Automation

- `subprocess`
- Build wrappers
- Flash wrappers
- Reboot and reconnect logic

### Week 6: Integration

- Board-to-host telemetry
- Logging tool
- HIL test runner
- Summary report generation

## 9. Practice Rules for Python in Embedded Work

- Keep scripts boring and dependable.
- Treat binary data carefully.
- Make timeouts explicit.
- Log what matters.
- Make retries deliberate, not infinite by accident.
- Separate protocol logic from serial-port handling.
- Keep CLI tools composable.
- Prefer `pathlib` over stringly-typed paths.
- Write tests for parsers and framing logic.
- Do not let a "small script" turn into an unstructured blob.

Recommended habits:

```sh
python3 -m venv .venv
python3 -m pytest
python3 -m pip install -U pip
```

Recommended quality tools for larger utilities:

```sh
python3 -m pip install pyserial pytest ruff mypy
```

## 10. Coding Challenges

Do these in order. Most of them should run on your Linux laptop and interact with your Nucleo board where needed.

### Level 1: Core tooling

1. Write a CLI that accepts `--port`, `--baud`, and `--timeout`.
2. Build a small config loader that reads defaults from JSON.
3. Write a logger setup that logs to console and file with timestamps.
4. Use `pathlib` to create output directories safely.
5. Wrap a shell command with `subprocess.run` and report errors clearly.
6. Add structured exception handling for device-not-found scenarios.

### Level 2: Binary data and protocols

7. Pack a command frame using `bytes` and `struct`.
8. Unpack a status frame into a `dataclass`.
9. Implement a CRC-16 function in Python.
10. Parse a byte stream that may contain noise before a valid start byte.
11. Handle partial packets across multiple reads.
12. Build a packet encoder and decoder pair with tests.

### Level 3: Serial and board tooling

13. Write a serial monitor that prints received data in hex and ASCII.
14. Add timestamps to each received line or frame.
15. Send a command frame to the board and wait for a reply with timeout.
16. Retry one command safely when the response is missing.
17. Auto-detect likely serial devices under `/dev`.
18. Reconnect automatically if the board resets or disconnects.

### Level 4: Testing and automation

19. Write `pytest` tests for valid packet, bad CRC, partial packet, and noise cases.
20. Create a fake serial source so parser tests do not need hardware.
21. Write a script that builds firmware and stores the result in a timestamped folder.
22. Wrap a flashing tool invocation and collect pass or fail results.
23. Build a test runner that power-cycles or resets the board if your setup allows it.
24. Generate a summary report after running multiple board tests.

### Level 5: Long-running tools and system behavior

25. Build a serial logging daemon that rotates files by size.
26. Use `threading` and `queue.Queue` to separate read, parse, and log stages.
27. Compare a threaded design and a `select`-style loop.
28. Track board uptime, reset reason, and boot count over long runs.
29. Plot one stream of sensor or timing data and save it as CSV.
30. Create a failure dashboard that summarizes timeouts, CRC errors, and resets.
31. Wrap `openocd`, `st-flash`, or `pyocd` in a Python runner with clear timeout and exit-code handling.
32. Build a run-artifact folder creator that stores logs, firmware version, test config, and raw serial dumps together.
33. Add `pytest` markers for host-only tests and hardware-in-loop tests.
34. Use `selectors` to monitor serial input and a local control socket in the same process.
35. Create a packet-fuzz test that mutates frame bytes and verifies parser recovery.
36. Generate a map-file summary parser that extracts flash and RAM usage.
37. Parse a CSV register description and decode a status payload into named fields.
38. Implement a soak-test runner that periodically resets the board and verifies clean boot output.
39. Add a reconnect-safe state machine for disappearing and reappearing serial devices.
40. Write a summary tool that compares multiple test runs and highlights new failures.

## 11. Setup-Specific Coding Statements

This section matches your setup:

- STM32 Nucleo board
- Linux laptop

### A. Linux Python Statements for Your Nucleo Workflow

1. Serial hello tool
Statement: Write a Python script that opens the Nucleo virtual COM port and prints everything received.
Rules: Port and baud must be command-line arguments.
What you learn: basic serial tooling structure.

2. Framed command sender
Statement: Create a script that sends commands like `led on`, `led off`, and `status` by converting them into binary frames.
Rules: Frame encoding must be in a separate module from CLI parsing.
What you learn: clean separation between interface and protocol.

3. Packet decoder
Statement: Decode incoming status frames into a `dataclass` and print user-friendly output.
Rules: Reject invalid frames with clear diagnostics.
What you learn: structured binary decoding.

4. Board logger
Statement: Log all board messages to a file with timestamps and boot markers.
Rules: File path must be configurable and reconnect must be handled.
What you learn: dependable operational tooling.

5. Build and flash wrapper
Statement: Make a Python command that builds firmware, flashes it, and then opens the serial logger.
Rules: Each stage must fail clearly and stop the next stage if needed.
What you learn: orchestration and reproducibility.

6. Packet replay tester
Statement: Store known byte streams and replay them through your parser module.
Rules: Include good frames, partial frames, and corrupted frames.
What you learn: regression testing without hardware.

7. Health monitor
Statement: Watch for heartbeats from the board and alert if they stop.
Rules: Timeout must be configurable and visible in logs.
What you learn: timeout-driven supervision.

8. Reset analyzer
Statement: Track boot messages and count how often the board restarts.
Rules: Store reset history to disk in a simple machine-readable format.
What you learn: long-run stability tracking.

9. Throughput meter
Statement: Measure how many frames per second the board sends and how many are dropped or invalid.
Rules: Print rolling statistics every few seconds.
What you learn: lightweight performance observation.

10. Register-map helper
Statement: Parse a CSV or text description of registers and generate human-readable decode output for status dumps.
Rules: Keep generated output simple and reviewable.
What you learn: Python as a decoding and tooling accelerator.

11. HIL smoke test runner
Statement: Reset the board, wait for boot, send a few commands, verify replies, and write a pass or fail summary.
Rules: Tests must stop on repeated failures instead of hanging forever.
What you learn: test discipline around real hardware.

12. Fault-log extractor
Statement: Read fault frames from the board and convert them into a readable report.
Rules: Keep raw bytes and decoded fields together in the output.
What you learn: postmortem automation.

### B. Optional Python-on-Target Note

If later you want to explore MicroPython or CircuitPython:

- Treat it as a separate learning track
- Focus on board scripting, not bare-metal register bring-up
- Do not mix it with your core bare-metal C or C++ roadmap

That path is useful, but it solves different problems.

### C. Bridge Projects

1. Python telemetry pipeline
Statement: Board sends framed telemetry and Python decodes, logs, and plots it.

2. Python regression bench
Statement: Python builds firmware, flashes board, runs smoke tests, and stores artifacts.

3. Shared protocol specification
Statement: Define one packet format and validate it from both firmware and Python tools.

4. Long-run soak test
Statement: Leave the board running for hours while Python tracks resets, missing heartbeats, and protocol errors.

## 12. What "Good Enough" Looks Like

You are in a strong place if you can:

- Build reliable serial and protocol tools quickly
- Parse binary data without confusion around `bytes` and endianness
- Write parser tests that run without hardware
- Automate build, flash, run, and log steps
- Track board resets and faults over long runs
- Turn raw device output into useful reports

## 13. Must-Not-Miss Checklist

If you skip these, the Python refresh is incomplete:

- `pyserial` and serial-port error handling
- `bytes`, `bytearray`, endianness, and `struct`
- Timeouts on all board interactions
- `pytest` coverage for parsers without hardware
- Run-artifact capture for failures
- Reconnect logic when the board resets
- `subprocess` wrappers for build or flash tools
- Dependency isolation with `venv`
- Logging that is useful during long runs
- Clear separation between protocol logic and transport logic
- A distinction between host-only tests and HIL tests
- Exit codes and failure reporting that make automation reliable

## 14. Final Advice

For embedded work, Python is best used as a force multiplier.

Use it to:

- Reduce manual effort
- Increase test coverage
- Improve visibility
- Speed up debug loops

Do not try to make Python "look advanced" for its own sake.
Simple Python that reliably talks to the board and catches bugs is much more valuable than clever Python that nobody trusts.
