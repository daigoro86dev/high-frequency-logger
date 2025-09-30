#include <iostream>
#include <memory>
#include <thread>
#include "Logger.h"
#include "LogBuffer.h"
#include "LogWriter.h"

int main()
{
    auto buffer = std::make_shared<LogBuffer>();
    Logger logger(buffer);
    LogWriter writer(buffer, "logs.txt");

    writer.start();

    // Simulate high-frequency logging
    for (int i = 0; i < 1000; ++i)
    {
        logger.log("Log message #" + std::to_string(i));
    }

    std::this_thread::sleep_for(std::chrono::seconds(1)); // Let writer flush
    writer.stop();

    std::cout << "Logging complete.\n";
    return 0;
}
