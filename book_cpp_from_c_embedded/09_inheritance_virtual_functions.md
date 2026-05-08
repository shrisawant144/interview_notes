# 09 - Inheritance, Interfaces, Virtual Functions, And When To Avoid Them

## Why This Chapter Comes Later

Many C++ courses teach inheritance very early.
For embedded work, that is often not the best order.

First learn:

- classes
- constructors
- lifetime
- RAII
- composition

Then learn inheritance.

## What Is Inheritance

Inheritance means one type builds on another type.

```cpp
class Device {
public:
    void power_on();
};

class Sensor : public Device {
};
```

This says `Sensor` is also a `Device`.

## What Is A Virtual Function

A virtual function lets C++ choose the real function at runtime.

```cpp
class Sensor {
public:
    virtual ~Sensor() = default;
    virtual std::uint16_t read() = 0;
};

class AdcSensor : public Sensor {
public:
    std::uint16_t read() override
    {
        return 123;
    }
};
```

Use:

```cpp
void sample(Sensor& sensor)
{
    auto value = sensor.read();
    (void)value;
}
```

Now the real `read()` depends on the real object type.

## Abstract Class

If a class has a pure virtual function, you cannot make an object of that class directly.

```cpp
class Sensor {
public:
    virtual ~Sensor() = default;
    virtual std::uint16_t read() = 0;
};
```

This is often used as an interface.

## Why Virtual Destructor Matters

If you use a base class with virtual functions, the destructor is usually also virtual.

```cpp
class Interface {
public:
    virtual ~Interface() = default;
};
```

This makes cleanup safe when deleting through base pointer.

## Always Use `override`

```cpp
std::uint16_t read() override;
```

This helps the compiler catch mistakes.

## Cost Of Virtual Functions

Virtual functions are useful, but not free.

They can add:

- extra object data
- indirect calls
- some extra code and complexity

This does not mean "never use them".
It means "use them for a real reason".

## Good Reasons To Use Virtual Functions

- real runtime choice
- test doubles on host side
- clean interface between layers

Example:

- `IStorage` interface
- real flash storage on target
- fake memory storage in test

## Bad Reasons To Use Virtual Functions

- only because inheritance looks advanced
- only for code reuse
- when compile-time choice is enough

## Composition Vs Inheritance

### Inheritance example

```cpp
class Device {
public:
    virtual void init() = 0;
};

class Uart : public Device {
public:
    void init() override;
};
```

### Composition example

```cpp
class Uart {
public:
    void init();
};

class Console {
public:
    explicit Console(Uart& uart) : uart_(uart) {}

private:
    Uart& uart_;
};
```

If you do not need real substitution, composition is often simpler.

## Object Slicing

This is a classic problem.

```cpp
class Base {
public:
    int a{0};
};

class Derived : public Base {
public:
    int b{0};
};

Derived d;
Base base = d;
```

Here the `Derived` part is lost.
That is called slicing.

## When Virtual Interface Is Good In Embedded Code

A good example is host test support.

```cpp
class IUart {
public:
    virtual ~IUart() = default;
    virtual void write(std::uint8_t byte) = 0;
};
```

Then you can have:

- real target UART
- fake test UART

## Common Mistakes

### Mistake 1

Using inheritance for code reuse only.

### Mistake 2

Forgetting virtual destructor in interface-like base class.

### Mistake 3

Not using `override`.

### Mistake 4

Passing derived objects by value into base objects.

### Mistake 5

Using runtime polymorphism when compile-time choice would be enough.

## Small Exercises

1. Write one tiny interface for a UART-like output.
2. Make one real version and one fake test version.
3. Find one design where composition is better than inheritance.
4. Find one design where runtime choice is truly needed.

## End Of Chapter

Inheritance is a tool.
It is not the default answer.
Use it when you really need runtime substitution.
