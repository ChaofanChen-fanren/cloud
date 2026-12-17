#ifndef CLOUD_NET_TCP_SERVER_H
#define CLOUD_NET_TCP_SERVER_H
#include "TcpConnection.h"
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

namespace cloud::net {

class Acceptor;
class EventLoop;
class TcpServer {
  private:
    std::string ip_;
    std::uint16_t port_;
    bool is_running_;

    EventLoop *event_loop_;
    std::unique_ptr<Acceptor> acceptor_;
    std::unordered_map<int, TcpConnection::Ptr> tcp_connections_;

  public:
    TcpServer(EventLoop *event_loop);
    virtual ~TcpServer();

    virtual bool Start(const std::string ip, std::uint16_t port);
    virtual bool Stop();

    std::string GetIPAddress() const {
        return ip_;
    }
    std::uint16_t GetPort() const {
        return port_;
    }

  protected:
    virtual TcpConnection::Ptr OnConnect(int fd);
    virtual void AddConnection(int fd, TcpConnection::Ptr conn);
    virtual void RemoveConnection(int fd);
};

} // namespace cloud::net

#endif // CLOUD_NET_TCP_SERVER_H