#include "EventLoop.h"
#include "EpollTaskScheduler.h"

namespace cloud::net {
EventLoop::EventLoop(uint32_t num_threads) : current_id_(0), num_threads_(num_threads), is_running_(false) {
    if (num_threads_ <= 0) {
        num_threads_ = 1;
    }
}

EventLoop::~EventLoop() {
    this->Stop();
}

std::shared_ptr<TaskScheduler> EventLoop::GetTaskSchedluer() {
    if (task_schedulers_.empty()) {
        return nullptr;
    }
    auto scheduler = task_schedulers_.at(current_id_);
    current_id_ = (current_id_ + 1) % task_schedulers_.size();
    return scheduler;
}

void EventLoop::UpdateChannel(ChannelPtr channel) {
    if (task_schedulers_.size() > 0) {
        task_schedulers_[0]->UpdateChannel(channel);
    }
}

void EventLoop::RemoveChannel(ChannelPtr &channel) {
    if (task_schedulers_.size() > 0) {
        task_schedulers_[0]->RemoveChannel(channel);
    }
}

void EventLoop::Start() {
    if (is_running_) {
        return;
    }

    is_running_ = true;
    task_schedulers_.reserve(num_threads_);
    threads_.reserve(num_threads_);

    for (std::size_t i = 0; i < num_threads_; i++) {
        task_schedulers_.emplace_back(std::make_shared<EpollTaskScheduler>(i));
        threads_.emplace_back(std::make_shared<std::thread>(&TaskScheduler::Start, task_schedulers_.back().get()));
    }
}

void EventLoop::Stop() {
    if (!is_running_) {
        return;
    }

    for (auto &scheduler : task_schedulers_) {
        scheduler->Stop();
    }

    for (auto &thread : threads_) {
        if (thread->joinable()) {
            thread->join();
        }
    }
    task_schedulers_.clear();
    threads_.clear();
    is_running_ = false;
}

} // namespace cloud::net
