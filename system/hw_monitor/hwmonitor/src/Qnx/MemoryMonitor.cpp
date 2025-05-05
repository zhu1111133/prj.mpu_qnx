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

//#include <cstdio> /* PRQA S 5188 ++ #RB_DEVIATION_PJ-W3_qacpp_5188 */
#include "MemoryMonitor.h"
#include "SystemWrap.h"
#include "EplReporter.h"

#ifdef __linux__
#include <errno.h>
#include <string.h>
#endif

using bosch::hwmonitor::common::EPLReporter; /*PRQA S 0-9999 EOF*/

static const char units[6][3] = { " B", "KB", "MB", "GB", "TB", "PB" };

constexpr int32_t LOW_MEM_PULSE_CODE  = (_PULSE_CODE_MINAVAIL + 3);
constexpr int32_t EXIT_LOOP_PULSE_CODE = (_PULSE_CODE_MINAVAIL + 2);

//  0 for the total memory, or 1 for resident memory
#define TOTAL_MEMORY 0
#define RESIDENT_MEMORY 1

//orin EPL_REPORT_ID is 0x2203, j6 here is equal to module id is 0x1000
#define EPL_REPORT_ID 0x1000
#define EPL_ERROR_CODE_LOW_MEM 0x01
#define ERR_OCCURED  2
#define ERR_VANISH   1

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

        /* we need a channel to receive the pulse notification on */
        _chid = WARP.ipc().w_ChannelCreate(_NTO_CHF_COID_DISCONNECT | _NTO_CHF_UNBLOCK);
        if (_chid == -1)
        {
            LogW() << "ChannelCreate failed errno : " << strerror(errno) << "(" << errno << ")";
            break;
        }

        _coid = WARP.ipc().w_ConnectAttach(ND_LOCAL_NODE, 0, _chid, _NTO_SIDE_CHANNEL, 0);
        if (_coid == -1)
        {
            LogW() << "ConnectAttach failed errno : " << strerror(errno) << "(" << errno << ")";
            WARP.ipc().w_ChannelDestroy(_chid);
            _chid = -1;
            _coid = -1;
            break;
        }

        LogI() << "ConnectAttach success";

        //
        struct sigevent actionEvent = { };
        SIGEV_PULSE_INIT(&actionEvent, _coid, SIGEV_PULSE_PRIO_INHERIT, LOW_MEM_PULSE_CODE, _threshold);

        SIGEV_MAKE_UPDATEABLE( &actionEvent );

        if (0 != WARP.ipc().w_MsgRegisterEvent( &actionEvent, SYSMGR_COID )) {
            std::cerr << "MsgRegisterEvent() failed : " << strerror(errno);
            LogW() << "Failed to MsgRegisterEvent. errno : " << strerror(errno) << "(" << errno << ")";

            break;
        }

        _freeMemActionID = WARP.ipc().w_procmgr_value_notify_add(PROCMGR_VALUE_FREE_MEM | PROCMGR_VALUE_TRIGGER_DOWN,
                           TOTAL_MEMORY, _threshold, &actionEvent);
        if (_freeMemActionID == -1) {
            LogW() << "Failed to add notify. errno : " << strerror(errno) << "(" << errno << ")";
            break;
        }

        int32_t level = -1;
        auto b = blockSize(_threshold, &level);
        LogW() << "Action : LOW_MEM_PULSE_CODE has been added for _threshold: "
               << b << " " << (level > 0 ? units[level] : "") << "<" << _threshold << "> "
               << " freeMemActionId " << _freeMemActionID;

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

    if (_freeMemActionID != -1) {
        int32_t ret = WARP.ipc().w_procmgr_event_notify_delete(_freeMemActionID);
#ifndef __linux__
        if (ret < 0) {
            LogI() << "Delete Notifier["<<_freeMemActionID << "] failed, errno: " << strerror(errno) << "(" << errno << ")";
        }
#endif
        _freeMemActionID = -1;
    }

    // WARP.ipc().w_MsgSendPulse(_coid, SIGEV_PULSE_PRIO_INHERIT, EXIT_LOOP_PULSE_CODE, 0);
    if (_chid != -1) {
        int32_t ret = WARP.ipc().w_ChannelDestroy(_chid);
#ifndef __linux__
        if (ret < 0) {
            LogI() << "Destory Channel ["<< _chid << "] failed, errno: " << strerror(errno) << "(" << errno << ")";
        }
#endif
        _chid = -1;
    }

    if (_actionHandlerThread != 0) {
        WARP.thread().w_pthread_join(_actionHandlerThread, nullptr);
        _actionHandlerThread = 0;
    }

}

void * MemoryMonitor::threadRun(void *arg)
{
    MemoryMonitor *pThat = reinterpret_cast<MemoryMonitor*>(arg);
    if (pThat != nullptr) {
        pThat->actionHandlerThreadFunction();
    }
    return nullptr;
}

/**
 * @brief function to perform the action corresponding to the _threshold.
 *
 */
void MemoryMonitor::actionHandlerThreadFunction()
{

    LogI() << "Start to monitor memory.";
    do
    {
        struct _pulse pulse = { };
        if (WARP.ipc().w_MsgReceivePulse(_chid, &pulse, sizeof(pulse), nullptr) != 0)
        {
            LogW() << "MsgReceivePulse failed errno : " << strerror(errno) << "(" << errno << ")";
            continue;
        }
        /* Process the received pulse */
        switch (pulse.code)
        {
        case (LOW_MEM_PULSE_CODE):
        {
            int32_t level = -1;
            auto b = blockSize(_threshold, &level);
            /* Write error log to log */
            LogW() << "ERROR : Available RAM memory reached _threshold : "
                   << b << " " << (level > 0 ? units[level] : "") << "<" << _threshold << "> "
                   << " sival_int " << pulse.value.sival_int
                   << " current " << WARP.ipc().w_procmgr_value_current(_freeMemActionID);

            std::cout << "ERROR : Available RAM memory reached _threshold : " << (_threshold/1024) << " KB"
                      << " sival_int " << pulse.value.sival_int
                      << " current " << WARP.ipc().w_procmgr_value_current(_freeMemActionID) << std::endl;

            /* report error log via EPL */
            EPLReporter reporter(EPL_REPORT_ID);
            auto ret = reporter.report(EPL_ERROR_CODE_LOW_MEM,ERR_OCCURED);
            if (ret != 0) {
                LogW() << "Report Error Via EPL failed: " << ret;
            }
        }
        break;
        case (EXIT_LOOP_PULSE_CODE):
        {
            LogW() << "Exit Monitor Loop";
        }
        break;
        default:
            LogW() << "Invalid pulse received : " << pulse.code;
        }
    } while (!_stop);

    LogI() << "End to monitor memory.";
}

}
}

