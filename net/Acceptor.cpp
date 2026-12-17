#include "Acceptor.h"

namespace cloud::net {

Acceptor::Acceptor(EventLoop *event_loop) : event_loop_(event_loop) {
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    tcp_socket_.reset(new TcpSocket(listen_fd));
    tcp_socket_->SetNoBlock();
    tcp_socket_->SetReuseAddr();
    tcp_socket_->SetReusePort();

    channel_ptr_.reset(new Channel(listen_fd));
    channel_ptr_->SetReadCallback([this]() { this->OnAccept(); });
    channel_ptr_->EnableReading();
}

Acceptor::~Acceptor() {
    Close();
}

int Acceptor::Listen(const std::string &ip, std::uint16_t port) {
    if (!tcp_socket_->Bind(ip, port)) {
        return -1;
    }

    if (!tcp_socket_->Listen(SOMAXCONN)) {
        return -1;
    }

    event_loop_->UpdateChannel(channel_ptr_);
    return 0;
}

void Acceptor::Close() {
    if (tcp_socket_->Fd() > 0) {
        event_loop_->RemoveChannel(channel_ptr_);
    }
}

void Acceptor::OnAccept() {
    int new_connection_fd_ = tcp_socket_->Accept();
    if (new_connection_fd_ >= 0) {
        if (new_connection_callback_) {
            new_connection_callback_(new_connection_fd_);
        } else {
            ::close(new_connection_fd_);
        }
    }
}

} // namespace cloud::net
