#include "LogWriter.h"
#include <fstream>
#include <chrono>
#include <thread>

LogWriter::LogWriter(std::shared_ptr<LogBuffer> buffer, const std::string &filename)
    : buffer_(buffer), filename_(filename), running_(false) {}

LogWriter::~LogWriter()
{
    stop();
}

void LogWriter::start()
{
    running_ = true;
    worker_ = std::thread(&LogWriter::run, this);
}

void LogWriter::stop()
{
    running_ = false;
    if (worker_.joinable())
        worker_.join();
}

void LogWriter::run()
{
    std::ofstream outfile(filename_, std::ios::app);
    while (running_)
    {
        std::string message;
        while (buffer_->pop(message))
        {
            outfile << message << "\n";
        }
        // Sleep for a very short time to reduce CPU usage
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    // Flush remaining messages
    std::string message;
    while (buffer_->pop(message))
    {
        outfile << message << "\n";
    }
}
