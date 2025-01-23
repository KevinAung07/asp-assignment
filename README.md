# Advanced System Programming Assignment

## Task1

### Overview

Task 1 demonstrates basic context switching in a C++ and assembly environment, simulating a simple fiber switching scenario. Context switching is a fundamental aspect of systems programming, allowing multiple execution contexts (like threads or fibers) to share a single CPU. In this task, we explore manual context switching using a custom Context structure and related assembly functions to switch between two simple functions mimicking fibers.

### Task 1: Context Switching (Part 1)

### How it works

- Context Saving: At the start of the program, the current execution context (which includes the CPU registers and the instruction pointer) is saved using get_context(&c). This allows the program to remember this exact point in its execution.
- Message Output and Conditional Re-entry: The program prints "a message" to the console. It then checks if the variable x is 0. If it is, x is incremented by 1, and the program uses set_context(&c) to jump back to the point where the context was saved, essentially starting over from that point.
- Loop and Exit: This process creates a loop because after set_context(&c) is called, the program execution returns to right after the context was saved, printing the message again. However, since x was incremented, when the check if (x == 0) is executed again, it fails, and the program exits the loop and then finishes.

### Code

The kye logic:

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

To complie and run the program

### Output

### Task 1 Context Switching (Part 2)

### How it works

### Code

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
