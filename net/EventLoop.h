#ifndef CLOUD_NET_EVENT_LOOP_H
#define CLOUD_NET_EVENT_LOOP_H
#include "TaskScheduler.h"
#include <atomic>
#include <memory>
#include <thread>
#include <vector>

namespace cloud::net {

class EventLoop {
  private:
    std::atomic_bool is_running_;
    uint32_t current_id_;
    uint32_t num_threads_;
    std::vector<std::shared_ptr<TaskScheduler>> task_schedulers_;
    std::vector<std::shared_ptr<std::thread>> threads_;

  public:
    EventLoop(uint32_t num_threads = 1);
    ~EventLoop();

    EventLoop(const EventLoop &) = delete;
    EventLoop &operator=(EventLoop &) = delete;

    std::shared_ptr<TaskScheduler> GetTaskSchedluer();
    void UpdateChannel(ChannelPtr Channel);
    void RemoveChannel(ChannelPtr &channel);

    void Start();
    void Stop();
};

} // namespace cloud::net

#endif // CLOUD_NET_EVENT_LOOP_H