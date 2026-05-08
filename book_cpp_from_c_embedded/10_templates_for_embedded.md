# 10 - Templates For Zero-Cost Embedded Abstractions

## Why Templates Matter

Templates let you write reusable code without always paying runtime cost.

They are very useful in embedded work when used in a simple way.

Good uses:

- fixed-size buffers
- compile-time sizes
- type-safe helpers
- small reusable containers

Bad uses:

- hard-to-read tricks
- huge compile-time magic
- code nobody on the team can debug

## Template Basics

```cpp
template <typename T>
T max_value(T a, T b)
{
    return (a > b) ? a : b;
}
```

This means one function can work with many types.

## Why Templates Are Better Than Macros

Templates give you:

- type checking
- cleaner errors
- proper scope
- better readability

Macros do not give that as cleanly.

## Class Template Example

```cpp
template <typename T, std::size_t Capacity>
class CircularBuffer {
public:
    bool push(const T& value);
    bool pop(T& out);

private:
    T data_[Capacity];
    std::size_t head_{0};
    std::size_t tail_{0};
    std::size_t size_{0};
};
```

This is a very good embedded pattern because:

- type is generic
- size is fixed
- no heap is needed

## Non-Type Template Parameter

Templates can also take values.

```cpp
template <std::size_t N>
class SampleWindow {
private:
    std::uint16_t samples_[N];
};
```

This is useful for:

- buffer sizes
- pin numbers
- bit numbers
- register addresses

## Compile-Time Pin Example

```cpp
template <std::uintptr_t PortBase, std::uint8_t Pin>
class GpioOutput {
public:
    static void set_high();
    static void set_low();
};
```

Possible benefit:

- no need to store port and pin in each object
- compiler knows values early

Possible cost:

- more code if you make many versions

## Templates Usually Live In Headers

The compiler usually needs the full template body where it is used.
So template code often stays in headers.

That means header cleanliness matters even more.

## Good First Template: Ring Buffer

```cpp
template <typename T, std::size_t Capacity>
class RingBuffer {
public:
    bool push(const T& value)
    {
        if (full()) {
            return false;
        }

        data_[head_] = value;
        head_ = (head_ + 1U) % Capacity;
        ++size_;
        return true;
    }

    bool pop(T& out)
    {
        if (empty()) {
            return false;
        }

        out = data_[tail_];
        tail_ = (tail_ + 1U) % Capacity;
        --size_;
        return true;
    }

    bool empty() const
    {
        return size_ == 0U;
    }

    bool full() const
    {
        return size_ == Capacity;
    }

private:
    T data_[Capacity];
    std::size_t head_{0};
    std::size_t tail_{0};
    std::size_t size_{0};
};
```

This is simple, useful, and very close to real firmware work.

## `constexpr` With Templates

Templates and `constexpr` work well together.

```cpp
template <std::uint32_t Bit>
constexpr std::uint32_t bit_v = (1U << Bit);
```

This is nice for register and bit helpers.

## Code Size Warning

Each template version may create its own code.

Example:

- `RingBuffer<std::uint8_t, 16>`
- `RingBuffer<std::uint8_t, 32>`
- `RingBuffer<Message, 8>`

This is often fine.
But on small targets, watch map file and code size.

## Templates Vs Virtual Functions

Use templates when:

- type choice is known at compile time
- speed matters
- runtime switching is not needed

Use virtual functions when:

- runtime switching is really needed

## Keep Templates Simple

Good embedded templates are usually:

- short
- easy to explain
- easy to debug
- clear in cost

## Common Mistakes

### Mistake 1

Learning templates from very advanced examples first.

### Mistake 2

Making everything a template without real need.

### Mistake 3

Ignoring code size.

### Mistake 4

Writing template code the team cannot maintain.

## Small Exercises

1. Write a `CircularBuffer<T, N>`.
2. Write a simple compile-time bit helper.
3. Replace one macro-based generic helper with a template.
4. Find one case where template is better than virtual interface.

## End Of Chapter

Templates are powerful.
But for embedded work, the best template style is simple and clear.
