#ifndef CLOUD_NET_EPOLL_TASK_SCHEDULER_H
#define CLOUD_NET_EPOLL_TASK_SCHEDULER_H
#include "TaskScheduler.h"
#include <unordered_map>

namespace cloud::net {

class EpollTaskScheduler : public TaskScheduler {
  private:
    int epoll_fd_;
    std::mutex mutex_;
    std::unordered_map<int, ChannelPtr> channels_;
    constexpr static uint32_t MAX_EVENTS = 512;

  public:
    explicit EpollTaskScheduler(int id = 0);
    virtual ~EpollTaskScheduler() override;

    void UpdateChannel(ChannelPtr channel) override;
    void RemoveChannel(ChannelPtr &channel) override;
    bool HandleEvent(int timeout = 0) override;

  private:
    void EpollCtrl(int operation, ChannelPtr &channel);
};

} // namespace cloud::net

#endif // CLOUD_NET_EPOLL_TASK_SCHEDULER_H