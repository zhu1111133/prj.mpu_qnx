/**
 * @swcomponent resource-monitor
 * @{
 * @file CpuMonitor.cpp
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
#include "CpuMonitor.h"
#include "SystemWrap.h"
#include "EplReporter.h"
#include <ctime> /* PRQA S 5186 ++ #RB_DEVIATION_PJ-W3_qacpp_5186 */
#include <sys/types.h>
#include <sys/procfs.h>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <vector>
#ifdef UNITTEST
#include "SystemTypes.h"
#endif
#ifdef __linux__
#include <errno.h>
#include <string.h>
#endif

using namespace bosch::hwmonitor::common; /*PRQA S 0-9999 EOF*/

#define TIME_COUNT_60S 30
#ifdef QNX_VERSION
#define CPU_CORE_NUM 12
#define PROC_CPU_INFO_PATH "/proc/1/as"
#else
#define CPU_CORE_NUM 6
#define PROC_CPU_INFO_PATH "/proc/stat"
#endif
namespace bosch {
namespace hwmonitor {
/**
 * @brief Constructor of CpuMonitor class.
 * Creates a connection
 *
 */
CpuMonitor::CpuMonitor()
    : HWMObject("CpuMonitor")
    , _stop(false)
    , _chid(-1)
    , _coid(-1)
    , _threshold(0)
    , _actionHandlerThread(0)
    , _timeCount(0)
    , _reportEnable(false)
    , _warnStatus(false)
    , _diag_proxy()
    , _bootTimeWait(TIME_COUNT_60S)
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
bool CpuMonitor::initialize(uint64_t threshold)
{
    bool ret = false;
    do
    {
        _threshold = threshold;
        _stop = false;
        if (0!= WARP.thread().w_pthread_create(&_actionHandlerThread, nullptr, &CpuMonitor::threadRun, this)) {
            LogE() << "Failed to create Thread for CPU loading Monitor. errno: " << strerror(errno) << "(" << errno << ")";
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
void CpuMonitor::release()
{
    _stop = true;

    if (_actionHandlerThread != 0) {
        WARP.thread().w_pthread_join(_actionHandlerThread, nullptr);
        _actionHandlerThread = 0;
    }

}
#ifdef QNX_VERSION
int32_t CpuMonitor::get_idle_sutime(uint64_t* const ptime, const int32_t& core_num)
{
    char    as_path[256] = { 0 };
    snprintf(as_path, sizeof(as_path), PROC_CPU_INFO_PATH);
    int32_t as_fd = -1;

    as_fd = WARP.system().w_open(as_path, O_RDONLY);
    if(as_fd == -1)
    {
        LogW() << "CPU loading monitor:Fail to open file, error code:" << errno;
        return errno;
    }

    procfs_info info;
    int32_t err = 0;
    if ((err = WARP.system().w_devctl(as_fd, DCMD_PROC_INFO, &info,sizeof(info), 0)) != EOK)
    {
        WARP.system().w_close(as_fd);
        LogW() << "CPU loading monitor:Fail to devctl, error code: " << err;
        return err;
    }

    if (_NTO_PF_ZOMBIE & info.flags)
    {
        WARP.system().w_close(as_fd);
        LogW() << "CPU loading monitor: Found one proc 1 runs as ZOMBIE";
        return -1;
    }

    for (int tid = 1; tid <= core_num; tid++)
    {
        procfs_status status;
        status.tid = tid;
        int err = WARP.system().w_devctl(as_fd, DCMD_PROC_TIDSTATUS, &status, sizeof(status), 0);
        if (err != EOK)
        {
            LogW() << "CPU loading monitor:Fail to devctl, error code: " << err;
            return err;
        }
        *(ptime + tid -1) = status.sutime;
    }

    close(as_fd);

    return 0;
}
#else
int32_t CpuMonitor::get_idle_sutime(std::vector<CpuTimeInfo>& timeInfo, const int32_t& core_num)
{
	//*ptime = 0;
    std::ifstream file(PROC_CPU_INFO_PATH);
	std::string line;
	CpuTimeInfo cpuData;

	if (!std::getline(file, line))
	{
		LogE() << "Fail to parse general CPU loading info";
		return -1;
	}

    for (int tid = 1; tid <= core_num; tid++)
    {
		if (std::getline(file, line)) 
		{
			std::istringstream isstr(line);
			if (isstr >> cpuData.coreName 
					>> cpuData.user 
					>> cpuData.nice 
					>> cpuData.system 
					>> cpuData.idle
					>> cpuData.iowait 
					>> cpuData.irq 
					>> cpuData.softirq 
					>> cpuData.steal
					>> cpuData.guest 
					>> cpuData.guest_nice)
		    {
		    	//succeed in parsing core loading info
		    	cpuData.totalTime = cpuData.user + cpuData.nice + cpuData.system + cpuData.idle + cpuData.iowait + \
		    	                    cpuData.irq + cpuData.softirq + cpuData.steal + cpuData.guest + cpuData.guest_nice;
		    	
		    	timeInfo.push_back(cpuData);
			}
		}

    }
	
    return 0;
}
#endif
int32_t CpuMonitor::calculate_idle_load(const int32_t& calc_interval)
{
    bool waring_flag = false;
    //std::chrono::time_point<std::chrono::steady_clock> start_time = std::chrono::steady_clock::now();
    //uint64_t start_idle_time[CPU_CORE_NUM] = {0};
    //uint64_t end_idle_time[CPU_CORE_NUM] = {0};
    std::vector<CpuTimeInfo> preTimeInfo;
	std::vector<CpuTimeInfo> currTimeInfo;

    int32_t ret = get_idle_sutime(preTimeInfo, CPU_CORE_NUM);
    if(ret)
    {
        return ret;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(calc_interval));
    //std::chrono::time_point<std::chrono::steady_clock> end_time = std::chrono::steady_clock::now();
    ret = get_idle_sutime(currTimeInfo, CPU_CORE_NUM);
    if(ret)
    {
        return ret;
    }

    //int64_t real_interval = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count();
    float percent[CPU_CORE_NUM];
    float tmp_threshold = static_cast<float>(100-_threshold);
    for (int16_t i = 0; i < CPU_CORE_NUM; i++)
    {
        //auto start_time = static_cast<float>(start_idle_time[i]);
        //auto end_time = static_cast<float>(end_idle_time[i]);
        auto tmp_interval = currTimeInfo[i].totalTime - preTimeInfo[i].totalTime;
		auto interval = static_cast<float>(tmp_interval);
        percent[i] = (currTimeInfo[i].idle - preTimeInfo[i].idle)/interval*100;

        if(percent[i] < tmp_threshold)
        {
            waring_flag = true;
        }
    }

    _timeCount ++;
    if(_timeCount >= _bootTimeWait)
    {
        //enable report flag after boot 60s
        _reportEnable = true;
    }

    if(_reportEnable)
    {
        if(_warnStatus != waring_flag)
        {
            if(waring_flag)
            {
                //report DTC
#ifdef QNX_VERSION
#ifdef _WAVE33_P_
                _diag_proxy.setEventStatus(EventID_type::FAULT_Main_SOC_Load_High,EventStatus_type::FAULT_STATUS_FAILED);
#else
                _diag_proxy.setEventStatus(EventID_type::FAULT_Slave_SOC_Load_High,EventStatus_type::FAULT_STATUS_FAILED);
#endif
#endif
            }
            else
            {
                //report DTC clearing
#ifdef QNX_VERSION     
#ifdef _WAVE33_P_
                _diag_proxy.setEventStatus(EventID_type::FAULT_Main_SOC_Load_High,EventStatus_type::FAULT_STATUS_PASSED);
#else
                _diag_proxy.setEventStatus(EventID_type::FAULT_Slave_SOC_Load_High,EventStatus_type::FAULT_STATUS_PASSED);
#endif
#endif
            }
            _warnStatus = waring_flag;
        }
    }

    if(waring_flag)
    {
        /* output warning log */
        LogW() << "Warnning : CPU loading reached threshold: " << _threshold;

        //std::cout << "Warnning : CPU loading reached _threshold : " << std::endl;
        for (int16_t i = 0; i < CPU_CORE_NUM; i++)
        {
            std::ostringstream tmp_percent;
            tmp_percent << std::fixed << std::setprecision(2) << percent[i];
            LogW() << "CPU " << i << " idle: " << "<" << tmp_percent.str() << "% > ";
        }

        waring_flag = false;
    }


    return 0;
}


void * CpuMonitor::threadRun(void *arg)
{
    CpuMonitor *pThat = reinterpret_cast<CpuMonitor*>(arg);
    if (pThat) {
        pThat->actionHandlerThreadFunction();
    }
    return nullptr;
}

/**
 * @brief function to perform the action corresponding to the _threshold.
 *
 */
void CpuMonitor::actionHandlerThreadFunction()
{

    LogI() << "Start to monitor CPU loading.";
    do
    {
        if(CpuMonitor::calculate_idle_load(2000))
        {
            _stop = true;
            LogE() << "Failed to monitor CPU loading, thread exit.";
        }

    } while (!_stop);

    LogI() << "End to monitor CPU loading.";
}

}
}

