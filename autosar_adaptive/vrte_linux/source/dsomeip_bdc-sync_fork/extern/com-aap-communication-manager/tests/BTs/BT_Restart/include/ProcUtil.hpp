/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef BT_RESTART_PROC_UTIL_HPP
#define BT_RESTART_PROC_UTIL_HPP

#include <algorithm>
#include <chrono>
#include <cstring>
#include <dirent.h>
#include <fstream>
#include <iostream>
#include <spawn.h>
#include <sys/types.h>
#include <thread>
#include <unistd.h>

extern char** environ;

using namespace std::chrono_literals;

/** @brief Checks if the process is running.*/
static bool CheckRunning(const std::string processName)
{
    DIR* directory = opendir("/proc");
    struct dirent* entry;

    if (directory != nullptr)
    {
        while ((entry = readdir(directory)) != nullptr)
        {
            std::string pid(entry->d_name);
            if (std::all_of(pid.begin(), pid.end(), ::isdigit))
            {
                std::ifstream status("/proc/" + pid + "/cmdline");
                std::string name;
                std::getline(status, name);
                status.close();
                if (name.find(processName) != std::string::npos)
                {
                    return true;
                }
            }
        }
    }
    else
    {
        std::cerr << "opendir() failed" << std::endl;
    }
    return false;
}

/** @brief Waits for the process to change to specified state.*/
static bool WaitForChangeProcessState(const std::string processName,
                                      bool active                  = true,
                                      std::chrono::seconds timeout = 100s)
{
    bool ret              = false;
    auto period           = 100ms;
    size_t amountOfChecks = timeout / period;

    for (size_t noOfChecks = 0U; noOfChecks <= amountOfChecks; noOfChecks++)
    {
        if (CheckRunning(processName) == active)
        {
            ret = true;
            break;
        }
        std::this_thread::sleep_for(period);
    }
    return ret;
}

#endif
