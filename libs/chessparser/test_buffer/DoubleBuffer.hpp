#pragma once

#include <future>
#include <atomic>
#include <memory>
#include "BufferProvider.hpp"

namespace PgnParser
{

class DoubleBuffer
{
    public:
        DoubleBuffer() = delete;
        DoubleBuffer(BufferProvider& provider);
        DoubleBuffer(DoubleBuffer const&) = delete;
        DoubleBuffer(DoubleBuffer&&) = delete;
        virtual ~DoubleBuffer();
        DoubleBuffer& operator=(DoubleBuffer const&) = delete;
        DoubleBuffer& operator=(DoubleBuffer&&) = delete;

        char getByte();

    private:
        size_t fillBufferAsync(int idx);

        std::unique_ptr<char[]> buffers_[2];
        size_t sizes_[2]{0, 0};
        std::atomic<int> buffer_index_{};
        BufferProvider& provider_;
        std::future<size_t> asyncRead_;
};

} // namespace PgnParser 
