# Advanced System Programming Assignment

## Task1

### Overview

Task 1 introduces the fundamentals of context switching using custom stacks and manually managed execution contexts. The objective is to understand how programs can save and restore their execution states, allowing seamless transitions between different points in the program.

Task 1 is divided into two parts:
1. Demonstrates basic context saving and restoring using a single context.
2. Introduces multiple contexts (`foo` and `goo`) to simulate lightweight fibers, showcasing how execution flows can transition between independent functions.

### **Task 1: Context Switching (Part 1)**

### Context Library
The context library, provided by the lecturer, is a low-level module that enables saving and restoring the program’s execution state. It forms the backbone of tasks like context switching and fiber management, handling operations at the CPU level.

```bash
#pragma once

struct Context
{
    void *rip, *rsp;
    void *rbx, *rbp, *r12, *r13, *r14, *r15;
};

extern "C" int get_context(Context *c);
extern "C" void set_context(Context *c);
extern "C" void swap_context(Context *out, Context *in);
```

### How the program works

- **Objective:** Save the program’s current execution state and restore it later.

- **Code Flow:**
    1. A global context (Context c) is declared.
    2. The program saves its current state using get_context(&c).
    3. A conditional check ensures that the restored state (set_context(&c)) does not infinitely loop:
    4. On the first run, the value of x is 0, which triggers x++ and a restore of the saved context.
    5. Upon restoring, x is 1, bypassing the conditional and completing the program.

### Code Explanation

Below is the key logic for Task 1 Part 1:

```bash
#include <iostream>
#include "context.hpp" // Include context library

volatile int x = 0; // Prevent compiler optimization
Context c;

int main()
{

    x = 0;

    get_context(&c); // Save the current context

    std::cout << "a message " << std::endl;

    if (x == 0)
    {
        x++; // Increment x by 1

        set_context(&c); // Restore context and re-enter
    }
    return 0
```

### Testing and Results
The program was tested to verify that it correctly saves and restores its execution state using get_context and set_context.

**Compile the Program:** Use the following command to compile:
```bash
clang++ -o task1_p1 task1_p1.cpp context.s
```
**Run the Program:** Execute the binary:
```bash
./task1_p1
```

### Expected Output

![alt text](images/img1.png)

### **Task 1 Context Switching (Part 2)

### How the program works

- Objective: Simulate basic fiber-like behavior by switching between two independent contexts (foo and goo).
- Code Flow:
    1. Two contexts (context_foo and context_goo) are declared to represent independent execution flows.
    2. Separate stacks are created for each context (stack_foo and stack_goo).
    3. Each context’s instruction pointer (RIP) is set to its respective function (foo or goo).
    4. The program starts with context_foo, which:
        - Prints "You called foo."
        - Switches to context_goo using set_context.
    5. context_goo then:
        - Prints "You called goo."
        - Terminates the program.

### Code
Below is the key logic for Task1 Part 2:
```bash
#include <iostream>
#include <cstdint>
#include "context.hpp" // Include the context header file

// Declare contexts for foo and goo
Context context_foo;
Context context_goo;

// Function to simulate the 'foo' fiber
void foo()
{
    std::cout << "You called foo" << std::endl;
    // Switch to 'goo' context
    set_context(&context_goo);
}

// Function to simulate the 'goo' fiber
void goo()
{
    std::cout << "You called goo" << std::endl;
    // Exit program after completing 'goo'
    exit(0);
}

int main()
{
    constexpr size_t STACK_SIZE = 4096; // Define a single stack size constant
    // Create separate stacks for 'foo' and 'goo' using the shared STACK_SIZE
    char stack_foo[STACK_SIZE];
    char stack_goo[STACK_SIZE];

    // Initialize stack pointers (top of each stack)
    uintptr_t sp_foo = reinterpret_cast<uintptr_t>(stack_foo) + STACK_SIZE;
    uintptr_t sp_goo = reinterpret_cast<uintptr_t>(stack_goo) + STACK_SIZE;

    // Align the stack pointers to 16 bytes and subtract space for the red zone
    sp_foo = (sp_foo & ~0xF) - 128;
    sp_goo = (sp_goo & ~0xF) - 128;

    // Assign instruction and stack pointers for the 'foo' context
    context_foo.rip = reinterpret_cast<void *>(foo);    // Function pointer for foo
    context_foo.rsp = reinterpret_cast<void *>(sp_foo); // Top of aligned stack for foo

    // Assign instruction and stack pointers for the 'goo' context
    context_goo.rip = reinterpret_cast<void *>(goo);    // Function pointer for goo
    context_goo.rsp = reinterpret_cast<void *>(sp_goo); // Top of aligned stack for goo

    // Print initial message before switching context
    std::cout << "Main function, starting fibers" << std::endl;

    // Start execution with the 'foo' context
    set_context(&context_foo);

    return 0;
}

```
### Testing and Results

### Output

## Task2

### Overview

### Task 2: Implementing a Scheduler for Fiber Class (Part 1)

### How it works

### Code

### Testing and Results

### Output

### Task 2 Implementing a Scheduler for Fiber Class (Part 1)

### How it works

### Code

### Testing and Results

### Output

### Task 2: Context Switching (Part 2)

### How it works

### Code

### Testing and Results

### Output

### Task 2 Implementing a Scheduler for Fiber Class (Part 3)

### How it works

### Code

### Testing and Results

### Output

## Task3

### Overview

### How it works

### Code

### Testing and Results

### Output
