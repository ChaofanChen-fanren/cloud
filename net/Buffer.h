#ifndef CLOUD_NET_BUFFER_H
#define CLOUD_NET_BUFFER_H
#include <cstdint>
#include <utility>
#include <vector>

namespace cloud::net {

class Buffer {
  private:
    std::vector<char> buffer_;
    std::size_t reader_index_;
    std::size_t writer_index_;

    static constexpr uint32_t MAX_BYTES_PER_READ = 4096;
    static constexpr uint32_t MAX_BUFFER_SIZE = 1024 * 1000000;

  public:
    Buffer(std::size_t initial_size = 4096);
    ~Buffer();

    uint32_t ReadableBytes() const {
        return static_cast<uint32_t>(writer_index_ - reader_index_);
    }
    uint32_t WriteableBytes() const {
        return static_cast<uint32_t>(buffer_.size() - writer_index_);
    }

    int ReadFd(int fd);
    int SendFd(int fd);
    uint32_t Retrieve(size_t len);
    bool Append(const char *data, uint32_t len);

  private:
    const char *Begin() const {
        return &(*buffer_.begin());
    }
    char *Begin() {
        return &(*buffer_.begin());
    }
    bool MakeSpace(std::size_t len);
    uint32_t PrependableBytes() const {
        return static_cast<uint32_t>(reader_index_);
    }
};

} // namespace cloud::net

#endif // CLOUD_NET_BUFFER_H
