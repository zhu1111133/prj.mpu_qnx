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

#include <cstdlib>
#include <functional>

#include "../inc/einc_client_handler.h"
#include "../../common/inc/einc_log.h"
#include "../../common/inc/einc_config.h"
#include "error/error_code.h"

using namespace wave3::einc;  /*PRQA S 2519*/
using namespace platform::inc;

/**
 * @brief Construct a new Client Monitor Shm:: Client Monitor Shm object
 * 
 */
/* PRQA S 2895 EOF #RB_DEVIATION_PJ-W3_qacpp_2895 */
/* PRQA S 3080 EOF #RB_DEVIATION_PJ-W3_qacpp_3080 */
ClientMonitorShm::ClientMonitorShm()
{
    _monitor_sem = SEM_FAILED;
    _shm_fd = -1;
    _monitor_shm = nullptr;
}

ClientMonitorShm& ClientMonitorShm::getInstance()
{
    static ClientMonitorShm  obj;  /* PRQA S 2328 #RB_DEVIATION_PJ-W3_qacpp_2328 */
    return obj;
}

/*PRQA S 3224 EOF #RB_DEVIATION_PJ-W3_qacpp_3224*/
/*PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600*/
void ClientMonitorShm::init()
{
    std::string sem_name = "/INC" + MON_SEM_NAME;
    _monitor_sem = sem_open(sem_name.c_str(), O_EXCL);
    if (_monitor_sem == SEM_FAILED) 
    {
        C_LOG_ERR("unable to open semaphore, error =%s\n", strerror(errno)); /*PRQA S 4751 EOF*/
        return;
    }

    std::string shm_name = "/INC" + MON_SHM_NAME;
    _shm_fd = shm_open(shm_name.c_str(), O_RDWR| O_EXCL, 0666);
    if (_shm_fd == -1)
    {
        C_LOG_ERR("shm_open failed, error =%s\n", strerror( errno ));
        static_cast<void>(sem_close(_monitor_sem));
        _monitor_sem = SEM_FAILED;
        return;
    }

    if( ftruncate( _shm_fd, sizeof(MonitorShmT) ) == -1 ) 
    {
        C_LOG_ERR("ftruncate error:%s\n", strerror( errno ));
        static_cast<void>(close(_shm_fd));
        _shm_fd = -1;
        
        static_cast<void>(sem_close(_monitor_sem));
        _monitor_sem = SEM_FAILED;

        return;
    }

    void* shm_tmp = mmap(nullptr, sizeof(MonitorShmT), PROT_READ | PROT_WRITE, MAP_SHARED, _shm_fd, 0);
    if (shm_tmp == MAP_FAILED)
    {
        C_LOG_ERR("MonitorObjShmT mmap failed, error =%s\n", strerror( errno ));
        static_cast<void>(close(_shm_fd));
        _shm_fd = -1;

        std::ignore = sem_close(_monitor_sem);
        _monitor_sem = SEM_FAILED;        
    }
    else
    {
        _monitor_shm = static_cast<MonitorShmT *>(shm_tmp);
    }

    return;
}

void ClientMonitorShm::qry(uint8_t cmd, uint8_t node_id)
{
    if(_monitor_sem == SEM_FAILED || _monitor_shm == nullptr)
    {
        C_LOG_ERR("ClientMonitorShm::qry, invalid sem or shm handler\n");
        return;
    }

    switch(cmd)
    {
    case MON_CMD_QRY_TRANS_STATUS:
        clearTransStatus();
        break;
    case MON_CMD_QRY_TRANS_DELAY:
        clearDelayStatus();
        break;
    case MON_CMD_QRY_EINC_ERR:
        clearEincErr();
        break;
    default:
        C_LOG_ERR("ClientMonitorShm::qry clear, invalid cmd %d\n", static_cast<int32_t>(cmd));
        return; //note
    }

    _monitor_shm->monitor_cmd.cmd = cmd;
    _monitor_shm->node_id = node_id;
    std::ignore = sem_post(_monitor_sem);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::ignore = sem_wait(_monitor_sem);

    switch(cmd)
    {
    case MON_CMD_QRY_TRANS_STATUS:
        traceTransStatus();
        break;
    case MON_CMD_QRY_TRANS_DELAY:
        traceDelayStatus();
        break;
    case MON_CMD_QRY_EINC_ERR:
        traceEincErr();
        break;
    default:
        C_LOG_ERR("ClientMonitorShm::qry trace, invalid cmd %d\n", static_cast<int32_t>(cmd));
        break;
    }

    return;
}

void ClientMonitorShm::traceTransStatus() const
{
    if(_monitor_shm == nullptr)
    {
        C_LOG_ERR("traceTransStatus, invalid _monitor_shm\n");
        return;
    }

    C_LOG_INFO("Print transceive status:\n");

    uint8_t cur_ch_id = CHAN_ID_INVALID;
    /*PRQA S 4687 EOF #RB_DEVIATION_PJ-W3_qacpp_4687*/
    for(int32_t i = 0; i < static_cast<int32_t>(MON_SHM_NUM_CHANNEL * MON_SHM_NUM_MSG_PER_CHANNEL); i ++)
    {
        uint8_t ch_id = static_cast<uint8_t>(_monitor_shm->trans_stat[i].ch_msg_id >> 8 & 0x00ff);
        if ((_monitor_shm->trans_stat[i].ch_msg_id == 0)
                && (_monitor_shm->trans_stat[i].up_count == 0)
                && (_monitor_shm->trans_stat[i].up_err_count == 0)
                && (_monitor_shm->trans_stat[i].down_count == 0)
                && (_monitor_shm->trans_stat[i].down_err_count == 0))
        {
            break;
        }

        if(ch_id == CHAN_ID_INVALID)
        {
            static_cast<void>(printf("Channel ID [%x], name [%s]\n", ch_id, "CHAN_ID_INVALID"));
        }else if(ch_id != cur_ch_id)
        {
            std::string ch_name;
            EincConfig::getInstance()->getChannelName(ch_id, ch_name);
            static_cast<void>(printf("Channel ID [%x], name [%s]\n", ch_id, ch_name.c_str()));
            cur_ch_id = ch_id;
        }
        uint8_t msg_id = static_cast<uint8_t>(_monitor_shm->trans_stat[i].ch_msg_id & 0x00ff);
        static_cast<void>(printf("\tMsg ID [%x], up count [%lu], up error [%lu], down count [%lu], down error [%lu]\n",
             msg_id,
             _monitor_shm->trans_stat[i].up_count,
             _monitor_shm->trans_stat[i].up_err_count,
             _monitor_shm->trans_stat[i].down_count,
             _monitor_shm->trans_stat[i].down_err_count
             ));
    }

    return;
}

void ClientMonitorShm::traceDelayStatus() const
{
    if(_monitor_shm == nullptr)
    {
        C_LOG_ERR("traceDelayStatus, invalid _monitor_shm\n");
        return;
    }

    C_LOG_INFO("Print transceive delay to Master MCU:\n");

    static_cast<void>(printf("\tMin roundtrip delay [%lu]\n", _monitor_shm->delay_stat.min_delay));
    static_cast<void>(printf("\tMax roundtrip delay [%lu]\n", _monitor_shm->delay_stat.max_delay));

    return;
}

void ClientMonitorShm::traceEincErr() const
{
    if(_monitor_shm == nullptr)
    {
        C_LOG_ERR("traceEincErr, invalid _monitor_shm\n");
        return;
    }

    C_LOG_INFO("Print EINC error:\n");
    
    for(int32_t i = 0; i < MON_SHM_LEN_ERR_LIST; i ++)
    {
        static_cast<void>(printf("\tidx[%d], err_code[%x], msg_id[%x], ch_id[%x], timestamp[%lu]\n", 
                                i, 
                                _monitor_shm->err_stat[i].err_code, 
                                _monitor_shm->err_stat[i].err_msg_id,
                                _monitor_shm->err_stat[i].err_ch,
                                _monitor_shm->err_stat[i].err_ts ));
    }
}

void ClientMonitorShm::clearTransStatus()
{
    if(_monitor_shm == nullptr)
    {
        C_LOG_ERR("clearTransStatus, invalid _monitor_shm\n");
        return;
    }

    for(int32_t i = 0; i < static_cast<int32_t>(MON_SHM_NUM_CHANNEL * MON_SHM_NUM_MSG_PER_CHANNEL); i ++)
    {
        _monitor_shm->trans_stat[i].ch_msg_id = 0x0000;
        _monitor_shm->trans_stat[i].up_count = 0;
        _monitor_shm->trans_stat[i].up_err_count = 0;
        _monitor_shm->trans_stat[i].down_count = 0;
        _monitor_shm->trans_stat[i].down_err_count = 0;
    }

    std::ignore = msync(reinterpret_cast<void*>(_monitor_shm), sizeof(MonitorShmT), MS_SYNC);

    return;
}

void ClientMonitorShm::clearDelayStatus()
{
    if(_monitor_shm == nullptr)
    {
        C_LOG_ERR("clearDelayStatus, invalid _monitor_shm\n");
        return;
    }

    _monitor_shm->delay_stat.min_delay = 0;
    _monitor_shm->delay_stat.max_delay = 0;

    std::ignore = msync(reinterpret_cast<void*>(_monitor_shm), sizeof(MonitorShmT), MS_SYNC);

    return;
}

void ClientMonitorShm::clearEincErr()
{
    if(_monitor_shm == nullptr)
    {
        C_LOG_ERR("clearEincErr, invalid _monitor_shm\n");
        return;
    }
    
    for(int32_t i = 0; i < MON_SHM_LEN_ERR_LIST; i ++)
    {       
        _monitor_shm->err_stat[i].err_code = ERR_NONE; 
        _monitor_shm->err_stat[i].err_msg_id = 0x00;
        _monitor_shm->err_stat[i].err_ch = CHAN_ID_INVALID;
        _monitor_shm->err_stat[i].err_ts = 0;
    }

    std::ignore = msync(reinterpret_cast<void*>(_monitor_shm), sizeof(MonitorShmT), MS_SYNC);

    return;
}

/**
 * @brief Construct a new Client Monitor Shm:: Client Monitor Shm object
 * 
 */
ClientErrInjectShm::ClientErrInjectShm()
{
    _inject_sem = SEM_FAILED;
    _shm_fd = -1;
    _inject_shm = nullptr;
}

ClientErrInjectShm& ClientErrInjectShm::getInstance()
{
    static ClientErrInjectShm  obj;  /* PRQA S 2328 #RB_DEVIATION_PJ-W3_qacpp_2328 */
    return obj;
}

void ClientErrInjectShm::init()
{
    std::string sem_name = "/INC" + INJECT_SEM_NAME; 
    _inject_sem = sem_open(sem_name.c_str(), O_EXCL);
    if (_inject_sem == SEM_FAILED) 
    {
        C_LOG_ERR("unable to open semaphore, error =%s\n", strerror(errno)); /*PRQA S 4751 EOF*/
        return;
    }

    std::string shm_name = "/INC" + INJECT_SHM_NAME; 
    _shm_fd = shm_open(shm_name.c_str(), O_RDWR| O_EXCL, 0666);
    if (_shm_fd == -1)
    {
        C_LOG_ERR("shm_open failed, error =%s\n", strerror( errno ));
        std::ignore = sem_close(_inject_sem);
        _inject_sem = SEM_FAILED;
        return;
    }

    if( ftruncate( _shm_fd, sizeof(ErrInjectShmT) ) == -1 ) 
    {
        C_LOG_ERR("ftruncate error:%s\n", strerror( errno ));
        std::ignore = close(_shm_fd);
        _shm_fd = -1;
        
        std::ignore = sem_close(_inject_sem);
        _inject_sem = SEM_FAILED;

        return;
    }

    void* shm_tmp = mmap(nullptr, sizeof(ErrInjectShmT), PROT_READ | PROT_WRITE, MAP_SHARED, _shm_fd, 0);
    if (shm_tmp == MAP_FAILED)
    {
        C_LOG_ERR("MonitorObjShmT mmap failed, error =%s\n", strerror( errno ));
        std::ignore = close(_shm_fd);
        _shm_fd = -1;

        std::ignore = sem_close(_inject_sem);
        _inject_sem = SEM_FAILED;        
    }
    else
    {
        _inject_shm = static_cast<ErrInjectShmT *>(shm_tmp);
    }

    return;
}

void ClientErrInjectShm::injectErr(uint8_t dir, uint8_t trx_mode, uint8_t node_id, uint8_t ch_id, uint8_t idx)
{
    if(_inject_sem == SEM_FAILED || _inject_shm == nullptr)
    {
        C_LOG_ERR("ClientErrInjectShm::injectErr, invalid sem or shm handler\n");
        return;
    }

    _inject_shm->inject_dir = dir;
    _inject_shm->inject_trx_mode = trx_mode;
    _inject_shm->inject_node_id = node_id;
    _inject_shm->inject_ch_id = ch_id;
    _inject_shm->inject_fault = idx;
    _inject_shm->inject_ret = INJECT_ERR;

    std::ignore = msync(reinterpret_cast<void*>(_inject_shm), sizeof(ErrInjectShmT), MS_SYNC);

    std::ignore = sem_post(_inject_sem);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::ignore = sem_wait(_inject_sem);
    C_LOG_INFO("einctest injected [dir %d, trx_mode %d, node_id %d, ch_id %d, falut %d] resulted in %d\n", 
                                                static_cast<int32_t>(_inject_shm->inject_dir),
                                                static_cast<int32_t>(_inject_shm->inject_trx_mode),
                                                static_cast<int32_t>(_inject_shm->inject_node_id),
                                                static_cast<int32_t>(_inject_shm->inject_ch_id),
                                                static_cast<int32_t>(_inject_shm->inject_fault),
                                                static_cast<int32_t>(_inject_shm->inject_ret));

    return;
}


/**
 * @brief Construct a new Einc Client Handler:: Einc Client Handler object
 * 
 * @param inst_identifier 
 */
EincClientHandler::EincClientHandler(const ara::com::InstanceIdentifier& inst_identifier)
    : _einc_proxy(nullptr)
    , _inst_identifier(inst_identifier)
    , _wait_loopback(false)
    , _msg_id_loopback(0x00)
    , _msg_data_loopback{}
    , _time_stamp_t1(0)
{

}

bool EincClientHandler::findAndSubscribeEinc(bool is_send)
{
    bool ret = false;

    if (_einc_proxy == nullptr)
    {
        auto handle_ret = com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(_inst_identifier);

        if (handle_ret.HasValue())
        {
            C_LOG_INFO(" Doing find EINC service %s\n", _inst_identifier.ToString().data());
            auto service_handles = handle_ret.Value();
            if (0 != service_handles.size())
            {
                C_LOG_INFO(" Get einc service handle\n" );
                /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
                _einc_proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(service_handles[0U]);
                std::ignore = _einc_proxy->EventIncData.SetReceiveHandler( [=]() { EincClientHandler::eventIncDataHandler(is_send); }); /*PRQA S 3881 EOF*/
                std::ignore = _einc_proxy->EventIncData.Subscribe(5);

                std::ignore = _einc_proxy->EventIncStatus.SetReceiveHandler( [=]() { EincClientHandler::eventIncStatusHandler(is_send); });
                std::ignore = _einc_proxy->EventIncStatus.Subscribe(5);
                
                ret = true;
            }
            else
            {
                ret = false;
                C_LOG_ERR("Failed to get EINC service handle\n" );
            }
        }
        else
        {
            C_LOG_ERR("Faild to find EINC service %s\n", _inst_identifier.ToString().data());
            ret = false;
        }
    }

    return ret;
}
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
/* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
void EincClientHandler::eventIncDataHandler(bool is_send)
{
    auto result = _einc_proxy->EventIncData.GetNewSamples(
                    [&](const ara::com::SamplePtr<const IncData> sample)
                    {
                        if(!is_send)
                        {
                            C_LOG_INFO("On channel[%s], Recv Inc data from Node[%d], msg_id[%02x], msg_status[%d], msg_size[%d]: \n", 
                                    sample->channel.c_str(), static_cast<int32_t>(sample->origin), static_cast<int32_t>(sample->msg_id), 
                                    static_cast<int32_t>(sample->msg_status), static_cast<int32_t>(sample->msg_data.size()) );
                        
                            for(auto &elem : sample->msg_data)
                            {
                                static_cast<void>(printf("%02x ", elem));
                            }
                            static_cast<void>(printf("\n"));
                        }

                        if(sample->channel == "LoopbackTest")
                        {
                            struct timespec ts;
                            std::ignore = clock_gettime(CLOCK_REALTIME, &ts);
                            int64_t t2 = static_cast<int64_t>((ts.tv_sec*1000000) + (ts.tv_nsec/1000)); //micro sec
                            int64_t loopback_delay = static_cast<int64_t>(t2 - _time_stamp_t1);

                            C_LOG_INFO("Recv Loopback  data from node Node[%d], msg_id[%02x], msg_status[%d], msg_size[%d]:\n",
                                        (int32_t)sample->origin, (int32_t)sample->msg_id, (int32_t)sample->msg_status, (int32_t)sample->msg_data.size());
                            C_LOG_INFO("Calculate Loopback  delay = %ld usec\n", loopback_delay);

                            static_cast<void>(printf("\n"));

                            if(_wait_loopback)
                            {
                                _msg_id_loopback = sample->msg_id;
                                _msg_data_loopback = sample->msg_data;
                            }
                        }                        
                    });

    if (!result.HasValue())
    {
        C_LOG_ERR("No EINC data samples received!\n");
    }
}

void EincClientHandler::eventIncStatusHandler(bool is_send) const
{
    auto result = _einc_proxy->EventIncStatus.GetNewSamples(
                    [&](const ara::com::SamplePtr<const IncStatus> sample)
                    {
                        if(!is_send)
                        {
                            C_LOG_INFO("Recv EINC status : %d\n", sample->inc_status);
                        }
                    });

    if (!result.HasValue())
    {
        C_LOG_ERR("No EINC status samples received!\n");
    }
}

int32_t EincClientHandler::sendEincData(bool sync, uint8_t dest, const std::string& channel, uint8_t msg_id, std::vector<uint8_t> msg_data)
{
    if (_einc_proxy != nullptr)
    {
        if(channel == "LoopbackTest")
        {
            struct timespec ts;
            std::ignore = clock_gettime(CLOCK_REALTIME, &ts);
            _time_stamp_t1 = static_cast<int64_t>((ts.tv_sec*1000000) + (ts.tv_nsec/1000)); //micro sec
            C_LOG_INFO("Record time stamp T1 = %ld, usec\n", _time_stamp_t1);
        }

        if(!sync)
        {
            C_LOG_INFO("sendEincDataAAAAsync %lu\n", (msg_data.size() + 1)); /*PRQA S 3135, 3151*/
            _einc_proxy->MethodSendIncDataAsync(dest, channel, msg_id, msg_data);
            return 0;
        }
        else
        {
            C_LOG_INFO("sendEincDataSSSSSync\n");
            auto send_ret = _einc_proxy->MethodSendIncDataSync(dest, channel, msg_id, msg_data);
            int32_t ret = send_ret.get().res; /*PRQA S 0469*/
            C_LOG_INFO("Send result = %d\n", ret);
            
            if(channel == "LoopbackTest")
            {
                struct timespec ts;
                std::ignore = clock_gettime(CLOCK_REALTIME, &ts);
                int64_t t3 = static_cast<int64_t>((ts.tv_sec*1000000) + (ts.tv_nsec/1000)); //micro sec
                int64_t loopback_delay2 = static_cast<int64_t>(t3 - _time_stamp_t1);
                C_LOG_INFO("Recv ack, Calculate Loopback  delay = %ld usec\n", loopback_delay2);
            }
            return ret;
        }
    }
    else
    {
        C_LOG_ERR("Invalid _einc_proxy\n");
        return -1;
    }
}
