#ifndef CLOUD_NET_TCPSOCKET_H
#define CLOUD_NET_TCPSOCKET_H

#include <cstdint>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

namespace cloud::net {

class TcpSocket {
  private:
    int fd_ = -1;

  public:
    explicit TcpSocket(int fd) noexcept;

    TcpSocket(const TcpSocket &) = delete;
    TcpSocket &operator=(const TcpSocket &) = delete;
    TcpSocket(TcpSocket &&other) noexcept : fd_(other.fd_) {
        other.fd_ = -1;
    }
    TcpSocket &operator=(TcpSocket &&other) noexcept {
        if (this != &other) {
            if (fd_ >= 0) {
                ::close(fd_);
            }
            fd_ = other.fd_;
            other.fd_ = -1;
        }
        return *this;
    }

    ~TcpSocket() {
        if (fd_ >= 0) {
            ::close(fd_);
        }
    }

    int Fd() const noexcept {
        return fd_;
    }

    bool Bind(const std::string &ip, std::uint16_t port);
    bool Listen(int backlog = SOMAXCONN);
    int Accept();

    bool ShutdownWrite();
    bool SetNoBlock(bool on = true);
    bool SetReuseAddr(bool on = true);
    bool SetReusePort(bool on = true);
    bool SetKeepAlive(bool on = true);
    bool SetTcpNoDelay(bool on = true);
    bool SetSendBuf(int buffer_size);
    bool SetRecvBuf(int buffer_size);

    int GetError() const;
};

} // namespace cloud::net

#endif // CLOUD_NET_TCPSOCKET_H
