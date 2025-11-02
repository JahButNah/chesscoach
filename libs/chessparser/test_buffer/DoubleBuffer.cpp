#include "DoubleBuffer.hpp"

namespace PgnParser
{

// -----------------------------
// DoubleBuffer
// -----------------------------
DoubleBuffer::DoubleBuffer(BufferProvider& provider)
    : buffers_{ std::make_unique<char[]>(PGN_BUFFER_SIZE),
                std::make_unique<char[]>(PGN_BUFFER_SIZE) },
      provider_(provider)
{
    provider_.setup();
    sizes_[0] = provider_.readBytes(buffers_[0].get(), PGN_BUFFER_SIZE);
    buffers_[0][sizes_[0]] = 0;
    asyncRead_ = std::async(std::launch::async, &DoubleBuffer::fillBufferAsync, this, 1);
}

DoubleBuffer::~DoubleBuffer() { provider_.teardown(); }

char DoubleBuffer::getByte() {
    int cur = buffer_index_;
    thread_local static size_t pos_ = 0;

    if (pos_ >= sizes_[cur]) {
        asyncRead_.wait();
        int next = 1 - cur;
        if (sizes_[next] == 0) return 0; // EOF
        buffer_index_ = next;
        cur = buffer_index_;
        pos_ = 0;
        asyncRead_ = std::async(std::launch::async, &DoubleBuffer::fillBufferAsync, this, 1 - cur);
    }

    char b = buffers_[cur][pos_++];
    if (b == 0) return 0;
    return b;
}

size_t DoubleBuffer::fillBufferAsync(int idx) {
    sizes_[idx] = provider_.readBytes(buffers_[idx].get(), PGN_BUFFER_SIZE);
    buffers_[idx][sizes_[idx]] = 0;
    return sizes_[idx];
}

} // namespace PgnParser 
