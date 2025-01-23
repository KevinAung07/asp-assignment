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
    return 0;
}
