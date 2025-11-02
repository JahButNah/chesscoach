#pragma once

namespace PgnParser
{

// -----------------------------
// BufferProvider
// -----------------------------

#ifndef PGN_BUFFER_SIZE
#define PGN_BUFFER_SIZE 4096
#endif

struct BufferProvider {
    virtual ~BufferProvider() = default;
    virtual void setup() = 0;
    virtual void teardown() = 0;
    virtual size_t readBytes(char* dst, size_t maxBytes) = 0;
    virtual bool eof() const = 0;
};

} // namespace PgnParser 
