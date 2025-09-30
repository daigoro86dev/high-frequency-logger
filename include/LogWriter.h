// include/LogWriter.h
#pragma once
#include <string>
#include <memory>
#include "LogBuffer.h"
#include <thread>
#include <atomic>

class LogWriter
{
public:
    LogWriter(std::shared_ptr<LogBuffer> buffer, const std::string &filename);
    ~LogWriter();

    void start();
    void stop();

private:
    void run();
    std::shared_ptr<LogBuffer> buffer_;
    std::string filename_;
    std::thread worker_;
    std::atomic<bool> running_;
};
