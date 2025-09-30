// src/LogBuffer.cpp
#include "LogBuffer.h"

LogBuffer::LogBuffer(size_t capacity)
    : buffer_(capacity), capacity_(capacity), head_(0), tail_(0) {}

bool LogBuffer::push(const std::string &message)
{
    size_t head = head_.load(std::memory_order_relaxed);
    size_t next_head = (head + 1) % capacity_;

    if (next_head == tail_.load(std::memory_order_acquire))
    {
        // Buffer is full
        return false;
    }

    buffer_[head] = message;
    head_.store(next_head, std::memory_order_release);
    return true;
}

bool LogBuffer::pop(std::string &message)
{
    size_t tail = tail_.load(std::memory_order_relaxed);
    if (tail == head_.load(std::memory_order_acquire))
    {
        // Buffer empty
        return false;
    }

    message = buffer_[tail];
    tail_.store((tail + 1) % capacity_, std::memory_order_release);
    return true;
}
