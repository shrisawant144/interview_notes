# 01 - Mindset Shift: From C To Embedded C++

## Why This Chapter Matters

If you already know C, C++ feels strange for one big reason:

some parts look almost the same, but the thinking is not the same.

You see code like this:

```cpp
int x = 10;
if (x > 5) {
}
for (int i = 0; i < 10; ++i) {
}
```

and your brain says:

`This is C.`

That feeling is normal.
But it is only partly true.

## The Big Idea

C usually thinks like this:

- data
- functions
- manual control

C++ also thinks about:

- types
- object state
- lifetime
- ownership
- safety through design

So the right mindset is:

`Use your C knowledge, but also learn the C++ way of designing code.`

## Do Not Learn C++ In Two Wrong Ways

### Wrong way 1

Learn everything from zero like you do not know programming.

This wastes time because you already know:

- loops
- conditions
- functions
- arrays
- pointers
- structs

### Wrong way 2

Write normal C code inside `.cpp` files and call it C++.

This also wastes time because you miss what C++ gives you:

- better type safety
- safer initialization
- cleaner APIs
- automatic cleanup

## What From C Still Helps A Lot

Your C knowledge is still very useful.

Keep these skills:

- integer types
- bit operations
- pointers
- arrays
- memory layout
- alignment
- register access
- interrupts
- build and linker basics

These are still important in embedded C++.

## What Must Change In Your Thinking

Some C habits are useful in C, but weak in C++.

### Habit 1: Create first, init later

C style:

```c
uart_t uart;
uart_init(&uart, 115200);
```

Problem:

- object exists first
- valid state comes later
- caller can forget `init`

C++ style:

```cpp
Uart uart(115200);
```

This is better because creation and setup happen together.

### Habit 2: Keep data open

In C, many structs are open and public.

In C++, if all data is open, the type cannot protect itself well.

### Habit 3: Use pointers for everything

In C, pointers do many jobs.

In C++, you also have:

- references
- values
- RAII objects

### Habit 4: Cleanup depends on memory

C style:

```c
lock();

if (error) {
    unlock();
    return;
}

unlock();
```

C++ style:

```cpp
LockGuard guard(lockable);

if (error) {
    return;
}
```

Cleanup becomes automatic.

## What C++ Should Give You In Embedded Work

You do not want C++ just because it looks advanced.
You want it because it can help you write better firmware code.

Good reasons to use C++ in embedded:

- safer types
- cleaner driver design
- less invalid state
- compile-time checks
- automatic cleanup
- fixed-size reusable code

Bad reasons to use C++:

- to look modern
- to hide cost
- to use big features you cannot debug on target

## The Main Difference In One Example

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

private:
    std::uint8_t pin_;
};
```

The deep change is not only syntax.

The change is this:

- C: data is separate, functions work on it
- C++: data and behavior live together in one type

## Embedded C++ Is Not Desktop C++

For your use case, do not start with heavy ideas like:

- lots of heap allocation
- complex STL
- exceptions everywhere
- class hierarchies everywhere

Start with:

- classes
- constructors
- destructors
- references
- `const`
- `enum class`
- `constexpr`
- RAII
- simple templates

## A Simple Learning Order

Best order for you:

1. references
2. `const`
3. classes
4. constructors
5. destructors
6. RAII
7. namespaces
8. `enum class`
9. `constexpr`
10. composition
11. simple templates
12. inheritance and virtual functions later

This order fits embedded work better.

## A Good Question To Ask For Every C++ Feature

When you learn a topic, ask:

1. What problem does this solve in C?
2. How would I do it in C?
3. What does C++ do better here?
4. What is the embedded risk?
5. Can I make one small driver-style example?

Example for constructor:

- C problem: caller may forget `init`
- C++ help: constructor sets valid state at creation
- embedded risk: global startup order
- practice: `Led`, `Uart`, `Timer`

## What Good Embedded C++ Looks Like

Good embedded C++ is usually:

- simple
- clear
- fixed-size where possible
- low-heap or no-heap
- type-safe
- easy to debug
- honest about cost

## Common Mistakes

### Mistake 1

Thinking C++ is only C with classes.

### Mistake 2

Jumping into advanced features before learning lifetime and initialization.

### Mistake 3

Using classes but still leaving lots of invalid states possible.

### Mistake 4

Believing every modern-looking feature is good for firmware.

## Small Exercises

1. Take one old C driver and write what must be true after `init`.
2. Think how a constructor could make that true right away.
3. Find one place in old C code where cleanup can be forgotten.
4. Think if RAII can solve it.

## End Of Chapter

You do not need to stop thinking like a low-level engineer.

You only need to add one more layer:

`type and lifetime thinking`

That is the real start of good embedded C++.
