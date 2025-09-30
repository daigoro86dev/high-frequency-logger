// include/Logger.h
#pragma once
#include <string>
#include <memory>
#include "LogBuffer.h"

class Logger
{
public:
    explicit Logger(std::shared_ptr<LogBuffer> buffer);
    void log(const std::string &message);

private:
    std::shared_ptr<LogBuffer> buffer_;
};
