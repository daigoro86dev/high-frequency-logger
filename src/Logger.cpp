#include "Logger.h"

Logger::Logger(std::shared_ptr<LogBuffer> buffer) : buffer_(buffer) {}

void Logger::log(const std::string &message)
{
    // Spin until we can push (non-blocking alternative: drop or queue)
    while (!buffer_->push(message))
    {
    }
}
