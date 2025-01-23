#ifndef SCHEDULER_HPP
#define SCHEDULER_HPP

#include <deque>
#include "fiber.hpp"

class Scheduler
{
private:
    std::deque<Fiber *> fibers_; // Queue of fibers to execute
    Context main_context_;       // Scheduler's main context
    Fiber *current_fiber_;       // Currently executing fiber

public:
    Scheduler();
    ~Scheduler();

    // Add a fiber to the scheduler's queue
    void spawn(Fiber *fiber);

    // Execute all fibers in the queue
    void doIt();

    // Exit the currently running fiber
    void fiberExit();

    // Get the data of the currently running fiber
    void *getCurrentFiberData();
};

// Global scheduler instance
extern Scheduler scheduler;

#endif // SCHEDULER_HPP
