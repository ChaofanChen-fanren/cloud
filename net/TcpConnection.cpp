#include "TcpConnection.h"
#include "Buffer.h"
#include "Channel.h"
#include "TaskScheduler.h"
#include "TcpSocket.h"
#include <iostream>

namespace cloud::net {

TcpConnection::TcpConnection(TaskScheduler *task_scheduler, int fd)
    : is_vaild_(true), task_scheduler_(task_scheduler), channel_(new Channel(fd)), tcp_socket_(new TcpSocket(fd)),
      read_buffer_(new Buffer()), write_buffer_(new Buffer()) {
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

void TcpConnection::Send(const char *data, uint32_t len) {
    if (!is_vaild_ || !write_buffer_->Append(data, len)) {
        return;
    }

    channel_->EnableWriting();
    task_scheduler_->UpdateChannel(channel_);
}

void TcpConnection::HandleRead() {
    int read_bytes = read_buffer_->ReadFd(tcp_socket_->Fd());
    if (read_bytes <= 0) {
        Close();
        return;
    }
    if (read_callback_) {
        bool keep_connection = read_callback_(shared_from_this());
        if (!keep_connection) {
            Close();
            return;
        }
    }
}

void TcpConnection::HandleWrite() {
    int ret = write_buffer_->SendFd(tcp_socket_->Fd());
    if (ret < 0) {
        Close();
        return;
    }
    if (write_buffer_->ReadableBytes() == 0) {
        if (channel_->IsWriting()) {
            channel_->DisableWriting();
            task_scheduler_->UpdateChannel(channel_);
        }
    }
    if (write_buffer_->ReadableBytes() > 0 && channel_->IsWriting()) {
        channel_->EnableWriting();
        task_scheduler_->UpdateChannel(channel_);
    }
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
    is_vaild_ = false;
    task_scheduler_->RemoveChannel(channel_);
    if (close_callback_) {
        close_callback_(shared_from_this());
    }
    if (disconnection_callback_) {
        disconnection_callback_(shared_from_this());
    }
}

void TcpConnection::SetReadCallback(const ReadCallback &read_callback) {
    read_callback_ = read_callback;
}
void TcpConnection::SetCloseCallback(const CloseCallback &close_callback) {
    close_callback_ = close_callback;
}

void TcpConnection::SetDisConnectionCallback(const DisConnectionCallback &disconnection_callback) {
    disconnection_callback_ = disconnection_callback;
}

} // namespace cloud::net
