# 08 - API Design, Composition, Overloading, And C++ Style For Drivers

## Why This Chapter Matters

Now you know the basic language parts.
The next step is learning how to design clean embedded APIs.

This chapter answers this question:

`How do I move from C style drivers to clean C++ drivers without losing control?`

## What A Good Embedded API Should Be

A good API should be:

- small
- clear
- hard to misuse
- easy to test
- honest about cost

The goal is not fancy code.
The goal is clear code.

## C Style Driver Example

```c
typedef struct {
    uint32_t baud;
    uint8_t stop_bits;
} uart_t;

void uart_init(uart_t *uart, uint32_t baud, uint8_t stop_bits);
void uart_write_byte(uart_t *uart, uint8_t byte);
bool uart_tx_ready(uart_t *uart);
```

This works, but it has common issues:

- caller must remember `init`
- data may stay public
- function group may feel loose

## C++ Style Driver Example

```cpp
struct UartConfig {
    std::uint32_t baud;
    std::uint8_t stop_bits;
};

class Uart {
public:
    explicit Uart(UartConfig config);

    void write_byte(std::uint8_t byte);
    bool tx_ready() const;

private:
    UartConfig config_;
};
```

This is cleaner because:

- config has a real name
- object can be valid from start
- read-only methods can be `const`

## Keep Public API Small

If a class has too many public functions, ask why.

Maybe:

- class is doing too much
- too much internal detail leaked out
- design is too wide

Small public API is easier to trust.

## Composition

Composition means one class uses other classes.

```cpp
class BoardConsole {
public:
    BoardConsole(Uart& uart, GpioOutput& led)
        : uart_(uart), led_(led)
    {
    }

private:
    Uart& uart_;
    GpioOutput& led_;
};
```

This is often better than inheritance.

## Config Struct Plus Working Class

This is a very useful pattern.

```cpp
struct SpiConfig {
    std::uint32_t frequency_hz;
    bool cpol;
    bool cpha;
};

class SpiBus {
public:
    explicit SpiBus(SpiConfig config);

private:
    SpiConfig config_;
};
```

Why it works well:

- config stays simple
- main behavior stays in class
- setup is grouped cleanly

## Handle Type And Working Type

Sometimes one type is only identity data.

```cpp
class PinId {
public:
    constexpr PinId(std::uint8_t port, std::uint8_t pin)
        : port_(port), pin_(pin)
    {
    }

private:
    std::uint8_t port_;
    std::uint8_t pin_;
};
```

Then another class uses it:

```cpp
class GpioOutput {
public:
    explicit GpioOutput(PinId id) : id_(id) {}

private:
    PinId id_;
};
```

This can keep code neat.

## Overloading With Care

Good overload:

```cpp
void write(std::uint8_t byte);
void write(const std::uint8_t* data, std::size_t size);
```

Bad overload style is when one name hides very different meanings.

If meaning changes a lot, use another function name.

## Use Clear Names

Prefer names like:

- `write_byte`
- `read_register`
- `clear_flag`
- `enable_tx`

Avoid vague names like:

- `process`
- `do_action`
- `handle`

## Free Function Is Also Fine

Not everything must be inside a class.

Good free functions:

- CRC helper
- encoding helper
- math helper
- format helper

If it does not belong to the object's state, it may not need to be a member.

## Good API Prevents Bad Use

Weak design:

- default invalid object
- hidden required call order
- many public fields

Stronger design:

- valid from start
- clear constructor
- smaller API
- better type meaning

## Tell The Truth About Cost

If a function:

- blocks
- touches hardware
- changes shared state
- waits for I/O

then the API should not hide that.

In embedded code, timing matters.

## Layer Your Design

A nice pattern is:

- bus layer
- device layer
- app layer

Example:

- `I2cBus` does transfer work
- `Eeprom` knows device protocol
- app code uses `Eeprom`

This keeps code clearer.

## Common Mistakes

### Mistake 1

Moving every old C function into one giant class.

### Mistake 2

Using inheritance when composition is enough.

### Mistake 3

Hiding expensive work behind tiny innocent names.

### Mistake 4

Making API generic before the real need appears.

## Small Exercises

1. Rewrite one old C driver as config struct plus class.
2. Reduce one public API to the smallest useful set.
3. Mark which relations are owned, required, or optional.
4. Rename two vague function names into clear driver names.

## End Of Chapter

The best embedded C++ style is not big OOP.
It is small, clear, and honest.
