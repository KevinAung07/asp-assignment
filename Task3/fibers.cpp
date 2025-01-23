#include "fibers.hpp"
#include <iostream>

Fiber::Fiber(void (*function)(), void *data) : data_(data)
{
    stack_ = new char[4096]; // Allocate memory for the stack
    uintptr_t sp = reinterpret_cast<uintptr_t>(stack_ + 4096);
    sp = (sp & ~0xF) - 128; // Align stack and account for red zone
    context_.rsp = reinterpret_cast<void *>(sp);
    context_.rip = reinterpret_cast<void *>(function); // Set function entry
}

Fiber::~Fiber()
{
    delete[] stack_; // Clean up stack memory
}

Context *Fiber::getContext()
{
    return &context_;
}

void *Fiber::getData() const
{
    return data_;
}
