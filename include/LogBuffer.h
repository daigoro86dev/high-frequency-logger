// include/LogBuffer.h
#pragma once
#include <string>
#include <queue>
#include <mutex>

class LogBuffer
{
public:
    void push(const std::string &message);
    bool pop(std::string &message);

private:
    std::queue<std::string> buffer_;
    std::mutex mutex_;
};
