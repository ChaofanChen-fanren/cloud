#ifndef CLOUD_NET_TASKSCHEDULER_H
#define CLOUD_NET_TASKSCHEDULER_H
#include "Channel.h"
#include <atomic>
#include <mutex>

namespace cloud::net {
class TaskScheduler {
  protected:
    int id_ = 0;
    std::atomic_bool is_running_;

  public:
    explicit TaskScheduler(int id = 0);
    virtual ~TaskScheduler();

    TaskScheduler(const TaskScheduler &) = delete;
    TaskScheduler &operator=(TaskScheduler &) = delete;
    TaskScheduler(TaskScheduler &&) = delete;
    TaskScheduler &operator=(TaskScheduler &&) = delete;

    void Start();
    void Stop();
    int GetId() const {
        return id_;
    }

    virtual void UpdateChannel(ChannelPtr channel) {};
    virtual void RemoveChannel(ChannelPtr &channel) {};
    virtual bool HandleEvent(int timeout) {
        return false;
    };
};
} // namespace cloud::net

#endif // CLOUD_NET_TASKSCHEDULER_H