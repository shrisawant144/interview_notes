# 13 - Embedded Driver Case Studies And Design Patterns

## Why This Chapter Matters

This chapter shows how the ideas from earlier chapters look in real embedded-style examples.

The goal is not one perfect design.
The goal is to show how to think.

## Case 1: LED Driver

### C style

```c
typedef struct {
    uint8_t pin;
} led_t;

void led_init(led_t *led, uint8_t pin);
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
    void toggle();

private:
    std::uint8_t pin_;
};
```

Why this is better:

- object gets its identity at creation
- API is smaller and cleaner
- data can stay private

## Case 2: UART With Config

```cpp
enum class Parity : std::uint8_t {
    none,
    even,
    odd
};

struct UartConfig {
    std::uint32_t baud_rate;
    Parity parity;
};

class Uart {
public:
    explicit Uart(UartConfig config)
        : config_(config)
    {
    }

    void write_byte(std::uint8_t byte);
    bool tx_ready() const;

private:
    UartConfig config_;
};
```

Why this works well:

- config is named
- parity is type-safe
- read-only check can be `const`

## Case 3: Critical Section Guard

```cpp
class CriticalSectionGuard {
public:
    CriticalSectionGuard()
    {
        disable_interrupts();
    }

    ~CriticalSectionGuard()
    {
        enable_interrupts();
    }

    CriticalSectionGuard(const CriticalSectionGuard&) = delete;
    CriticalSectionGuard& operator=(const CriticalSectionGuard&) = delete;
};
```

Why this is a great early RAII example:

- very small
- very useful
- easy to understand

## Case 4: I2C Device On Top Of Bus

```cpp
class I2cBus {
public:
    bool write(std::uint8_t address, const std::uint8_t* data, std::size_t size);
    bool read(std::uint8_t address, std::uint8_t* data, std::size_t size);
};

class Eeprom {
public:
    explicit Eeprom(I2cBus& bus, std::uint8_t address)
        : bus_(bus), address_(address)
    {
    }

    bool write_byte(std::uint16_t mem_address, std::uint8_t value);
    bool read_byte(std::uint16_t mem_address, std::uint8_t& value) const;

private:
    I2cBus& bus_;
    std::uint8_t address_;
};
```

Design lesson:

- bus is required, so use reference
- device owns its address value
- bus code and device code stay separate

## Case 5: Circular Buffer Template

```cpp
template <typename T, std::size_t Capacity>
class CircularBuffer {
public:
    bool push(const T& value);
    bool pop(T& out);
    bool empty() const;
    bool full() const;

private:
    T data_[Capacity];
    std::size_t head_{0};
    std::size_t tail_{0};
    std::size_t size_{0};
};
```

Why it is good:

- size is fixed
- no heap
- reusable
- close to real firmware use

## Case 6: State Machine Class

```cpp
enum class State : std::uint8_t {
    idle,
    arming,
    active,
    fault
};

class Controller {
public:
    void tick();

    State state() const
    {
        return state_;
    }

private:
    State state_{State::idle};
};
```

Why this helps:

- state is typed
- state logic can stay in one place
- random integers do not represent state anymore

## Case 7: Linux-Side Handle Wrapper

```cpp
class FileDescriptor {
public:
    explicit FileDescriptor(int fd) : fd_(fd) {}

    ~FileDescriptor()
    {
        if (fd_ >= 0) {
            close(fd_);
        }
    }

    FileDescriptor(const FileDescriptor&) = delete;
    FileDescriptor& operator=(const FileDescriptor&) = delete;

private:
    int fd_;
};
```

This is the same lesson again:

- resource gets wrapped
- cleanup becomes automatic

## Simple Design Patterns To Remember

### Pattern 1

Config struct plus working class.

### Pattern 2

Required dependency by reference.

### Pattern 3

Optional dependency by pointer.

### Pattern 4

Fixed-size template.

### Pattern 5

RAII guard.

## Good Way To Convert Old C Code

1. find the main data type
2. find what must be valid after setup
3. turn that into constructor rules
4. hide fields that should not be open
5. move related functions into the class
6. add `enum class` for states and modes
7. add RAII where cleanup pairs exist

## Common Mistakes

### Mistake 1

Changing only syntax, not design.

### Mistake 2

Using inheritance too early.

### Mistake 3

Keeping too much state public.

### Mistake 4

Forgetting lifetime rules for references.

## Small Exercises

1. Convert one GPIO or UART module to a class.
2. Add one config struct.
3. Add one RAII guard.
4. Add one fixed-size template buffer.

## End Of Chapter

This is the bridge from theory to real firmware code.
