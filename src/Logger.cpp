#include "Logger.h"

Logger::Logger(std::shared_ptr<LogBuffer> buffer) : buffer_(buffer) {}

void Logger::log(const std::string &message)
{
    buffer_->push(message);
}
