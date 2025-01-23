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
