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
#ifndef _EINC_CLIENT_HANDLER_H_
#define _EINC_CLIENT_HANDLER_H_ /*PRQA S 5003 ++*/

#include <string>
#include <memory>
#include <sys/mman.h>
#include <fcntl.h>
#include <semaphore.h>

#include "ara/com/types.h"

#include "com/bosch/wave3/einc/eincinterface_proxy.h"
#include "com/bosch/wave3/einc/eincinterface_common.h"

#include "monitor/inc_monitor_shared.h"

namespace wave3 {
namespace einc {
 
class ClientMonitorShm {
public:
    static ClientMonitorShm& getInstance();
    void init();
    void qry(uint8_t cmd, uint8_t node_id);
    void traceTransStatus() const;
    void traceDelayStatus() const;
    void traceEincErr() const;

    void clearTransStatus();
    void clearDelayStatus();
    void clearEincErr();
private:
    ClientMonitorShm();
    ~ClientMonitorShm() = default;

    ClientMonitorShm(const ClientMonitorShm&);
    ClientMonitorShm& operator=(const ClientMonitorShm&);
    
    sem_t                 *_monitor_sem;
    int32_t                   _shm_fd;   
    platform::inc::MonitorShmT*          _monitor_shm;
};

class ClientErrInjectShm {
public:
    static ClientErrInjectShm& getInstance();
    void init();
    void injectErr(uint8_t dir, uint8_t trx_mode, uint8_t node_id, uint8_t ch_id, uint8_t idx);
private:
    ClientErrInjectShm();
    ~ClientErrInjectShm() = default;

    ClientErrInjectShm(const ClientErrInjectShm&);
    ClientErrInjectShm& operator=(const ClientErrInjectShm&);
    
    sem_t                 *_inject_sem;
    int32_t                   _shm_fd;   
    platform::inc::ErrInjectShmT*          _inject_shm;
};

class EincClientHandler
{
public:
    explicit EincClientHandler(const ara::com::InstanceIdentifier& inst_identifier);
    ~EincClientHandler() = default;

    bool findAndSubscribeEinc(bool is_send);
    int32_t sendEincData(bool sync, uint8_t dest, const std::string& channel, uint8_t msg_id, std::vector<uint8_t> msg_data);

    void eventIncStatusHandler(bool is_send) const;
    void eventIncDataHandler(bool is_send);

    inline void clearLoopback()
    {
        _wait_loopback = false;
        _msg_id_loopback = 0x00;
        _msg_data_loopback.clear();
    }

    inline void setLoopback()
    {
        _wait_loopback = true;
    }

    inline bool cmpLoopback(const uint8_t msg_id, const std::vector<uint8_t>& msg_data) const
    {
        return ((msg_id == _msg_id_loopback) && (msg_data == _msg_data_loopback));
    }
private:
    EincClientHandler(const EincClientHandler&);
    EincClientHandler& operator=(const EincClientHandler&);

    std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy> _einc_proxy;
    ara::com::InstanceIdentifier _inst_identifier; 
    bool _wait_loopback;
    uint8_t _msg_id_loopback;
    std::vector<uint8_t> _msg_data_loopback;
    int64_t _time_stamp_t1;
};

}
}

#endif
