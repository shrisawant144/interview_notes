# 05 - Constructors, Destructors, Initialization, And Special Members

## Why This Chapter Matters

This is where C++ starts feeling very different from C.

In C:

- object can exist first
- setup can happen later

In C++:

- object is usually set up when it is created

This helps a lot with safety.

## Constructor

A constructor runs when an object is created.

```cpp
class Led {
public:
    explicit Led(std::uint8_t pin) : pin_(pin) {}

private:
    std::uint8_t pin_;
};
```

Use:

```cpp
Led status_led(13);
```

Now the object gets its pin at creation time.

## Why This Is Better Than `init`

### C style

```c
led_t led;
led_init(&led, 13);
```

Problem:

- `led` exists before setup
- caller can forget `led_init`

### C++ style

```cpp
Led led(13);
```

This is shorter and safer.

## Initializer List

This part is important:

```cpp
Led(std::uint8_t pin) : pin_(pin) {}
```

This is called member initializer list.

It sets members directly.

Usually this is better than writing:

```cpp
Led(std::uint8_t pin)
{
    pin_ = pin;
}
```

## Why Initializer List Is Important

Because some members must be set this way:

- reference members
- `const` members
- base classes

Example:

```cpp
class Device {
public:
    Device(SpiBus& bus, const int id)
        : bus_(bus), id_(id)
    {
    }

private:
    SpiBus& bus_;
    const int id_;
};
```

## Default Constructor

A default constructor takes no argument.

```cpp
class Counter {
public:
    Counter() : value_(0) {}

private:
    int value_;
};
```

Use:

```cpp
Counter c;
```

If a type should not exist without setup data, do not add a default constructor just for style.

## `explicit`

Use `explicit` for one-argument constructors most of the time.

```cpp
class BaudRate {
public:
    explicit BaudRate(std::uint32_t value) : value_(value) {}

private:
    std::uint32_t value_;
};
```

This helps stop unwanted automatic conversion.

## Constructor Overloading

You can have more than one constructor.

```cpp
class Timer {
public:
    Timer() : ticks_(0) {}
    explicit Timer(std::uint32_t ticks) : ticks_(ticks) {}

private:
    std::uint32_t ticks_;
};
```

This is useful, but do not create too many confusing options.

## Destructor

A destructor runs when object life ends.

```cpp
class LockGuard {
public:
    explicit LockGuard(Mutex& mutex) : mutex_(mutex)
    {
        mutex_.lock();
    }

    ~LockGuard()
    {
        mutex_.unlock();
    }

private:
    Mutex& mutex_;
};
```

This is a big C++ idea.
It gives automatic cleanup.

## When Destructor Runs

### Local object

Destructor runs when the scope ends.

### Static object

It lives for the whole program.

### Dynamic object

Destructor runs when `delete` is used.

In embedded code, many teams avoid or limit dynamic allocation.

## Order Of Member Initialization

This is very important:

members are initialized in the order they are written in the class, not in the order written in the initializer list.

Example:

```cpp
class Example {
public:
    Example() : b_(1), a_(b_) {}

private:
    int a_;
    int b_;
};
```

Here `a_` comes first in the class, so it is initialized first.
That can cause bugs.

Simple rule:

keep member order and initializer list order matching.

## In-Class Member Init

You can also set defaults where members are declared.

```cpp
class Counter {
private:
    int value_{0};
};
```

This keeps simple defaults easy to read.

## Copy And Why It Matters

Some objects are fine to copy.

Examples:

- config
- small value objects

Some should not be copied.

Examples:

- lock guard
- unique hardware owner
- file handle owner

If copying is wrong, block it.

```cpp
class CriticalSectionGuard {
public:
    CriticalSectionGuard(const CriticalSectionGuard&) = delete;
    CriticalSectionGuard& operator=(const CriticalSectionGuard&) = delete;
};
```

## `= delete` And `= default`

These are very useful.

### `= delete`

Stops unwanted use.

### `= default`

Asks compiler to use normal default behavior.

## Global Constructor Caution

In embedded systems, be careful with global objects that do real hardware work in constructors.

Ask:

- are clocks ready?
- is hardware ready?
- will this run before `main`?

Sometimes global config data is fine.
Hardware actions too early may not be fine.

## Rule Of Zero, Three, Five

You do not need deep theory first.

Simple meaning:

- if object owns something special, think carefully about copy and move
- if it does not, normal compiler defaults are often enough

## Common Mistakes

### Mistake 1

Using assignment in constructor body when initializer list should be used.

### Mistake 2

Forgetting `explicit`.

### Mistake 3

Ignoring copy behavior for resource-owning objects.

### Mistake 4

Doing dangerous hardware work in global constructors.

## Small Exercises

1. Convert one C `init` pattern into constructor style.
2. Mark which class should not be copyable.
3. Add `explicit` where needed.
4. Write one tiny cleanup type with destructor.

## End Of Chapter

Constructors and destructors are some of the biggest reasons C++ can be safer than C.

They connect:

- object creation with valid state
- object end with cleanup

That is a big step forward.
