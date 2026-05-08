# 02 - Program Structure, Headers, Namespaces, And Translation Units

## Why This Chapter Matters

Before classes and templates feel easy, you need a clear picture of how C++ files are arranged.

This chapter explains:

- headers
- source files
- declarations
- definitions
- namespaces
- `extern "C"`

If this part is clear, the rest of the language feels less confusing.

## A Small C++ Program

```cpp
#include <cstdint>

int main()
{
    std::uint32_t value = 42;
    return static_cast<int>(value);
}
```

Simple things to notice:

- C++ often uses headers like `<cstdint>`
- names can live inside `std`
- code can still look close to C

## Translation Unit

A translation unit is mainly:

- one `.cpp` file
- after the `#include` lines are expanded

The compiler works on that full result.

This idea is very close to C.

## Declaration vs Definition

### Declaration

A declaration tells the compiler that something exists.

```cpp
class Uart;
void log_error(int code);
extern int mode;
```

### Definition

A definition gives the real body or full shape.

```cpp
class Uart {
public:
    explicit Uart(int baud);
};

void log_error(int code)
{
    (void)code;
}

int mode = 0;
```

## Header And Source Split

This is a common pattern.

### Header: `uart.hpp`

```cpp
#ifndef UART_HPP
#define UART_HPP

#include <cstdint>

class Uart {
public:
    explicit Uart(std::uint32_t baud_rate);
    void write_byte(std::uint8_t byte);

private:
    std::uint32_t baud_rate_;
};

#endif
```

### Source: `uart.cpp`

```cpp
#include "uart.hpp"

Uart::Uart(std::uint32_t baud_rate)
    : baud_rate_(baud_rate)
{
}

void Uart::write_byte(std::uint8_t byte)
{
    (void)byte;
}
```

Simple rule:

- put interface in header
- put function bodies in source

There are exceptions, but this is the normal starting point.

## Why Headers Matter

Headers tell other files how to use your code.

Bad headers can cause:

- too many includes
- build slowdowns
- name clashes
- messy project structure

Good headers are small and clear.

## Include Guards

They stop the same header from being used many times in one translation unit.

```cpp
#ifndef GPIO_HPP
#define GPIO_HPP

class Gpio {
};

#endif
```

Many projects also use `#pragma once`.
If the project already has a style, follow that style.

## Forward Declaration

Sometimes you do not need the full type in the header.

```cpp
class SpiBus;

class SpiDevice {
public:
    explicit SpiDevice(SpiBus& bus);

private:
    SpiBus& bus_;
};
```

This keeps headers lighter.

Use a forward declaration when you only need:

- pointer
- reference
- function declaration with that type

You need the full definition when:

- you store the object by value
- you call its methods in inline code
- you inherit from it

## Namespaces

Namespaces help keep names clean.

```cpp
namespace drivers {

class Uart {
public:
    explicit Uart(int baud);
};

}
```

Use like this:

```cpp
drivers::Uart uart(115200);
```

This helps avoid clashes with names like:

- `read`
- `write`
- `init`
- `open`

## Good Namespace Ideas In Embedded Code

Examples:

- `hal`
- `drivers`
- `board`
- `platform`
- `app`

Namespaces help with order.
They do not replace good design.

## `using` And `using namespace`

This is okay:

```cpp
using std::uint32_t;
```

This is risky in headers:

```cpp
using namespace std;
```

Simple rule:

- do not use `using namespace ...` in headers

## Linkage And Name Mangling

C++ can keep more type info in function names than C.
That is why C++ names can be "mangled".

This matters when C and C++ work together.

## `extern "C"`

Use this when C++ code needs C linkage.

```cpp
#ifdef __cplusplus
extern "C" {
#endif

void c_driver_init(void);

#ifdef __cplusplus
}
#endif
```

This is common in embedded because many HALs and RTOS APIs are written in C.

## `.h` And `.hpp`

A common style is:

- `.h` for C headers
- `.hpp` for C++ headers
- `.c` for C source
- `.cpp` for C++ source

This is useful in mixed projects.

## One Clean Project Layout

```text
drivers/
  uart.hpp
  uart.cpp
  gpio.hpp
  gpio.cpp

platform/
  stm32_hal.h

app/
  main.cpp
```

This is only one example, but it shows clear layers.

## Simple Rules For Driver Headers

- include only what you need
- do not leak many unrelated details
- keep the public API small
- use strong types when possible

## Common Mistakes

### Mistake 1

Putting full function bodies in headers without need.

### Mistake 2

Including many heavy headers everywhere.

### Mistake 3

Forgetting `extern "C"` when mixing C and C++.

### Mistake 4

Using `using namespace std;` in headers.

## Small Exercises

1. Make one header and one source file for a tiny `Led` class.
2. Add a namespace around it.
3. Try one forward declaration example.
4. Write one tiny `extern "C"` example.

## End Of Chapter

If you understand:

- header vs source
- declaration vs definition
- namespace
- C and C++ boundary

then your project structure will already be much cleaner.
