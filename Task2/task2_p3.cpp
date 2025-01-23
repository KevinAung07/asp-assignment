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
