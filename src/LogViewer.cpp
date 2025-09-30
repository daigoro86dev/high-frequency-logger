// src/LogViewer.cpp
#include "LogViewer.h"
#include <iostream>
#include <chrono>
#include <string>

LogViewer::LogViewer(std::shared_ptr<LogBuffer> buffer)
    : buffer_(buffer), running_(false) {}

LogViewer::~LogViewer()
{
    stop();
}

void LogViewer::start()
{
    running_ = true;
    worker_ = std::thread(&LogViewer::run, this);
}

void LogViewer::stop()
{
    running_ = false;
    if (worker_.joinable())
        worker_.join();
}

void LogViewer::run()
{
    while (running_)
    {
        std::string message;
        while (buffer_->pop(message))
        {
            std::cout << "\r" << message << std::endl; // real-time update
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
