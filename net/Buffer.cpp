#include "Buffer.h"
#include <algorithm>
#include <errno.h>
#include <sys/socket.h>

namespace cloud::net {

Buffer::Buffer(std::size_t initial_size) : buffer_(initial_size), reader_index_(0), writer_index_(0) {
}

Buffer::~Buffer() {
}

int Buffer::ReadFd(int fd) {
    if (!MakeSpace(MAX_BYTES_PER_READ)) {
        return -1;
    }

    uint32_t request_read_bytes = std::min(WriteableBytes(), MAX_BYTES_PER_READ);
    if (request_read_bytes == 0) {
        return 0;
    }

    int read_bytes = ::recv(fd, Begin() + writer_index_, request_read_bytes, 0);
    if (read_bytes > 0) {
        writer_index_ += read_bytes;
    }
    return read_bytes;
}

int Buffer::SendFd(int fd) {
    int total_send = 0;
    while (ReadableBytes()) {
        ssize_t write_bytes = ::send(fd, Begin() + reader_index_, ReadableBytes(), MSG_NOSIGNAL);
        if (write_bytes > 0) {
            reader_index_ += write_bytes;
            total_send += write_bytes;
        } else if (write_bytes == 0) {
            break;
        } else if (write_bytes < 0) {
            if (errno == EAGAIN || errno == EINTR || errno == EWOULDBLOCK) {
                break;
            }
            break;
        }
    }
    return total_send;
}

bool Buffer::Append(const char *data, uint32_t len) {
    if (len == 0) {
        return true;
    }
    if (data == nullptr || !MakeSpace(len)) {
        return false;
    }
    std::copy(data, data + len, Begin() + writer_index_);
    writer_index_ += len;
    return true;
}

bool Buffer::MakeSpace(std::size_t len) {
    if (WriteableBytes() >= len) {
        return true;
    }

    const std::size_t readable_bytes = ReadableBytes();
    if (WriteableBytes() + PrependableBytes() >= len) {
        std::copy(Begin() + reader_index_, Begin() + writer_index_, Begin());
        reader_index_ = 0;
        writer_index_ = readable_bytes;
        return true;
    }

    if (len > MAX_BUFFER_SIZE || writer_index_ > MAX_BUFFER_SIZE - len) {
        return false;
    }
    buffer_.resize(writer_index_ + len);
    return true;
}

} // namespace cloud::net
