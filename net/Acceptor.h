#ifndef CLOUD_NET_ACCEPTOR_H
#define CLOUD_NET_ACCEPTOR_H
#include "EventLoop.h"
#include "TcpSocket.h"
#include <functional>

namespace cloud::net {

using NewConnectionCallback = std::function<void(int fd)>;

class Acceptor {
  private:
    EventLoop *event_loop_ = nullptr;
    std::unique_ptr<TcpSocket> tcp_socket_;
    ChannelPtr channel_ptr_;
    NewConnectionCallback new_connection_callback_;

  public:
    Acceptor(EventLoop *event_loop);
    ~Acceptor();

    Acceptor(const Acceptor &) = delete;
    Acceptor &operator=(Acceptor &) = delete;
    Acceptor(Acceptor &&) = delete;
    Acceptor &operator=(Acceptor &&) = delete;

    void SetNewConnectionCallback(const NewConnectionCallback &cb) {
        new_connection_callback_ = cb;
    }

    int Listen(const std::string &ip, std::uint16_t port);
    void Close();

  private:
    void OnAccept();
};
} // namespace cloud::net

#endif // CLOUD_NET_ACCEPTOR_H