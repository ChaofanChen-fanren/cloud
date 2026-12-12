#include "TaskScheduler.h"

namespace cloud::net {

TaskScheduler::TaskScheduler(int id) : id_(id), is_running_(false) {
}

TaskScheduler::~TaskScheduler() {
}

void TaskScheduler::Start() {
    is_running_.store(true, std::memory_order_relaxed);
    while (is_running_.load(std::memory_order_relaxed)) {
        HandleEvent(0);
    }
}

void TaskScheduler::Stop() {
    is_running_.store(false, std::memory_order_relaxed);
}

} // namespace cloud::net
