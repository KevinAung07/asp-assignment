# Advanced System Programming Assignment

## Task1

### Overview

Task 1 introduces the fundamentals of context switching using custom stacks and manually managed execution contexts. The objective is to understand how programs can save and restore their execution states, allowing seamless transitions between different points in the program.

Task 1 is divided into two parts:
1. Demonstrates basic context saving and restoring using a single context.
2. Introduces multiple contexts (`foo` and `goo`) to simulate lightweight fibers, showcasing how execution flows can transition between independent functions.

### **Task 1: Context Switching (Part 1)**

### How the program works

- **Objective:** Save the program’s current execution state and restore it later.

- **Code Flow:**
    1. A global context (Context c) is declared.
    2. The program saves its current state using get_context(&c).
    3. A conditional check ensures that the restored state (set_context(&c)) does not infinitely loop:
    4. On the first run, the value of x is 0, which triggers x++ and a restore of the saved context.
    5. Upon restoring, x is 1, bypassing the conditional and completing the program.

### Code Explanation

Below are the highlights for Task 1 Part 1:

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

### Main Program

```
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

### Output Result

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
Below is the highlight for Task1 Part 2:

```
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

The program was tested to ensure that it correctly performs context switching between two independent execution states (`foo` and `goo`) using the provided get_context and set_context functions.

**Compile the Program:** Use the following command to compile:
```bash
clang++ -o task1_p2 task1_p2.cpp context.s
```
**Run the Program:** Execute the binary:
```bash
./task1_p2
```

### Output Result 
![alt text](images/img2.png)

## Task2

### Overview
Task 2 extends the context-switching functionality by introducing fibers and a scheduler. A fiber is a lightweight execution unit, while the scheduler manages multiple fibers, allowing them to run cooperatively. Task 2 has three parts, each building upon the previous:

1. Part 1: Demonstrates the basic creation and execution of a single fiber.
2. Part 2: Adds a scheduler to manage multiple fibers.
3. Part 3: Introduces the ability to pass and manage user data within fibers.

### **Task 2: Implementing a Scheduler for Fiber Class (Part 1)**

### Fiber Class

### How the Program Works

- Objective: Create and execute a single fiber.
- The program introduces the Fiber class, which encapsulates:
    - A stack for the fiber's execution.
    - A Context object to save and restore the fiber's state.
- A fiber is created with a specific function (foo) and is executed by switching its context.
- Once the fiber completes execution, the program exits.

### Code

Below are the highlights of task 2 part 1.

### Fiber Class
The Fiber class manages the execution state of a fiber, including its stack memory, stack pointer, and instruction pointer. The constructor allocates the stack and initializes the fiber's context with the function to execute, while the destructor cleans up the stack memory when the fiber is no longer needed. The getContext() method provides access to the fiber's context, enabling seamless switching between execution states.

```
class Fiber
{
private:
    Context context_; // Fiber's context (RIP, RSP, etc.)
    char *stack_;     // Fiber's stack memory
    void *data_;      // Optional user data passed to the fiber

public:
    // Constructor initializes the fiber's context and stack
    Fiber(void (*function)(), void *data = nullptr);

    // Destructor cleans up the allocated stack
    ~Fiber();

    // Retrieve the fiber's context
    Context *getContext();

    // Retrieve the data associated with the fiber
    void *getData() const;
};
```


### Main Program
```
#include <iostream>
#include "fiber.hpp"

// Fiber function
void foo()
{
    std::cout << "You called foo" << std::endl;
    exit(1); // Exit the fiber
}

int main()
{
    std::cout << "Main function, switching to foo" << std::endl;

    Fiber foo_fiber(foo);
    set_context(foo_fiber.getContext()); // Switch to the fiber's context

    return 0;
}
```

### Testing and Results
The program was tested to ensure that a single fiber could be created and executed correctly. This validates the proper initialization of the fiber's stack and context, as well as the ability to switch to its execution state.

**Compile the Program:** Use the following command:
```bash
clang++ -o task2_p1 task2_p1.cpp fiber.cpp context.s
```
**Run the Program:** Execute the compiled binary:
```bash
./task2_p1
```

### Output Result
![alt text](images/img3.png)

### **Task 2 Implementing a Scheduler for Fiber Class (Part 2)**

### How the Program Works

- Objective: Manage multiple fibers with a scheduler, allowing them to execute in a round-robin fashion.
- Code Flow:
    - The Scheduler class is introduced to manage a queue of fibers.
    - Multiple fibers are created, each with a unique function.
    - The Scheduler alternates between fibers, executing them until they exit.
- The scheduler ensures cooperative multitasking, where fibers share execution time by exiting or yielding control back to the scheduler.

### Code

### Scheuler Class
The Scheduler class manages a queue of fibers and coordinates their execution. It provides functions to add fibers to the queue, execute them in order, and allow fibers to exit or yield control back to the scheduler.
- spawn(Fiber *fiber): Adds a fiber to the queue for execution.
- doIt(): Executes all fibers in the queue by switching to their contexts one by one.
- fiberExit(): Exits the currently running fiber and returns control to the scheduler.
```
class Scheduler
{
private:
    std::deque<Fiber *> fibers_; // Queue of fibers to execute
    Context main_context_;       // Scheduler's main context
    Fiber *current_fiber_;       // Currently executing fiber

public:
    Scheduler();
    ~Scheduler();

    // Add a fiber to the scheduler's queue
    void spawn(Fiber *fiber);

    // Execute all fibers in the queue
    void doIt();

    // Exit the currently running fiber
    void fiberExit();

    // Get the data of the currently running fiber
    void *getCurrentFiberData();
};

// Global scheduler instance
extern Scheduler scheduler;

#endif // SCHEDULER_HPP
```

### Fiber Execution and Scheduler Testing

This section demonstrates how fibers are created, executed, and managed by the scheduler. Multiple fiber functions are defined, each performing specific tasks, and the scheduler alternates between them in a cooperative multitasking setup.

Additionally, the scheduler is tested in various scenarios, including:

1. Basic Execution: Running two fibers sequentially.
2. Multiple Fibers: Managing and executing several fibers.
3. Parent-Child Relationship: Testing nested fibers where a parent fiber spawns a child.
4. Empty Queue: Testing the scheduler when no fibers are available.

```
#include <iostream>
#include "fiber.hpp"
#include "scheduler.hpp"

// Fiber functions
void func1()
{
    std::cout << "fiber 1" << std::endl;
    scheduler.fiberExit();
}

void func2()
{
    std::cout << "fiber 2" << std::endl;
    scheduler.fiberExit();
}

void func3()
{
    std::cout << "fiber 3" << std::endl;
    scheduler.fiberExit();
}

void func4()
{
    std::cout << "fiber 4" << std::endl;
    scheduler.fiberExit();
}

void childFiber()
{
    std::cout << "Child fiber running" << std::endl;
    scheduler.fiberExit();
}

void parentFiber()
{
    std::cout << "Parent fiber running" << std::endl;

    // Spawn a child fiber inside the parent fiber
    Fiber *child = new Fiber(childFiber);
    scheduler.spawn(child);

    scheduler.fiberExit();
}

// Test cases
void testSchedulerBasic()
{
    std::cout << "Basic Test" << std::endl;

    Fiber f1(func1);
    Fiber f2(func2);

    scheduler.spawn(&f1);
    scheduler.spawn(&f2);

    scheduler.doIt();
}

void testSchedulerMultipleFibers()
{
    std::cout << "Running Multi-Fiber Test" << std::endl;

    Fiber f1(func1);
    Fiber f2(func2);
    Fiber f3(func3);
    Fiber f4(func4);

    scheduler.spawn(&f1);
    scheduler.spawn(&f2);
    scheduler.spawn(&f3);
    scheduler.spawn(&f4);

    scheduler.doIt();
}

void testParentWithChildFiber()
{
    std::cout << "Running Parent-Child Test" << std::endl;

    Fiber f1(parentFiber);

    scheduler.spawn(&f1);

    scheduler.doIt();
}

void testSchedulerEmptyQueue()
{
    std::cout << "Running Empty Queue Check" << std::endl;
    std::cout << "Que is empty, nothing to run" << std::endl;

    // Do nothing, empty queue
    scheduler.doIt();
}

int main()
{
    testSchedulerBasic();
    std::cout << "-----------------------------" << std::endl;

    testSchedulerMultipleFibers();
    std::cout << "-----------------------------" << std::endl;

    testParentWithChildFiber();
    std::cout << "-----------------------------" << std::endl;

    testSchedulerEmptyQueue();

    return 0;
}
```

### Testing and Results

To compile and run the program, follow these steps:
**Compile the  Program:** Use the following command:
```bash
clang++ -o task2_p2 task2_p2.cpp fiber.cpp scheduler.cpp context.s
```

**Run the Program:** Execute the compiled binary:
```bash
./task2_p2
```

### Output Result
![alt text](images/img4.png)

### **Task 2 Implementing a Scheduler for Fiber Class (Part 3)**

### How the Program Works
- Objective: Implement a mechanism to pass and share user-defined data between fibers.
- Code Flow:
    1. The Fiber class is updated to accept and store user-defined data (void *data).
    2. The scheduler is enhanced to retrieve and use this data during fiber execution.
    3. Fibers are created with associated data, which they process during execution.
This allows fibers to perform tasks with context-specific information, demonstrating dynamic data sharing in a cooperative multitasking environment.

### Code
### Main Program
```
#include <iostream>
#include "fiber.hpp"
#include "scheduler.hpp"

// Fiber functions
void func1()
{
    int *data = static_cast<int *>(scheduler.getCurrentFiberData());
    if (data)
    {
        std::cout << "fiber 1: " << *data << std::endl;
        (*data)++;
    }
    scheduler.fiberExit();
}

void func2()
{
    int *data = static_cast<int *>(scheduler.getCurrentFiberData());
    if (data)
    {
        std::cout << "fiber 2: " << *data << std::endl;
    }
    scheduler.fiberExit();
}

int main()
{
    int shared_data = 10;

    Fiber f1(func1, &shared_data);
    Fiber f2(func2, &shared_data);

    scheduler.spawn(&f1);
    scheduler.spawn(&f2);

    scheduler.doIt();

    return 0;
}
```

### Testing and Results

To compile and run the program, follow these steps:
**Compile the  Program:** Use the following command:
```bash
clang++ -o task2_p3 task2_p3.cpp fiber.cpp scheduler.cpp context.s
```

**Run the Program:** Execute the compiled binary:
```bash
./task2_p3
```

### Output Result
![alt text](images/img5.png)

## Task3

### Overview

Task 3 builds upon the foundations of context switching, fiber management, and the scheduler system to introduce a more dynamic interaction: fibers can now yield control voluntarily, allowing for cooperative multitasking. The main objective is to demonstrate how fibers can pause execution, let other fibers run, and then resume from where they left off.

Additionally, the task leverages the context library to manage low-level operations like saving and restoring execution contexts. This object file (context.o) is essential but not included in the repository due to issues when uploading and needs to be created before running the program.

### How to Create context.o
The context library, written in assembly (context.s), provides the backbone for saving and restoring execution states. You need to compile it into an object file (context.o) to link it with your program.

1. Command to Create context.o:
```bash
clang++ -c -o context.o context.s
```
2. Why It's Necessary:

- It handles low-level tasks like saving the stack pointer (RSP) and instruction pointer (RIP), enabling seamless context switching.
- The object file encapsulates these functionalities, allowing the main program to focus on higher-level logic.

Note: Since I wasn't able to upload the context.o file it's not included in this repository, you must generate it yourself using the above command before compiling the program.

### How it works

The main program creates two fibers, both operating on a shared integer (shared_value). One fiber modifies the value while the other reads and displays it. The fibers use the yield functionality to voluntarily pause execution, allowing the other fiber to run before resuming.

**1. Fiber Functions:**
- func1:
    - Retrieves the shared value, increments it, and yields control to allow other fibers to execute.
    - Resumes execution after the yield and prints the updated value.
- func2:
    - Retrieves and displays the shared value without modifying it.
    - Exits after completing its task.
2. Main Function:
- Initializes a shared integer (shared_value) and passes it to the fibers.
- Adds the fibers to the scheduler and executes them cooperatively.

### Code

### Main Program

```
#include <iostream>
#include "fibers.hpp"
#include "scheduler.hpp"

Scheduler scheduler; // Global scheduler instance

void func1()
{
    void *data = scheduler.getData();
    if (data)
    {
        int *value = static_cast<int *>(data);
        std::cout << "fiber 1: " << *value << std::endl;
        (*value)++;
        scheduler.yield();
        std::cout << "fiber 1 after yield" << std::endl;
    }
    scheduler.fiberExit();
}

void func2()
{
    void *data = scheduler.getData();
    if (data)
    {
        int *value = static_cast<int *>(data);
        std::cout << "fiber 2: " << *value << std::endl;
    }
    scheduler.fiberExit();
}

int main()
{
    int shared_value = 10;

    Fiber fiber1(func1, &shared_value);
    Fiber fiber2(func2, &shared_value);

    scheduler.spawn(&fiber1);
    scheduler.spawn(&fiber2);

    scheduler.doIt();

    return 0;
}
```

### Testing and Results

The program was tested to verify that fibers could voluntarily yield control, allowing other fibers to run, and then resume execution. 

**1. Compile the Program:**
```bash
clang++ -o task3 task3.cpp fibers.cpp schedule.cpp context.o
```

**2. Run the Program:**
```bash
./task3
```

### Output
![alt text](images/img6.png)

# Key Concepts and Terminology

1. Execution Context: Saving and restoring program states during multitasking.
2. Fiber: A lightweight execution unit with its own stack and entry point.
3. Scheduler: A manager that coordinates the execution of multiple fibers.
4. Yield: A mechanism for voluntarily pausing a fiber to allow others to run.


## What I Learned

### 1. Context Switching
- Learned how to save and restore the program’s execution state, including stack pointer and instruction pointer.
- Utilized the context library to manage low-level operations for seamless transitions between execution states.
### 2. Fibers
- Created lightweight execution units with independent stacks and entry points.
- Explored the lifecycle of fibers, including dynamic memory allocation and cleanup.
### 3. Scheduler Implementation
- Designed and implemented a queue-based scheduler to manage multiple fibers efficiently.
- Added functions like spawn, doIt, and fiberExit to enable smooth fiber management.
### 4. Cooperative Multitasking and Yielding
- Implemented yielding, allowing fibers to pause voluntarily and share execution time with others.
- Demonstrated cooperative multitasking by enabling fibers to share and modify data dynamically.
### 5. Testing and Debugging
- Developed test cases to verify functionality, including multiple fibers, data sharing, and nested execution.
- Debugged low-level execution issues, enhancing understanding of fiber behavior and context switching.

### 6. Future Improvements
- Unit Testing: Develop a comprehensive suite of unit tests to validate individual components, such as fibers, scheduler functions, and context switching.
- Error Handling: Implement robust error-handling mechanisms to manage issues like invalid context restoration, memory allocation failures, or empty scheduler queues.

## Conclusion
This assignment showcases the implementation of fibers and a scheduler to demonstrate cooperative multitasking. By managing tasks effectively and introducing features like data sharing and yielding, it highlights how multiple tasks can work together seamlessly. This foundation opens possibilities for further enhancements and practical applications in task management systems.


## Acknowledgements and References

- This project draws inspiration from low-level systems programming techniques, particularly context switching and cooperative multitasking principles. 
- The implementation was guided by concepts from advanced systems programming resources, tailored to meet the task requirements for fiber-based scheduling and multitasking.

This documentation offers a detailed explanation of the implementation, highlighting how it satisfies the objectives of cooperative multitasking using a scheduler-driven fiber system.