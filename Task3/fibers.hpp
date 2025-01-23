#ifndef FIBERS_HPP
#define FIBERS_HPP

#include "context.hpp"
#include <cstdint>

class Fiber
{
private:
    Context context_; // Context to manage RIP and RSP
    char *stack_;     // Memory for the fiber's stack
    void *data_;      // Pointer to data shared with the fiber

public:
    Fiber(void (*function)(), void *data = nullptr); // Constructor
    ~Fiber();                                        // Destructor

    Context *getContext(); // Returns the fiber's context
    void *getData() const; // Returns the fiber's associated data
};

#endif // FIBERS_HPP
