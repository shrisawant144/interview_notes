# 12 - C Interoperability, Register Wrappers, Startup, And Toolchain Reality

## Why This Chapter Matters

You can know C++ syntax and still struggle in embedded work if you do not understand the real system around the code.

This chapter is about that real system.

Main topics:

- C and C++ working together
- startup before `main`
- register wrappers
- toolchain rules
- runtime limits

## Mixed C And C++ Projects Are Normal

Many embedded projects already contain:

- vendor HAL in C
- RTOS API in C
- startup code in C or assembly
- old drivers in C
- new code in C++

That is normal.

## `extern "C"`

When C++ code talks to C code, you often need this:

```cpp
#ifdef __cplusplus
extern "C" {
#endif

void hal_gpio_write(int pin, int value);

#ifdef __cplusplus
}
#endif
```

This tells the C++ compiler to use C-style linkage for that part.

## Wrapping C HAL With C++

This is a common and useful pattern.

### C function

```c
void hal_uart_write_byte(void* instance, uint8_t byte);
```

### C++ wrapper

```cpp
class Uart {
public:
    explicit Uart(void* instance) : instance_(instance) {}

    void write_byte(std::uint8_t byte)
    {
        hal_uart_write_byte(instance_, byte);
    }

private:
    void* instance_;
};
```

This gives you a cleaner API without rewriting everything.

## Register Wrapper

Sometimes a small wrapper helps.

```cpp
class Register32 {
public:
    explicit Register32(volatile std::uint32_t* address)
        : address_(address)
    {
    }

    std::uint32_t read() const
    {
        return *address_;
    }

    void write(std::uint32_t value)
    {
        *address_ = value;
    }

private:
    volatile std::uint32_t* address_;
};
```

This can make code easier to read.

## Do Not Hide Hardware Too Much

A wrapper is good only if it still keeps hardware behavior clear.

Bad wrapper style hides:

- read-modify-write behavior
- timing cost
- register side effects

Good wrapper style helps reading without hiding truth.

## `volatile` Still Matters

C++ does not replace `volatile` for hardware registers.

Use `volatile` when the value may change outside normal code flow.

But remember:

- `volatile` is not a lock
- `volatile` is not a full concurrency fix

## What Happens Before `main`

On many targets, startup does roughly this:

1. reset handler starts
2. stack is set
3. `.data` is copied to RAM
4. `.bss` is cleared
5. global and static setup runs
6. `main` starts

You should know what your target really does here.

## Global Constructors In Firmware

Global constructors are powerful, but be careful.

Ask:

- are clocks ready yet?
- is the bus ready yet?
- is the hardware safe to touch now?

A global object that only stores data may be fine.
A global object that writes hardware too early may be bad.

## Static Initialization Order

Global objects in different files can be tricky.
One object may depend on another object that is not ready yet.

So good embedded practice is often:

- fewer heavy global objects
- fewer global dependencies
- more clear startup order

## Toolchain Questions You Must Know

For your project, know these clearly:

- which C++ standard is used
- whether exceptions are on or off
- whether RTTI is on or off
- whether heap is allowed
- which standard library parts are safe to use
- how startup is done

If you do not know these, you are using C++ half-blind.

## Freestanding Vs Hosted

Desktop C++ often assumes a full system.
Microcontroller C++ often does not.

That changes what library features are realistic.

## Exceptions And RTTI

Many embedded projects turn these off.

Common reasons:

- code size
- runtime cost
- simpler failure rules

If your project turns them off, your design must not quietly depend on them.

## Check Generated Code

When speed or size matters, check:

- assembly
- map file
- symbol size

Especially after adding:

- templates
- virtual functions
- wrappers
- inline-heavy code

## Common Mistakes

### Mistake 1

Thinking C++ hides startup details for you.

### Mistake 2

Touching hardware too early in global constructors.

### Mistake 3

Using wrappers that hide real register behavior.

### Mistake 4

Using library features without knowing toolchain limits.

## Small Exercises

1. Write your target startup path from reset to `main`.
2. Wrap one C HAL function in a simple C++ class.
3. Write one small register helper.
4. Write your project rule for exceptions, RTTI, and heap.

## End Of Chapter

Embedded C++ lives inside a real runtime and a real toolchain.
You must understand that world too.
