// include/LogWriter.h
#pragma once
#include <string>
#include <memory>
#include <thread>
#include <atomic>
#include "LogBuffer.h"

class LogWriter
{
public:
    LogWriter(std::shared_ptr<LogBuffer> buffer, const std::string &filename, size_t batchSize = 100);
    ~LogWriter();

    void start();
    void stop();

private:
    void run();
    std::shared_ptr<LogBuffer> buffer_;
    std::string filename_;
    std::thread worker_;
    std::atomic<bool> running_;
    size_t batchSize_;
};
