#include "fiber.hpp"
#include <cstdint>

Fiber::Fiber(void (*function)(), void *data) : data_(data)
{
    stack_ = new char[4096];                                   // Allocate stack memory
    uintptr_t sp = reinterpret_cast<uintptr_t>(stack_ + 4096); // Top of stack
    sp = (sp & ~0xF) - 128;                                    // Align to 16 bytes and account for the red zone
    context_.rsp = reinterpret_cast<void *>(sp);               // Set stack pointer
    context_.rip = reinterpret_cast<void *>(function);         // Set instruction pointer
}

Fiber::~Fiber()
{
    delete[] stack_; // Deallocate stack memory
}

Context *Fiber::getContext()
{
    return &context_; // Return fiber's context
}

void *Fiber::getData() const
{
    return data_; // Return associated data
}
