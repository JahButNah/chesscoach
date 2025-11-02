#pragma once

#include <fstream>
#include "BufferProvider.hpp"

namespace PgnParser
{

struct FileBufferProvider : BufferProvider {
    std::ifstream file_;
    std::string filename_;

    FileBufferProvider(const std::string& fname) : filename_(fname) {}
    void setup() override { file_.open(filename_, std::ios::binary); }
    void teardown() override { file_.close(); }
    size_t readBytes(char* dst, size_t maxBytes) override {
        if (!file_.good()) return 0;
        file_.read(dst, maxBytes);
        return static_cast<size_t>(file_.gcount());
    }
    bool eof() const override { return file_.eof(); }
};

} // namespace PgnParser 
