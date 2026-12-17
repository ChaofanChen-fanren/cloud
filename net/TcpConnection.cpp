#include "TcpConnection.h"
#include "Channel.h"
#include "TaskScheduler.h"
#include "TcpSocket.h"
#include <iostream>

namespace cloud::net {

TcpConnection::TcpConnection(TaskScheduler *task_scheduler, int fd)
    : task_scheduler_(task_scheduler), channel_(new Channel(fd)), tcp_socket_(new TcpSocket(fd)), is_vaild_(true) {
    channel_->SetReadCallback([this] { this->HandleRead(); });
    channel_->SetWriteCallback([this] { this->HandleWrite(); });
    channel_->SetCloseCallback([this] { this->HandleClose(); });
    channel_->SetErrorCallback([this] { this->HandlerError(); });
    tcp_socket_->SetNoBlock();
    tcp_socket_->SetSendBuf(100 * 1024);
    tcp_socket_->SetKeepAlive();

    channel_->EnableReading();
    task_scheduler_->UpdateChannel(channel_);
}

TcpConnection::~TcpConnection() {
}

int TcpConnection::Fd() const {
    return tcp_socket_->Fd();
}

void TcpConnection::HandleRead() {
    int buf[1024];
    int read_bytes = read(Fd(), buf, 1024);
    std::cout << buf << std::endl;
}

void TcpConnection::HandleWrite() {
}

void TcpConnection::HandleClose() {
    Close();
}

void TcpConnection::HandlerError() {
    Close();
}

void TcpConnection::Close() {
    if (!is_vaild_) {
        return;
    }
    task_scheduler_->RemoveChannel(channel_);
    if (close_callback_) {
        close_callback_(shared_from_this());
    }
    if (disconnection_callback_) {
        disconnection_callback_(shared_from_this());
    }
}

void TcpConnection::SetDisConnectionCallback(const DisConnectionCallback &disconnection_callback) {
    disconnection_callback_ = disconnection_callback;
}

} // namespace cloud::net
