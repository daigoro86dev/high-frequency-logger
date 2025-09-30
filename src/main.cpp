// src/main.cpp
#include <iostream>
#include <memory>
#include <thread>
#include "Logger.h"
#include "LogBuffer.h"
#include "LogWriter.h"

int main()
{
    auto buffer = std::make_shared<LogBuffer>(1024); // 1024 slots
    Logger logger(buffer);
    LogWriter writer(buffer, "logs.txt", 50); // batch size 50

    writer.start();

    // Simulate very high-frequency logging from multiple threads
    std::thread t1([&]()
                   {
        for (int i = 0; i < 1000; ++i) logger.log("Thread 1 message #" + std::to_string(i)); });

    std::thread t2([&]()
                   {
        for (int i = 0; i < 1000; ++i) logger.log("Thread 2 message #" + std::to_string(i)); });

    t1.join();
    t2.join();

    std::this_thread::sleep_for(std::chrono::seconds(1));
    writer.stop();

    std::cout << "Ultra-low-latency logging complete.\n";
    return 0;
}
