#include "scheduler.hpp"

Scheduler::Scheduler() : current_fiber_(nullptr) {}

Scheduler::~Scheduler()
{
    while (!queue_.empty())
    {
        delete queue_.front();
        queue_.pop_front();
    }
}

void Scheduler::spawn(Fiber *fiber)
{
    queue_.push_back(fiber); // Add fiber to the queue
}

void Scheduler::doIt()
{
    get_context(&main_context_); // Save main context
    while (!queue_.empty())
    {
        current_fiber_ = queue_.front();
        queue_.pop_front();
        set_context(current_fiber_->getContext()); // Switch to fiber
    }
}

void Scheduler::fiberExit()
{
    set_context(&main_context_); // Return to main context
}

void Scheduler::yield()
{
    if (current_fiber_)
    {
        queue_.push_back(current_fiber_); // Move the current fiber to the back of the queue
        swap_context(current_fiber_->getContext(), &main_context_);
    }
}

void *Scheduler::getData()
{
    return current_fiber_ ? current_fiber_->getData() : nullptr;
}
