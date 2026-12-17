#include "TcpServer.h"
#include "Acceptor.h"
#include "EventLoop.h"
namespace cloud::net {

TcpServer::TcpServer(EventLoop *event_loop) : event_loop_(event_loop), acceptor_(new Acceptor(event_loop)) {
    acceptor_->SetNewConnectionCallback([this](int fd) {
        auto conn = this->OnConnect(fd);
        if (conn) {
            this->AddConnection(fd, conn);
            conn->SetDisConnectionCallback([this](TcpConnection::Ptr conn) { this->RemoveConnection(conn->Fd()); });
        }
    });
}

TcpServer::~TcpServer() {
    Stop();
}

bool TcpServer::Start(std::string ip, std::uint16_t port) {
    ip_ = ip;
    port_ = port;
    is_running_ = true;
    if (acceptor_->Listen(ip, port) < 0) {
        is_running_ = false;
        return false;
    }
    return true;
}

bool TcpServer::Stop() {
    if (!is_running_) {
        return false;
    }
    is_running_ = false;
    for (auto [fd, conn] : tcp_connections_) {
        tcp_connections_.erase(fd);
    }
    return true;
}

TcpConnection::Ptr TcpServer::OnConnect(int fd) {
    return std::make_shared<TcpConnection>(event_loop_->GetTaskSchedluer().get(), fd);
}

void TcpServer::AddConnection(int fd, TcpConnection::Ptr conn) {
    tcp_connections_.emplace(fd, conn);
}

void TcpServer::RemoveConnection(int fd) {
    auto iter = tcp_connections_.find(fd);
    if (iter != tcp_connections_.end()) {
        tcp_connections_.erase(iter);
    }
}

} // namespace cloud::net
