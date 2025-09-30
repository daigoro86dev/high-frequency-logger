// include/LogBuffer.h
#pragma once
#include <string>
#include <vector>
#include <atomic>

class LogBuffer
{
public:
    explicit LogBuffer(size_t capacity);

    bool push(const std::string &message);
    bool pop(std::string &message);

private:
    std::vector<std::string> buffer_;
    size_t capacity_;
    std::atomic<size_t> head_;
    std::atomic<size_t> tail_;
};
