#include "LogWriter.h"
#include <fstream>
#include <vector>
#include <chrono>
#include <thread>

LogWriter::LogWriter(std::shared_ptr<LogBuffer> buffer, const std::string &filename, size_t batchSize)
    : buffer_(buffer), filename_(filename), batchSize_(batchSize), running_(false) {}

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
    std::vector<std::string> batch;
    batch.reserve(batchSize_);

    while (running_)
    {
        std::string message;
        while (buffer_->pop(message))
        {
            batch.push_back(message);
            if (batch.size() >= batchSize_)
                break;
        }

        if (!batch.empty())
        {
            for (const auto &msg : batch)
            {
                outfile << msg << "\n";
            }
            outfile.flush();
            batch.clear();
        }

        // Short sleep to reduce CPU usage
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    // Flush remaining messages
    std::string message;
    while (buffer_->pop(message))
    {
        batch.push_back(message);
        if (batch.size() >= batchSize_)
        {
            for (const auto &msg : batch)
                outfile << msg << "\n";
            batch.clear();
        }
    }
    for (const auto &msg : batch)
        outfile << msg << "\n";
}
