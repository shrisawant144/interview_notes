# 04 - Classes, Structs, Access Control, And The Object Model

## Why This Chapter Matters

Many people say:

`class is just struct with functions`

This is not fully wrong, but it is too small as an idea.

A better idea is:

`class helps keep data and behavior together and helps protect valid state`

That is why classes matter.

## `struct` And `class` In C++

In C++, both can have:

- data
- functions
- constructors
- destructors

The main difference is the default access.

### `struct`

Members are public by default.

### `class`

Members are private by default.

So these are similar:

```cpp
struct A {
    int x;
};
```

```cpp
class A {
public:
    int x;
};
```

## When To Use `struct`

Use `struct` when the type is mostly simple data.

Example:

```cpp
struct UartConfig {
    std::uint32_t baud_rate;
    bool parity;
};
```

## When To Use `class`

Use `class` when you want:

- private data
- protected state
- clear API
- stronger control

Example:

```cpp
class Uart {
public:
    explicit Uart(UartConfig config);
    void write_byte(std::uint8_t byte);

private:
    UartConfig config_;
};
```

## C Style vs C++ Style

### C style

```c
typedef struct {
    uint8_t pin;
} led_t;

void led_on(led_t *led);
void led_off(led_t *led);
```

### C++ style

```cpp
class Led {
public:
    explicit Led(std::uint8_t pin) : pin_(pin) {}

    void on();
    void off();

private:
    std::uint8_t pin_;
};
```

The key change is this:

- C keeps data and functions separate
- C++ lets them live in one type

## Public And Private

### Public

This is what users of the class can do.

### Private

This is internal detail.

Private data helps stop random outside changes.

That is useful because a class should keep itself valid.

## What Is An Invariant

An invariant is a rule that should stay true for an object.

Examples:

- UART has valid baud config
- ring buffer indexes stay in range
- pin object has a real valid pin number

A good class helps keep these rules true.

## Why Open Data Can Be A Problem

If everything is public, any code can change anything.

Then:

- class cannot protect itself
- state can break easily
- bugs become harder to track

## Member Function

A member function belongs to the class.

```cpp
class Led {
public:
    void on();
};
```

You call it like this:

```cpp
Led led(13);
led.on();
```

This reads more naturally than:

```c
led_on(&led);
```

## The Hidden `this`

Inside a normal member function, C++ gives access to the current object through `this`.

You do not need deep theory yet.
Just remember:

`member function works on one real object`

## Object Size

Many C programmers worry that classes are always heavy.

They are not.

For simple classes, size mainly depends on:

- data members
- alignment
- padding

Functions do not get copied into each object.

## Padding Still Matters

Your C knowledge still matters here.

```cpp
class Example {
private:
    std::uint8_t a_;
    std::uint32_t b_;
};
```

There may be padding here.
So member order can still matter.

## Member Function Or Free Function

Not every function must be inside a class.

Use member function when:

- it really belongs to the object
- it needs object state
- it helps protect class rules

Use free function when:

- it is a general helper
- it does not need internal state

## Composition

Composition means one class uses other classes.

```cpp
class BoardStatus {
public:
    BoardStatus(GpioOutput& red, GpioOutput& green)
        : red_(red), green_(green)
    {
    }

private:
    GpioOutput& red_;
    GpioOutput& green_;
};
```

This is very useful in embedded code.

Often composition is better than inheritance.

## Good Class Design

A good class is:

- easy to use right
- hard to use wrong
- small in public API
- clear in meaning

Bad class design is:

- too many public fields
- too many unrelated jobs
- hidden required call order

## Common Mistakes

### Mistake 1

Making all data public.

### Mistake 2

Making every simple data type a heavy class.

### Mistake 3

Using classes but still needing many secret setup steps.

### Mistake 4

Putting too many jobs into one class.

## Small Exercises

1. Convert one C `struct + functions` design into a class.
2. Decide which fields should be private.
3. Write the object rules that should stay true.
4. Keep one helper as a free function if it does not belong inside the class.

## End Of Chapter

Classes are useful because they help you design code around valid state, not only around raw data.

That is the step from:

`C style code in C++ syntax`

to:

`real C++ design`
