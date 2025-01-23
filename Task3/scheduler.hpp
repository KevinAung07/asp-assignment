#ifndef SCHEDULER_HPP
#define SCHEDULER_HPP

#include <deque>
#include "fibers.hpp"

class Scheduler
{
private:
    std::deque<Fiber *> queue_; // Queue of fibers to execute
    Context main_context_;      // Main scheduler context
    Fiber *current_fiber_;      // The currently running fiber

public:
    Scheduler();  // Constructor
    ~Scheduler(); // Destructor

    void spawn(Fiber *fiber); // Add a fiber to the queue
    void doIt();              // Run all fibers in the queue
    void fiberExit();         // Exit the current fiber
    void yield();             // Yield control back to the scheduler
    void *getData();          // Get data from the current fiber
};

#endif // SCHEDULER_HPP
