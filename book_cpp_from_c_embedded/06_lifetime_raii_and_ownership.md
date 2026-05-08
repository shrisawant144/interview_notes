# 06 - Lifetime, Scope, RAII, And Ownership Thinking

## Why This Chapter Matters

A lot of C bugs are really lifetime bugs.

Examples:

- using an object before setup
- forgetting cleanup
- cleaning up twice
- keeping pointer or reference to a dead object

C++ helps a lot here.
But first you must understand lifetime clearly.

## Scope And Lifetime

These words are related, but not the same.

### Scope

Scope means where a name can be seen in code.

### Lifetime

Lifetime means how long the object really exists.

For many local variables, these feel similar.
But they are still different ideas.

## Main Storage Types

### Automatic storage

This means local variables inside a block.

```cpp
void work()
{
    int x = 0;
}
```

`x` is created when the block starts.
It dies when the block ends.

### Static storage

These objects live for the whole program.

Examples:

- global objects
- `static` local objects
- static data members

### Dynamic storage

These objects are made with `new`.
They die with `delete`.

Many embedded projects avoid this or use it very carefully.

## What Is RAII

RAII means:

`Resource Acquisition Is Initialization`

Simple meaning:

- get the resource in constructor
- release the resource in destructor
- let scope control cleanup

This is not only for memory.
It also works for:

- mutex locks
- file handles
- sockets
- interrupt disable guards
- temporary hardware states

## A Simple RAII Example

### Manual C style

```c
lock_mutex(&m);

if (error) {
    unlock_mutex(&m);
    return;
}

unlock_mutex(&m);
```

### RAII style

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

    LockGuard(const LockGuard&) = delete;
    LockGuard& operator=(const LockGuard&) = delete;

private:
    Mutex& mutex_;
};
```

Use:

```cpp
void work(Mutex& mutex)
{
    LockGuard guard(mutex);

    if (error_condition()) {
        return;
    }
}
```

Now cleanup happens automatically.

## Why RAII Is Great For Firmware

Firmware often has many early exits.

Examples:

- timeout
- bad state
- busy hardware
- full buffer
- communication error

When you have many exits, manual cleanup is easy to forget.
RAII solves that.

## Critical Section Guard Example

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

Use:

```cpp
void update_shared_state()
{
    CriticalSectionGuard guard;

    if (bad_state()) {
        return;
    }

    // protected code
}
```

## What Is Ownership

Ownership means:

`Who is responsible for this thing?`

For example:

- who closes the file?
- who unlocks the lock?
- who frees the memory?
- who ends the hardware session?

In C, this is often kept only in comments or team habit.

In C++, types can show it more clearly.

## Owning And Non-Owning

### Owning by value

```cpp
class Packet {
private:
    Header header_;
};
```

This object owns `header_`.

### Non-owning reference

```cpp
class Sensor {
public:
    explicit Sensor(I2cBus& bus) : bus_(bus) {}

private:
    I2cBus& bus_;
};
```

This does not own the bus.
The bus must stay alive longer.

### Non-owning pointer

```cpp
class Device {
private:
    Logger* logger_;
};
```

This may mean optional non-owning relation.

## Lifetime Rules Still Matter

This code is bad if `Sensor` stores a reference:

```cpp
Sensor make_sensor()
{
    I2cBus bus;
    return Sensor(bus);
}
```

Why bad?

Because `bus` dies when the function ends.
The returned `Sensor` keeps a dead reference.

So always ask:

- who owns this object?
- who must live longer?

## Stack Objects Are Very Useful

One great part of C++ is this:

local objects can clean themselves up automatically.

That gives you:

- simple code
- safer cleanup
- smaller bug chance

This is very good for embedded work.

## Keep Scope Small

Try to keep guard objects in small scopes.

Good:

- lock only when needed
- unlock as soon as the job is done

Bad:

- lock too early
- keep lock active for too long

This matters for timing and safety.

## RAII Is Also Useful On Linux Side

The same idea helps in host tools too.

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

Same idea:

- get resource
- clean resource automatically

## Common Mistakes

### Mistake 1

Keeping references to short-life objects.

### Mistake 2

Not knowing who owns a resource.

### Mistake 3

Thinking RAII is only for memory.

### Mistake 4

Making protected scope too large.

## Small Exercises

1. Find three places in your old code with get/release pairs.
2. Convert one pair into an RAII class.
3. Write which object owns what in one small design.
4. Find one pointer or reference that can become invalid too early.

## End Of Chapter

One deep rule of C++ is this:

`Lifetime is design.`

If lifetime is clear, code becomes much safer.
