#include "LogBuffer.h"

void LogBuffer::push(const std::string &message)
{
    std::lock_guard<std::mutex> lock(mutex_);
    buffer_.push(message);
}

bool LogBuffer::pop(std::string &message)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (buffer_.empty())
        return false;
    message = buffer_.front();
    buffer_.pop();
    return true;
}
