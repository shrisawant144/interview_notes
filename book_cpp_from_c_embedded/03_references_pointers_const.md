# 03 - References, Pointers, And Const Correctness

## Why This Chapter Matters

This is one of the most important early C++ chapters.

If you understand:

- references
- pointers
- `const`

then your function design becomes much better.

## Pointers In C

You already know this:

```c
void increment(int *value)
{
    (*value)++;
}
```

Pointers are still important in C++.
They do not go away.

But C++ adds one more tool:

`reference`

## What Is A Reference

A reference is another name for an existing object.

```cpp
int count = 10;
int& ref = count;

ref++;
```

Now `count` becomes `11`.

Simple idea:

`reference = alias`

## Rules Of A Normal Reference

- it must be set when created
- it cannot be null
- it cannot later point to a different object

This makes references good for required inputs.

## Reference Parameter

```cpp
void increment(int& value)
{
    ++value;
}

int x = 5;
increment(x);
```

This looks cleaner than a pointer call.

## Reference vs Pointer

This is the practical rule.

### Use Reference When

- object must exist
- null does not make sense
- function really needs that object

Examples:

- `Uart&`
- `Config const&`
- `Buffer&`

### Use Pointer When

- null is allowed
- object is optional
- you work with raw memory
- array style access is needed

Examples:

- optional callback
- register base pointer
- memory buffer pointer

## Best Simple Rule

Use:

- reference for required relation
- pointer for optional relation

This rule helps a lot in embedded APIs.

## `const` Basics

```cpp
const int x = 10;
```

This means `x` cannot be changed after it is set.

## Const Reference

```cpp
void print_value(const int& value);
```

This means:

- no copy
- read only through this parameter

This is common for bigger objects.

## Const With Pointer

You must learn this clearly.

### Pointer To Const

```cpp
const int* ptr;
```

Meaning:

- you can move the pointer
- you cannot change the value through this pointer

### Const Pointer

```cpp
int* const ptr = &value;
```

Meaning:

- pointer stays fixed
- value can still change through it

### Const Pointer To Const

```cpp
const int* const ptr = &value;
```

Meaning:

- pointer stays fixed
- value cannot change through it

## Simple Reading Trick

Read from right to left.

```cpp
const int* ptr;
```

Read as:

`ptr is a pointer to const int`

## Const Member Function

This is very important in C++.

```cpp
class Sensor {
public:
    int read() const
    {
        return value_;
    }

private:
    int value_{0};
};
```

The `const` at the end means:

`this function will not change the object state through this interface`

## Why This Matters

It makes your API clearer.

For example:

```cpp
class Eeprom {
public:
    std::uint8_t address() const
    {
        return address_;
    }

private:
    std::uint8_t address_{0};
};
```

Reading the address should not change the object.
The code shows that clearly.

## Passing Function Parameters

This is a good starting rule.

### Pass By Value

Use for small simple types:

- `int`
- `bool`
- enums
- small IDs

```cpp
void set_mode(Mode mode);
```

### Pass By `const&`

Use for bigger read-only objects:

```cpp
void apply(const Config& config);
```

### Pass By `&`

Use when function must change caller object:

```cpp
void fill(Buffer& buffer);
```

### Pass By Pointer

Use when null is meaningful or memory style access is needed:

```cpp
void set_logger(Logger* logger);
```

## References Do Not Own Objects

This is very important.

If a class stores a reference, that does not mean it owns the object.

The other object must still stay alive long enough.

## Dangling Reference

This is bad:

```cpp
const int& bad()
{
    int x = 10;
    return x;
}
```

Here `x` dies when function ends.
The returned reference becomes invalid.

Treat this like a bad pointer bug.

## `const` Is Not `volatile`

These are different.

### `const`

- says do not change through this interface

### `volatile`

- says value may change outside normal code flow

For hardware registers, `volatile` is still important.

## Good Embedded Examples

### Required bus

```cpp
class SpiDevice {
public:
    explicit SpiDevice(SpiBus& bus) : bus_(bus) {}

private:
    SpiBus& bus_;
};
```

Bus is required, so reference is good.

### Optional pin

```cpp
class Sensor {
public:
    Sensor(I2cBus& bus, GpioPin* alert_pin)
        : bus_(bus), alert_pin_(alert_pin)
    {
    }

private:
    I2cBus& bus_;
    GpioPin* alert_pin_;
};
```

Alert pin is optional, so pointer is good.

## Common Mistakes

### Mistake 1

Using pointer when null should never happen.

### Mistake 2

Using non-const reference when no change is needed.

### Mistake 3

Returning references to dead objects.

### Mistake 4

Ignoring `const` member functions.

## Small Exercises

1. Take five old C functions and choose:
   - value
   - `const&`
   - `&`
   - pointer
2. For each one, explain why.
3. Add `const` to read-only methods in one small class.

## End Of Chapter

References and `const` are not small extras.
They are some of the best tools C++ gives you to write clean and safe APIs.
