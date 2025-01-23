#include "scheduler.hpp"
#include <iostream>

Scheduler scheduler; // Global scheduler instance

Scheduler::Scheduler() : current_fiber_(nullptr) {}

Scheduler::~Scheduler()
{
    for (Fiber *fiber : fibers_)
    {
        delete fiber; // Clean up fibers in the queue
    }
}

void Scheduler::spawn(Fiber *fiber)
{
    fibers_.push_back(fiber); // Add fiber to the queue
}

void Scheduler::doIt()
{
    get_context(&main_context_); // Save the main context
    while (!fibers_.empty())
    {
        current_fiber_ = fibers_.front();
        fibers_.pop_front();                       // Dequeue the next fiber
        set_context(current_fiber_->getContext()); // Switch to the fiber's context
    }
}

void Scheduler::fiberExit()
{
    set_context(&main_context_); // Return control to the scheduler
}

void *Scheduler::getCurrentFiberData()
{
    return current_fiber_ ? current_fiber_->getData() : nullptr;
}
