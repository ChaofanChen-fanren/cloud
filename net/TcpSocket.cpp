#include "TcpSocket.h"
#include <arpa/inet.h>
#include <cerrno>
#include <fcntl.h>
#include <netinet/tcp.h>

namespace cloud::net {

TcpSocket::TcpSocket(int fd) noexcept : fd_(fd) {
}

bool TcpSocket::Bind(const std::string &ip, std::uint16_t port) {
    sockaddr_in address{0};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    if (::inet_pton(AF_INET, ip.c_str(), &address.sin_addr) != 1) {
        errno = EINVAL;
        return false;
    }
    return ::bind(fd_, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) == 0;
}

bool TcpSocket::Listen(int backlog) {
    return ::listen(fd_, backlog) == 0;
}

int TcpSocket::Accept() {
    return ::accept4(fd_, nullptr, nullptr, SOCK_NONBLOCK | SOCK_CLOEXEC);
}

bool TcpSocket::ShutdownWrite() {
    return ::shutdown(fd_, SHUT_WR) == 0;
}

bool TcpSocket::SetNoBlock(bool on) {
    const int flags = ::fcntl(fd_, F_GETFL);
    if (flags == -1) {
        return false;
    }
    const int new_flags = on ? (flags | O_NONBLOCK) : (flags & ~O_NONBLOCK);
    return ::fcntl(fd_, F_SETFL, new_flags) == 0;
}

bool TcpSocket::SetReuseAddr(bool on) {
    const int value = on;
    return ::setsockopt(fd_, SOL_SOCKET, SO_REUSEADDR, &value, sizeof(value)) == 0;
}

bool TcpSocket::SetReusePort(bool on) {
    const int value = on;
    return ::setsockopt(fd_, SOL_SOCKET, SO_REUSEPORT, &value, sizeof(value)) == 0;
}

bool TcpSocket::SetKeepAlive(bool on) {
    const int value = on;
    return ::setsockopt(fd_, SOL_SOCKET, SO_KEEPALIVE, &value, sizeof(value)) == 0;
}

bool TcpSocket::SetTcpNoDelay(bool on) {
    const int value = on;
    return ::setsockopt(fd_, IPPROTO_TCP, TCP_NODELAY, &value, sizeof(value)) == 0;
}

bool TcpSocket::SetSendBuf(int buffer_size) {
    return ::setsockopt(fd_, SOL_SOCKET, SO_SNDBUF, &buffer_size, sizeof(buffer_size)) == 0;
}

bool TcpSocket::SetRecvBuf(int buffer_size) {
    return ::setsockopt(fd_, SOL_SOCKET, SO_RCVBUF, &buffer_size, sizeof(buffer_size)) == 0;
}

int TcpSocket::GetError() const {
    int error = 0;
    socklen_t length = sizeof(error);
    if (::getsockopt(fd_, SOL_SOCKET, SO_ERROR, &error, &length) == -1) {
        return -1;
    }
    return error;
}

} // namespace cloud::net
