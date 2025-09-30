#pragma once
#include <memory>
#include <thread>
#include <atomic>
#include "LogBuffer.h"

class LogViewer
{
public:
    LogViewer(std::shared_ptr<LogBuffer> buffer);
    ~LogViewer();

    void start();
    void stop();

private:
    void run();
    std::shared_ptr<LogBuffer> buffer_;
    std::thread worker_;
    std::atomic<bool> running_;
};
