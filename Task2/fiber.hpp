#ifndef FIBER_HPP
#define FIBER_HPP

#include "context.hpp" // Include context library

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

#endif // FIBER_HPP
