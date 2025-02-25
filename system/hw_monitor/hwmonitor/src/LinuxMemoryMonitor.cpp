/**
 * @swcomponent resource-monitor
 * @{
 * @file MemoryMonitor.cpp
 * @brief This file contains class and method definition for performing the Actions when mem _threshold is reached
 * @copyright (C) 2022 Robert Bosch GmbH.
 *            The reproduction, distribution and utilization of this file as
 *            well as the communication of its contents to others without express
 *            authorization is prohibited. Offenders will be held liable for the
 *            payment of damages. All rights reserved in the event of the grant
 *            of a patent, utility model or design.
 * @}
 */

#include <cstdio> /* PRQA S 5188 ++ #RB_DEVIATION_PJ-W3_qacpp_5188 */
#include "MemoryMonitor.h"
#include "SystemWrap.h"
#include "EplReporter.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string.h>
#include <sys/inotify.h>
#include <limits.h>
#ifdef __linux__
#include <errno.h>
#endif

using namespace bosch::hwmonitor::common; /*PRQA S 0-9999 EOF*/

static const char units[6][3] = { " B", "KB", "MB", "GB", "TB", "PB" };

#define LOW_MEM_PULSE_CODE (_PULSE_CODE_MINAVAIL + 3)
#define EXIT_LOOP_PULSE_CODE (_PULSE_CODE_MINAVAIL + 2)

//  0 for the total memory, or 1 for resident memory
#define TOTAL_MEMORY 0
#define RESIDENT_MEMORY 1

#define EPL_REPORT_ID 0x2203
#define EPL_ERROR_CODE_LOW_MEM 0x01

namespace bosch {
namespace hwmonitor {
/**
 * @brief Constructor of MemoryMonitor class.
 * Creates a connection
 *
 */
MemoryMonitor::MemoryMonitor()
    : HWMObject("MemoryMonitor")
    , _stop(false)
    , _freeMemActionID(-1)
    , _chid(-1)
    , _coid(-1)
    , _threshold(0)
    , _actionHandlerThread(0)
    , _watchId(0)
{
}

/**
 * @brief Destructor of MemoryMonitor class.
 *
 */


/**
 * @brief Function to start ActionHandling Thread.
 *
 */
bool MemoryMonitor::initialize(uint64_t threshold)
{
    bool ret = false;
    do
    {
        _threshold = threshold;

        int32_t fd = inotify_init();
        if(fd < 0)
        {
            LogE() << "Faild to init inotify";
            break;
        }

        int32_t wd = inotify_add_watch(fd, "/proc/meminfo", IN_MODIFY);
        if(wd < 0)
        {
            LogE() << "Fail to add memory inotify watch";
            close(fd);
            break;
        }
        _watchId = fd;

        LogI() << "init inotify watch success";

        int32_t level = -1;
        auto b = blockSize(_threshold, &level);
        LogW() << "Action : LOW_MEM_PULSE_CODE has been added for _threshold: "
               << b << " " << (level > 0 ? units[level] : "") << "<" << _threshold << "> ";

        _stop = false;
        if (0!= WARP.thread().w_pthread_create(&_actionHandlerThread, nullptr, &MemoryMonitor::threadRun, this)) {
            LogE() << "Failed to create Thread for Memory Monitor. errno: " << strerror(errno) << "(" << errno << ")";
            break;
        }

        ret = true;
    } while (false);

    if (!ret) {
        release();
    }

    return ret;
}

/**
 * @brief Function to waitfor ActionHandling Thread.
 *
 */
void MemoryMonitor::release()
{
    _stop = true;

    if (_actionHandlerThread != 0) {
        WARP.thread().w_pthread_join(_actionHandlerThread, nullptr);
        _actionHandlerThread = 0;
    }

}

void * MemoryMonitor::threadRun(void *arg)
{
    MemoryMonitor *pThat = reinterpret_cast<MemoryMonitor*>(arg);
    if (pThat) {
        pThat->actionHandlerThreadFunction();
    }
    return nullptr;
}

/**
 * @brief function to perform the action corresponding to the _threshold.
 *
 */
#if 0
void MemoryMonitor::actionHandlerThreadFunction()
{

    LogI() << "Start to monitor memory.";
    char buffer[sizeof(struct inotify_event) + NAME_MAX + 1];
    do
    {
        LogI() << "monitor memory, before read proc.";
        int32_t length = read(_watchId, buffer, sizeof(buffer));
        if(length < 0)
        {
            LogE() << "inotify watch channel error.";
            break;
        }

        struct inotify_event *event = (struct inotify_event *)buffer;
        if (event->mask & IN_MODIFY)
        {
            std::ifstream file("/proc/meminfo");
            std::string line;
            uint64_t memFree = 0;
            bool report_flag = false;
            LogI() << "monitor memory, before parse meminfo.";

            while (std::getline(file, line))
            {
                std::istringstream iss(line);
                std::string key;
                unsigned long value;
                std::string unit;

                iss >> key >> value >> unit;
                if (key == "MemFree:")
                {
                    memFree = value;
                    break;
                }
            }
            memFree = memFree*1024;
            if(memFree < _threshold)
            {
                if(!report_flag)
                {
                    //report to kernel
                    LogW() << "Free memory is under the threshold,current is: " << memFree;
                    report_flag = true;
                }
            }
            else
            {
                report_flag = false;
            }
        }
    } while (!_stop);

    LogI() << "End to monitor memory.";
}
#else
void MemoryMonitor::actionHandlerThreadFunction()
{
    LogI() << "Start to monitor memory.";

    //std::ifstream file("/proc/meminfo");
    std::string line;
    uint64_t memFree = 0;
    bool report_flag = false;

    do
    {
        std::ifstream file("/proc/meminfo");
        while (std::getline(file, line))
        {
            std::istringstream iss(line);
            std::string key;
            unsigned long value;
            std::string unit;

            iss >> key >> value >> unit;
            if (key == "MemFree:")
            {
                memFree = value;
                LogI() << "Free memory is : " << memFree;
                break;
            }
        }
        memFree = memFree*1024;
        if(memFree < _threshold)
        {
            if(!report_flag)
            {
                //report to kernel
                LogW() << "Free memory is under the threshold,current is: " << memFree;
                report_flag = true;
            }
        }
        else
        {
            report_flag = false;
        }
        sleep(1);
    } while (!_stop);

    LogI() << "End to monitor memory.";
}

#endif
}
}

