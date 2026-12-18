#include "EpollTaskScheduler.h"
#include <cstdio>
#include <memory>
#include <sys/epoll.h>
#include <unistd.h>

namespace cloud::net {

EpollTaskScheduler::EpollTaskScheduler(int id) : TaskScheduler(id) {
    epoll_fd_ = epoll_create1(EPOLL_CLOEXEC);
}

EpollTaskScheduler::~EpollTaskScheduler() {
    if (epoll_fd_ >= 0) {
        ::close(epoll_fd_);
    }
}

void EpollTaskScheduler::UpdateChannel(ChannelPtr channel) {
    std::lock_guard<std::mutex> lock(mutex_);
    int fd = channel->Fd();

    if (channels_.find(fd) != channels_.end()) {
        if (channel->IsNoneEvent()) {
            EpollCtrl(EPOLL_CTL_DEL, channel);
            channels_.erase(fd);
        } else {
            EpollCtrl(EPOLL_CTL_MOD, channel);
        }

    } else {
        if (!channel->IsNoneEvent()) {
            channels_.emplace(fd, channel);
            EpollCtrl(EPOLL_CTL_ADD, channel);
        }
    }
}

void EpollTaskScheduler::RemoveChannel(ChannelPtr &channel) {
    std::lock_guard<std::mutex> lock(mutex_);
    int fd = channel->Fd();
    if (channels_.find(fd) != channels_.end()) {
        EpollCtrl(EPOLL_CTL_DEL, channel);
        channels_.erase(fd);
    }
}

bool EpollTaskScheduler::HandleEvent(int timeout) {
    struct epoll_event ready_events[MAX_EVENTS]{0};
    int num_events = epoll_wait(epoll_fd_, ready_events, MAX_EVENTS, timeout);
    if (num_events < 0) {
        if (errno != EINTR) {
            return false;
        }
        return true;
    }

    for (std::size_t i = 0; i < num_events; i++) {
        if (ready_events[i].data.ptr) {
            Channel *channel_ptr = static_cast<Channel *>(ready_events[i].data.ptr);
            channel_ptr->HandleEvents(ready_events[i].events);
        }
    }
    return true;
}

void EpollTaskScheduler::EpollCtrl(int operation, ChannelPtr &channel) {
    struct epoll_event event{0};
    if (operation != EPOLL_CTL_DEL) {
        event.data.ptr = channel.get();
        event.events = channel->GetEvents();
    }

    if (::epoll_ctl(epoll_fd_, operation, channel->Fd(), &event) < 0) {
        perror("epoll_ctl operation error");
    }
}

} // namespace cloud::net
