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
