#ifndef CLOUD_NET_CHANNEL_H
#define CLOUD_NET_CHANNEL_H

#include <functional>
#include <memory>
#include <sys/epoll.h>

namespace cloud::net {

enum EventType {
    EVENT_NONE = 0,
    EVENT_IN = EPOLLIN,
    EVENT_PRI = EPOLLPRI,
    EVENT_OUT = EPOLLOUT,
    EVENT_ERR = EPOLLERR,
    EVENT_HUP = EPOLLHUP,
    EVENT_RDHUP = EPOLLRDHUP,
};

class Channel {
  public:
    using EventCallback = std::function<void()>;

  private:
    const int fd_ = -1;
    int interest_events_ = EVENT_NONE;
    EventCallback read_callback_ = [] {};
    EventCallback write_callback_ = [] {};
    EventCallback close_callback_ = [] {};
    EventCallback error_callback_ = [] {};

  public:
    explicit Channel(int fd) : fd_(fd) {
    }

    Channel(const Channel &) = delete;
    Channel &operator=(const Channel &) = delete;
    Channel(Channel &&) = delete;
    Channel &operator=(Channel &&) = delete;

    void SetReadCallback(const EventCallback &cb) {
        read_callback_ = cb;
    }

    void SetWriteCallback(const EventCallback &cb) {
        write_callback_ = cb;
    }

    void SetCloseCallback(const EventCallback &cb) {
        close_callback_ = cb;
    }

    void SetErrorCallback(const EventCallback &cb) {
        error_callback_ = cb;
    }

    int Fd() const {
        return fd_;
    }

    // Interest mask. The caller synchronizes changes with the poller.
    int GetEvents() const {
        return interest_events_;
    }

    void SetEvents(int events) {
        interest_events_ = events;
    }

    void EnableReading() {
        interest_events_ |= EVENT_IN;
    }
    void EnableWriting() {
        interest_events_ |= EVENT_OUT;
    }
    void DisableReading() {
        interest_events_ &= ~EVENT_IN;
    }
    void DisableWriting() {
        interest_events_ &= ~EVENT_OUT;
    }
    void DisableAll() {
        interest_events_ = EVENT_NONE;
    }

    bool IsNoneEvent() const {
        return interest_events_ == EVENT_NONE;
    }
    bool IsWriting() const {
        return interest_events_ & EVENT_OUT;
    }
    bool IsReading() const {
        return interest_events_ & EVENT_IN;
    }

    void HandleEvents(int ready_events);
};
using ChannelPtr = std::shared_ptr<Channel>;

} // namespace cloud::net

#endif // CLOUD_NET_CHANNEL_H
