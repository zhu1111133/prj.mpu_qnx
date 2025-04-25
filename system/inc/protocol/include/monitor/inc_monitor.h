/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================


#ifndef INC_MONITOR_H
#define INC_MONITOR_H

#include <sys/mman.h>
#include <fcntl.h>
#include <semaphore.h>
#include <condition_variable>
#include <thread>
#include <string>
#include <memory>
#include <atomic>
#include <mutex>
#include <deque>
#include <map>
#include <set>
#include <algorithm>
#include <stdexcept>



#include "monitor/inc_monitor_shared.h"
#include "config/inc_config.h"
#include "log/logger.h"

namespace platform {
namespace inc {

constexpr uint8_t ERR_HISTORY_MAX_NUM = 12;
constexpr int32_t EINC_LOG_MAX_LEN = 100;

#ifdef INC_UT
constexpr int32_t CYCLE_PERIOD = 5;    // Normal : Unit : s
#else
constexpr int32_t CYCLE_PERIOD = 60;   // UT : Unit : s
#endif

struct TransceiveStatT{
    uint64_t down_count;
    uint64_t down_err_count;
    uint64_t up_count;
    uint64_t up_err_count;
};

//ch_id << 8 | msg_id 
using ChMsgTransceiveStatT = std::map<uint16_t, TransceiveStatT>;

typedef struct {
    uint64_t roundtrip_delay;
} TransceiveDelayT;

typedef struct {
    TransceiveDelayT  min_delay;
    TransceiveDelayT  max_delay;
} TransceiveDelaySetT;


typedef struct {
    bool inDelayTest;
    TransceiveDelaySetT delay_stat;
    uint64_t start_time;
    uint64_t end_time;
} NodeDelayStatus;


typedef struct {
    int32_t      err_code;
    uint8_t  err_msg_id;
    uint8_t  err_ch;
    uint64_t err_ts;
} TransceiveErrT;

template <typename T, size_t MaxSize>
class CircularBuffer {
private:
    std::deque<T> buffer;

public:
    CircularBuffer()
    {
        buffer.resize(MaxSize);
    }

    void clear() {
        buffer.clear();
    }

    void insert(const T& element) {
        if (buffer.size() >= MaxSize) {
            buffer.pop_front();
        }
        buffer.push_back(element);
    }

    size_t size() const {
        return buffer.size();
    }

    size_t max_size() const {
        return MaxSize;
    }

    T& operator[](size_t index) {
        if (index >= buffer.size()) {
            throw std::out_of_range("Index out of range");
        }
        return buffer[index];
    }

    const T& operator[](size_t index) const {
        if (index >= buffer.size()) {
            throw std::out_of_range("Index out of range");
        }
        return buffer[index];
    }

    void print()
    {
        for(auto &err : buffer)
        {
            INC_LOGI << "error ch[" << HexFormat(err.err_ch)
                            << "], error msg_id[" << HexFormat(err.err_msg_id)
                            << "], error code[" << HexFormat(err.err_code)
                            << "]";
        }
    }
};

class IncMonitor {
public:
    static IncMonitor *getInstance();
    // delay();
    // linkStatus();
    // networkStatus();
    void init(std::string username);
    int32_t initShm();
    void start();
    void stop();
    void monitorLoop();
    void monitorShmLoop();
    uint16_t getChannelMsg(uint8_t msg_id, uint8_t ch_id);
    
    void countDownMsg(uint8_t msg_id, uint8_t node, uint8_t ch_id)
    {
        if(ch_id == CHAN_ID_INC_INTERNAL)
        {
            return;
        }

        _mtx_stat[node].lock();
        const uint16_t ch_msg = getChannelMsg(msg_id, ch_id);
        if(_statistics[node].find(ch_msg) != _statistics[node].end())
        {
            _statistics[node][ch_msg].down_count ++;
        }
        else
        {
            _statistics[node][ch_msg].down_count = 1;
            _statistics[node][ch_msg].down_err_count = 0;
            _statistics[node][ch_msg].up_count = 0;
            _statistics[node][ch_msg].up_err_count = 0;
        }
        _mtx_stat[node].unlock();
    }

    void countDownErrMsg(uint8_t msg_id, uint8_t node, uint8_t ch_id)
    {
        if(ch_id == CHAN_ID_INC_INTERNAL)
        {
            return;
        }


        _mtx_stat[node].lock();
        const uint16_t ch_msg = getChannelMsg(msg_id, ch_id);
        if(_statistics[node].find(ch_msg) != _statistics[node].end())
        {
            _statistics[node][ch_msg].down_err_count ++;
        }
        else
        {
            _statistics[node][ch_msg].down_count = 0;
            _statistics[node][ch_msg].down_err_count = 1;
            _statistics[node][ch_msg].up_count = 0;
            _statistics[node][ch_msg].up_err_count = 0;
        }
        _mtx_stat[node].unlock();
    }

    void countUpMsg(uint8_t msg_id, uint8_t node, uint8_t ch_id)
    {
        if(ch_id == CHAN_ID_INC_INTERNAL)
        {
            return;
        }

        _mtx_stat[node].lock();
        const uint16_t ch_msg = getChannelMsg(msg_id, ch_id);
        if(_statistics[node].find(ch_msg) != _statistics[node].end())
        {
            _statistics[node][ch_msg].up_count ++;
        }
        else
        {
            _statistics[node][ch_msg].down_count = 0;
            _statistics[node][ch_msg].down_err_count = 0;
            _statistics[node][ch_msg].up_count = 1;
            _statistics[node][ch_msg].up_err_count = 0;
        }
        _mtx_stat[node].unlock();
    }

    void countUpErrMsg(uint8_t msg_id, uint8_t node, uint8_t ch_id)
    {
        if(ch_id == CHAN_ID_INC_INTERNAL)
        {
            return;
        }
        
        _mtx_stat[node].lock();
        const uint16_t ch_msg = getChannelMsg(msg_id, ch_id);
        if(_statistics[node].find(ch_msg) != _statistics[node].end())
        {
            _statistics[node][ch_msg].up_err_count ++;
        }
        else
        {
            _statistics[node][ch_msg].down_count = 0;
            _statistics[node][ch_msg].down_err_count = 0;
            _statistics[node][ch_msg].up_count = 0;
            _statistics[node][ch_msg].up_err_count = 1;
        }
        _mtx_stat[node].unlock();
    }

    void printTransceiveStat();

    void clearErrorHistory();
    void raiseError(uint8_t node_id, uint8_t msg_id, uint8_t ch_id, int32_t err_code);
    void printErrorHistory(uint8_t node_id);

    void clearTransceiveDelay();
    void startDelayTest(uint8_t node_id);
    void endDelayTest(uint8_t node_id);
    bool inDelayTest(uint8_t node_id);
    void recordDelay(uint8_t node_id);
    void markTimestampT1(uint8_t node_id);
    void markTimestampT2(uint8_t node_id);
    void printTransceiveDelay(uint8_t node_id);

    void recordEincLog(uint8_t node, uint8_t* output, uint32_t len);

    void fillShmTransStat(uint8_t node_id);
    void fillShmTransDelay(uint8_t node_id);
    void fillShmEincErr(uint8_t node_id);
    #ifdef INJECT_FAULT
    void injectLoop();
    #endif

private:
    IncMonitor();
    ~IncMonitor()=default;

    IncMonitor(const IncMonitor&);
    IncMonitor& operator=(const IncMonitor&)&;

    static IncMonitor* _instance;
    static std::once_flag   _flag;

    std::map<uint8_t, std::mutex> _mtx_stat;

    std::map<uint8_t, ChMsgTransceiveStatT>  _statistics;

    std::mutex            _mtx_err_hist;

    std::map<uint8_t, CircularBuffer<TransceiveErrT, ERR_HISTORY_MAX_NUM>> _err_history_map;


    uint8_t               _delay_msg_id;
    std::vector<uint8_t>  _delay_msg_data;
    std::atomic<bool>     _do_monitor_loop;
    
    sem_t                 *_monitor_sem;
    int32_t               _shm_fd;
    MonitorShmT*          _monitor_shm;
    std::atomic<bool>     _do_monitor_shm_loop;
    std::shared_ptr<std::thread> _monitor_thread;
    std::shared_ptr<std::thread> _cmd_thread;
    std::string           _user_name;

    #ifdef INJECT_FAULT
    sem_t                 *_inject_sem;
    int32_t               _inject_shm_fd;
    ErrInjectShmT*        _inject_shm;
    std::shared_ptr<std::thread> _inject_thread;
    std::atomic<bool>     _do_inject_loop;
    #endif
    std::map<uint8_t, NodeDelayStatus> _delay_status_map;
};

}
}



#endif
