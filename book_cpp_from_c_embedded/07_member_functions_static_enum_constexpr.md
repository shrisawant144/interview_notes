# 07 - Member Functions, `this`, Static Members, `enum class`, And `constexpr`

## Why These Topics Matter

These topics are not as famous as RAII or templates.
But they make embedded C++ much cleaner.

They help you write code that is:

- easier to read
- safer to use
- better at compile time

## The Hidden `this`

Every normal member function works on one object.
Inside that function, C++ gives you the current object through `this`.

Example:

```cpp
class Led {
public:
    void set(bool on)
    {
        state_ = on;
    }

private:
    bool state_{false};
};
```

Simple idea:

`member function works on the current object`

## Returning `*this`

Sometimes a function returns the same object.

```cpp
class Builder {
public:
    Builder& enable()
    {
        enabled_ = true;
        return *this;
    }

private:
    bool enabled_{false};
};
```

This can help chaining, but do not overdo it.

## Const Member Function

```cpp
class Sensor {
public:
    int value() const
    {
        return value_;
    }

private:
    int value_{0};
};
```

The `const` means this function should not change the object.

## Function Overloading

C++ lets you use the same function name with different inputs.

```cpp
void write(std::uint8_t value);
void write(const std::uint8_t* data, std::size_t size);
```

This is useful when the job is the same but the input form is different.

Do not use overloading when it makes the API confusing.

## Default Arguments

```cpp
void init(std::uint32_t baud, bool parity = false);
```

This is useful when one value is the normal default.

If defaults hide too much policy, use a config object instead.

## Static Member Function

A static member function does not work on one object.

```cpp
class Clock {
public:
    static std::uint32_t frequency_hz()
    {
        return 48000000U;
    }
};
```

Use it when the function belongs to the class idea, but not to one object.

## Static Data Member

```cpp
class Stats {
public:
    static std::uint32_t error_count;
};
```

This is shared data.
Use it carefully, because shared state is still shared state.

## `enum class`

This is one of the best simple C++ features.

```cpp
enum class Parity {
    none,
    even,
    odd
};
```

Use like this:

```cpp
Parity mode = Parity::even;
```

Why it is good:

- names stay clean
- harder to mix with random integers
- API becomes clearer

## Underlying Type

You can choose the stored type if needed.

```cpp
enum class ErrorCode : std::uint8_t {
    ok = 0,
    timeout = 1,
    busy = 2
};
```

This helps when size matters.

## `constexpr`

`constexpr` means something can be worked out at compile time.

```cpp
constexpr std::uint32_t bit(std::uint32_t n)
{
    return 1U << n;
}
```

This is very useful in embedded code for:

- bit masks
- sizes
- simple helper math
- compile-time constants

## `constexpr` Variable

```cpp
constexpr std::uint32_t default_baud = 115200U;
```

This is better than a macro in many cases because it has:

- type
- scope
- cleaner debugger view

## `static_assert`

This checks things at compile time.

```cpp
static_assert(sizeof(std::uint32_t) == 4, "unexpected uint32_t size");
```

Use it for:

- size checks
- layout checks
- template rules
- fixed limits

## Good Small Example

```cpp
enum class PinState : std::uint8_t {
    low = 0,
    high = 1
};

class GpioOutput {
public:
    void write(PinState state)
    {
        if (state == PinState::high) {
            set_high();
        } else {
            set_low();
        }
    }

private:
    void set_high();
    void set_low();
};
```

This is clearer than using raw integers like `0` and `1`.

## Common Mistakes

### Mistake 1

Using raw integers instead of `enum class` for states and modes.

### Mistake 2

Using static shared data without thinking about side effects.

### Mistake 3

Using `constexpr` everywhere without real value.

### Mistake 4

Making overloads too confusing.

## Small Exercises

1. Replace old mode integers with an `enum class`.
2. Write one `constexpr` bit helper.
3. Add one `static_assert` to a fixed-size data type.
4. Choose whether one helper should be a member, static member, or free function.

## End Of Chapter

These features help your code become cleaner without making it heavier.
