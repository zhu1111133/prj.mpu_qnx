#pragma once

#include <iostream>
#include <chrono>
#include <thread>

class Timer
{
public:
    Timer()
        : running(false) {}

    void start(int timeout, TimeoutHandler* handler)
    {
        running = true;
        std::thread([=]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(timeout));
            if (running) {
                handler->handleTimeout();
            }
        }).detach();
    }

    void stop()
    {
        running = false;
    }

private:
    bool running;
};
