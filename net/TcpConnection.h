#ifndef CLOUD_NET_TCP_CONNECTION_H
#define CLOUD_NET_TCP_CONNECTION_H
#include <functional>
#include <memory>

namespace cloud::net {

class TaskScheduler;
class Channel;
class TcpSocket;
class Buffer;
class TcpConnection : public std::enable_shared_from_this<TcpConnection> {
  public:
    using Ptr = std::shared_ptr<TcpConnection>;
    using ReadCallback = std::function<bool(std::shared_ptr<TcpConnection>)>;
    using DisConnectionCallback = std::function<void(std::shared_ptr<TcpConnection>)>;
    using CloseCallback = std::function<void(std::shared_ptr<TcpConnection>)>;

  private:
    bool is_vaild_;

    TaskScheduler *task_scheduler_;
    std::shared_ptr<Channel> channel_;
    std::unique_ptr<TcpSocket> tcp_socket_;

    std::unique_ptr<Buffer> read_buffer_;
    std::unique_ptr<Buffer> write_buffer_;

    ReadCallback read_callback_;
    CloseCallback close_callback_;
    DisConnectionCallback disconnection_callback_;

  protected:
    virtual void HandleRead();
    virtual void HandleWrite();
    virtual void HandleClose();
    virtual void HandlerError();

  private:
    void Close();

  public:
    TcpConnection(TaskScheduler *Taskscheduler, int fd);
    ~TcpConnection();

    int Fd() const;
    void Send(const char *data, uint32_t size);

    void SetReadCallback(const ReadCallback &read_callback);
    void SetCloseCallback(const CloseCallback &close_callback);
    void SetDisConnectionCallback(const DisConnectionCallback &disconnection_callback);
};
} // namespace cloud::net

#endif // CLOUD_NET_TCP_CONNECTION_H