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
