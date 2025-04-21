#include <cstring>
#include <cerrno>
#include <thread>
#include <chrono>
#include "error/error_code.h"
#include "monitor/inc_monitor.h"
#include "config/inc_config.h"
#include "inc_protocol/inc_router.h"

namespace platform {
namespace inc {

IncMonitor* IncMonitor::_instance = nullptr;

std::once_flag IncMonitor::_flag;

IncMonitor::IncMonitor()
    : _mtx_stat{}
    , _statistics{}
    , _mtx_err_hist() /*PRQA S 4050 ++*/
    , _err_history_map{}
    , _delay_msg_id(0xaa)
    , _delay_msg_data(100, 0xaa)
    , _do_monitor_loop(false)
    , _monitor_sem{SEM_FAILED}
    , _shm_fd(-1)
    , _monitor_shm(nullptr)
    , _do_monitor_shm_loop(false)
    , _monitor_thread(nullptr)
    , _cmd_thread(nullptr)
    , _user_name("inc")
    #ifdef INJECT_FAULT
    , _inject_sem{SEM_FAILED}
    , _inject_shm_fd(-1)
    , _inject_thread(nullptr)
    , _do_inject_loop(false)
    #endif
    , _delay_status_map{}
{
    clearErrorHistory();
    clearTransceiveDelay();
}

IncMonitor* IncMonitor::getInstance()
{
    if(_instance == nullptr)
    {
        std::call_once(_flag, []() {
            _instance = new IncMonitor(); //new(std::nothrow)
        });
    }

    return _instance;
}

void IncMonitor::init(std::string username)
{
    INC_LOGI << "IncMonitor::init";
    _user_name = username;

    // init Monitor shmem
    std::string sem_name = "/" + _user_name + MON_SEM_NAME;
    _monitor_sem = sem_open(sem_name.c_str(), O_CREAT, 0666, 0);
    INC_LOGI << "monitor_sem : " << _monitor_sem;
    if (_monitor_sem == SEM_FAILED) 
    {
        /*PRQA S 4751 EOF #The is Risk-Free.*/
        INC_LOGE << "unable to create semaphore, sem name = " << sem_name << " error =" << strerror(errno);
        return;
    }

    #ifdef INJECT_FAULT
    // init inject sem
    std::string inject_sem_name = "/" + _user_name + INJECT_SEM_NAME;
    _inject_sem = sem_open(inject_sem_name.c_str(), O_CREAT | O_EXCL, 0666, 0);
    INC_LOGI << "_inject_sem : " << _inject_sem;
    if (_inject_sem == SEM_FAILED) 
    {
        INC_LOGE << "unable to create semaphore, sem name =" << inject_sem_name << "error =" << strerror(errno);
        return;
    }
    #endif

    const int32_t ret = initShm();
    if(ret < 0)
    {
        static_cast<void>(sem_close(_monitor_sem));
        static_cast<void>(sem_unlink(sem_name.c_str()));
        _monitor_sem = SEM_FAILED;
    }
    return;
}

int32_t IncMonitor::initShm()
{
    // init monitor shm
    std::string shm_name = "/" + _user_name + MON_SHM_NAME;
    _shm_fd = shm_open(shm_name.c_str(), O_RDWR | O_CREAT, 0666);
    if (_shm_fd == -1)
    {
        INC_LOGE << "IncMonitor shm_open failed, name =" << shm_name
             <<   "with(O_RDWR | O_CREAT | O_EXCL), mFlags = 0x66, error =" << strerror( errno );
       
        return -1;
    }

    if( ftruncate( _shm_fd, sizeof(MonitorShmT) ) == -1 ) 
    {
        INC_LOGE << "ftruncate error:" << strerror( errno );
        static_cast<void>(close(_shm_fd));
        static_cast<void>(shm_unlink(shm_name.c_str()));
        _shm_fd = -1;

        return -1;
    }
    /*PRQA S 4117 1 #This is Risk-Free.*/
    void* shm_tmp = mmap(nullptr, sizeof(MonitorShmT), PROT_READ | PROT_WRITE, MAP_SHARED, _shm_fd, 0); 
    if (shm_tmp == MAP_FAILED)
    {
        INC_LOGE << "MonitorObjShmT mmap failed, error = " << strerror( errno );
        static_cast<void>(close(_shm_fd));
        static_cast<void>(shm_unlink(shm_name.c_str()));
        _shm_fd = -1;

        return -1;
    }
    else
    {
        _monitor_shm = static_cast<MonitorShmT *>(shm_tmp);
    }



    #ifdef INJECT_FAULT
    // init inject shm
    std::string inject_shm_name = "/" + _user_name + INJECT_SHM_NAME;

    _inject_shm_fd = shm_open(inject_shm_name.c_str(), O_RDWR | O_CREAT | O_EXCL, 0666);
    if (_shm_fd == -1)
    {
        INC_LOGE << "EincErrInjectHandler shm_open failed, name =" << inject_shm_name
             <<   "with(O_RDWR | O_CREAT | O_EXCL), mFlags = 0x66, error =" << strerror( errno );
        static_cast<void>(sem_close(_inject_sem));
        _inject_sem = SEM_FAILED;
        return -1;
    }

    if( ftruncate( _inject_shm_fd, sizeof(ErrInjectShmT) ) == -1 ) 
    {
        INC_LOGE << "ftruncate error:" << strerror( errno );
        static_cast<void>(close(_inject_shm_fd));
        _inject_shm_fd = -1;
        
        static_cast<void>(sem_close(_inject_sem));
        _inject_sem = SEM_FAILED;

        return -1;
    }

    void* inject_shm_tmp = mmap(nullptr, sizeof(ErrInjectShmT), PROT_READ | PROT_WRITE, MAP_SHARED, _inject_shm_fd, 0);
    if (shm_tmp == MAP_FAILED)
    {
        INC_LOGE << "ErrInjectShmT mmap failed, error =" << strerror( errno );
        static_cast<void>(close(_inject_shm_fd));
        _inject_shm_fd = -1;

        static_cast<void>(sem_close(_inject_sem));
        _inject_sem = SEM_FAILED;
        return -1;    
    }
    else
    {
        _inject_shm = static_cast<ErrInjectShmT *>(inject_shm_tmp);
    }
    #endif

    return 0;
}

void IncMonitor::start()
{
    _do_monitor_loop = true;
    _do_monitor_shm_loop = true;
    _monitor_thread = std::make_shared<std::thread>(&IncMonitor::monitorLoop, this);
    _cmd_thread = std::make_shared<std::thread>(&IncMonitor::monitorShmLoop, this);

    #ifdef INJECT_FAULT
    _do_inject_loop = true;
    _inject_thread = std::make_shared<std::thread>(&IncMonitor::injectLoop, this);
    #endif
}

void IncMonitor::stop()
{
    if ((_monitor_thread != nullptr) && (_monitor_thread->joinable()))
    {
        _do_monitor_loop.store(false);
        _monitor_thread->join();
    }

    if ((_cmd_thread != nullptr) && (_cmd_thread->joinable()))
    {
        _do_monitor_shm_loop.store(false);
        static_cast<void>(sem_post(_monitor_sem));
        _cmd_thread->join();
    }

    if(_monitor_sem != SEM_FAILED)
    {
        const std::string sem_name = "/" + _user_name + MON_SEM_NAME;
        static_cast<void>(sem_close(_monitor_sem));
        static_cast<void>(sem_unlink(sem_name.c_str()));
        _monitor_sem = SEM_FAILED;
    }

    if(_monitor_shm != nullptr)
    {
        static_cast<void>(close(_shm_fd));
        _shm_fd = -1;
        const std::string shm_name = "/" + _user_name + MON_SHM_NAME;
        static_cast<void>(shm_unlink(shm_name.c_str()));

        static_cast<void>(munmap(_monitor_shm, sizeof(MonitorShmT)));
        _monitor_shm = nullptr;
    }

    #ifdef INJECT_FAULT
    if ((_inject_thread != nullptr) && (_inject_thread->joinable()))
    {
        _do_inject_loop.store(false);
        static_cast<void>(sem_post(_inject_sem));
        _inject_thread->join();
    }

    if(_inject_sem != SEM_FAILED)
    {
        const std::string sem_name = "/" + _user_name + INJECT_SEM_NAME;
        static_cast<void>(sem_close(_inject_sem));
        static_cast<void>(sem_unlink(sem_name.c_str()));
        _inject_sem = SEM_FAILED;
    }

    if(_inject_shm != nullptr)
    {
        static_cast<void>(close(_shm_fd));
        _shm_fd = -1;
        const std::string shm_name = "/" + _user_name + INJECT_SHM_NAME;
        static_cast<void>(shm_unlink(shm_name.c_str()));

        static_cast<void>(munmap(_inject_shm, sizeof(ErrInjectShmT)));
        _inject_shm = nullptr;
    }
    #endif
}

void IncMonitor::monitorLoop()  /* PRQA S 2755 #RB_DEVIATION_PJ-W3_qacpp_2755 */
{
    INC_LOGI << "ENTER monitorLoop";

    while(_do_monitor_loop.load())
    {
        printTransceiveStat();

        for (const auto node_id : IncRouter::getInstance()->getNodeSet())
        {
            printErrorHistory(node_id);
            printTransceiveDelay(node_id);
            startDelayTest(node_id);
        }
        std::this_thread::sleep_for(std::chrono::seconds(CYCLE_PERIOD));
    }

    INC_LOGI << "EXIT monitorLoop";
}

/* PRQA S 2755 EOF #RB_DEVIATION_PJ-W3_qacpp_2755 */
void IncMonitor::monitorShmLoop()
{
    INC_LOGI << "ENTER monitorShmLoop";
    
    if(_monitor_sem == SEM_FAILED || _monitor_shm == nullptr)
    {
        INC_LOGE << "Invalid sem or shm";
        return;
    }

    while(_do_monitor_shm_loop.load())
    {
        static_cast<void>(sem_wait(_monitor_sem));

        if (IncRouter::getInstance()->isValidNode(_monitor_shm->node_id))
        {
            switch(_monitor_shm->monitor_cmd.cmd)
            {
                case MON_CMD_QRY_TRANS_STATUS:
                {
                    INC_LOGI << "recv MON_CMD_QRY_TRANS_STATUS";
                    fillShmTransStat(_monitor_shm->node_id);
                    break;
                } 
                case MON_CMD_QRY_TRANS_DELAY:
                {
                    INC_LOGI << "recv MON_CMD_QRY_TRANS_DELAY";
                    fillShmTransDelay(_monitor_shm->node_id);
                    break;
                }
                case MON_CMD_QRY_EINC_ERR:
                {
                    INC_LOGI << "recv MON_CMD_QRY_EINC_ERR";
                    fillShmEincErr(_monitor_shm->node_id);
                    break;
                }
                default:
                {
                    INC_LOGE << "Invalid monitor cmd " << static_cast<int32_t>(_monitor_shm->monitor_cmd.cmd);
                    break;
                }
            }
            
        }
        else
        {
            INC_LOGE << "Invalid node_id";
        }
        _monitor_shm->monitor_cmd.cmd = MON_CMD_INVALID;
        _monitor_shm->node_id = TARGET_NODE_INVALID;
        static_cast<void>(sem_post(_monitor_sem));
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }


    INC_LOGI << "EXIT monitorShmLoop";
    /* PRQA S 4741 EOF #RB_DEVIATION_PJ-W3_qacpp_4741 */
}

void IncMonitor::printTransceiveStat()
{
    INC_LOGI << "Print transceive statistics";

    for(auto& mtx : _mtx_stat)
    {
        mtx.second.lock();
        INC_LOGI << "Node[" << static_cast<int32_t>(mtx.first) << "]";
        for(auto &iter : _statistics[mtx.first])
        {
            const uint8_t ch_id = static_cast<uint8_t>(iter.first >> 8 & 0x00ff);
            const uint8_t msg_id = static_cast<uint8_t>(iter.first & 0x00ff);

            INC_LOGI << "On channel[" << HexFormat(ch_id)
                              << "], message[" << HexFormat(msg_id)
                              << "], up [" << iter.second.up_count
                              << "], up err[" << iter.second.up_err_count
                              << "], down [" << iter.second.down_count
                              << "], down err[" << iter.second.down_err_count
                              << "]"; 

        }
        mtx.second.unlock();
    }
}

void IncMonitor::clearErrorHistory()
{
    _err_history_map.clear();
}

void IncMonitor::raiseError(uint8_t node_id, uint8_t msg_id, uint8_t ch_id, int32_t err_code)
{
    INC_LOGI << "IncMonitor::raiseError"
         << " node_id " << HexFormat(node_id)
         << " ch_id " << HexFormat(ch_id)
         << ", msg_id " << HexFormat(msg_id)
         << ", err_code " << HexFormat(err_code);

    /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
    _mtx_err_hist.lock();

    TransceiveErrT error;

    error.err_ch = ch_id;
    error.err_msg_id = msg_id;
    error.err_code = err_code;
    error.err_ts = clock();

    _err_history_map[node_id].insert(error);
    _mtx_err_hist.unlock();                                                     
}

void IncMonitor::printErrorHistory(uint8_t node_id)
{
    INC_LOGI << "Print error history";
    _err_history_map[node_id].print();
}

void IncMonitor::clearTransceiveDelay()
{
    for (const auto node_id : IncRouter::getInstance()->getNodeSet())
    {
        _delay_status_map[node_id].delay_stat.min_delay.roundtrip_delay = 0;
        _delay_status_map[node_id].delay_stat.max_delay.roundtrip_delay = 0;
    }
}

void IncMonitor::startDelayTest(uint8_t node_id)
{
    INC_LOGI << "EINTER transeiveLoopTest " << node_id;

    int32_t  handle_ret = ERR_NONE;

    _delay_status_map[node_id].inDelayTest = true;

    markTimestampT1(node_id);

    /*PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126*/
    handle_ret = IncRouter::getInstance()->handleDownlinkMsg(node_id, false, CHAN_ID_LOOPBACK_TEST, _delay_msg_data.data(), static_cast<uint32_t>(_delay_msg_data.size()));
  
    if(handle_ret != static_cast<int32_t>(_delay_msg_data.size()))
    {
        IncMonitor::getInstance()->countDownErrMsg(_delay_msg_id, node_id, CHAN_ID_LOOPBACK_TEST);
        INC_LOGE << "Failed to handleDownlinkMsg in transeiveLoopTest";
    }
    else
    {
        IncMonitor::getInstance()->countDownMsg(_delay_msg_id, node_id, CHAN_ID_LOOPBACK_TEST);
    }

}

void IncMonitor::endDelayTest(uint8_t node_id)
{
    if(_delay_status_map[node_id].inDelayTest)
    {
        markTimestampT2(node_id);

        recordDelay(node_id);

        _delay_status_map[node_id].inDelayTest = false;
    }
    else
    {
        INC_LOGE << "Wrong _in_delay_test value";
    }
}

bool IncMonitor::inDelayTest(uint8_t node_id)
{
    return  _delay_status_map[node_id].inDelayTest;
}

void IncMonitor::recordDelay(uint8_t node_id)
{
    if(_delay_status_map[node_id].start_time > _delay_status_map[node_id].end_time)
    {
        INC_LOGE << "ignore invalid test start_time : "
             << _delay_status_map[node_id].start_time
             << " end_time : "
             << _delay_status_map[node_id].end_time;
        return;
    }

    uint64_t delay = _delay_status_map[node_id].end_time - _delay_status_map[node_id].start_time;
    INC_LOGI << "Calculate Loopback  delay = " << delay << "usec";

    if(_delay_status_map[node_id].delay_stat.max_delay.roundtrip_delay == 0)
    {
        _delay_status_map[node_id].delay_stat.max_delay.roundtrip_delay = delay;
    }
    if(_delay_status_map[node_id].delay_stat.min_delay.roundtrip_delay == 0)
    {
        _delay_status_map[node_id].delay_stat.min_delay.roundtrip_delay = delay;
    }
    _delay_status_map[node_id].delay_stat.max_delay.roundtrip_delay
        = (delay > _delay_status_map[node_id].delay_stat.max_delay.roundtrip_delay ? delay : _delay_status_map[node_id].delay_stat.max_delay.roundtrip_delay);
    
    _delay_status_map[node_id].delay_stat.min_delay.roundtrip_delay  
        = (delay < _delay_status_map[node_id].delay_stat.min_delay.roundtrip_delay ? delay : _delay_status_map[node_id].delay_stat.min_delay.roundtrip_delay);
}

void IncMonitor::markTimestampT1(uint8_t node_id)
{
    //get t1
    struct timespec ts;
    static_cast<void>(clock_gettime(CLOCK_REALTIME, &ts));
    _delay_status_map[node_id].start_time = (ts.tv_sec*1000000) + (ts.tv_nsec/1000); //micro sec 
}

void IncMonitor::markTimestampT2(uint8_t node_id)
{
    //get t2
    struct timespec ts;
    static_cast<void>(clock_gettime(CLOCK_REALTIME, &ts));
    _delay_status_map[node_id].end_time = (ts.tv_sec*1000000) + (ts.tv_nsec/1000); //micro sec 
}

void IncMonitor::printTransceiveDelay(uint8_t node_id)
{
    INC_LOGI << "Print transceiveDelay, Ndoe : " << static_cast<int32_t>(node_id);
    INC_LOGI << "Max round trip delay [" << _delay_status_map[node_id].delay_stat.max_delay.roundtrip_delay << " us]";
    INC_LOGI << "Min round trip delay [" << _delay_status_map[node_id].delay_stat.min_delay.roundtrip_delay << " us]";
}

/*PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212*/
void IncMonitor::recordEincLog(uint8_t node, uint8_t* output, uint32_t len)
{
    uint8_t log_msg[EINC_LOG_MAX_LEN + 1] = {0x00};
    const uint32_t cp_len = (len <= EINC_LOG_MAX_LEN ? len :  EINC_LOG_MAX_LEN);
    /* PRQA S 4884 EOF #RB_DEVIATION_PJ-W3_qacpp_4884 */
    /* PRQA S 2849 EOF #RB_DEVIATION_PJ-W3_qacpp_2849 */
    /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    /* PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
    std::ignore = memcpy(log_msg, output, cp_len); /*PRQA S 3840 ++*/

    INC_LOGI << "[MCU EINC LOG][Node" << static_cast<int32_t>(node) <<"]" << log_msg;
}

void IncMonitor::fillShmTransStat(uint8_t node_id)
{
    _mtx_stat[node_id].lock();
    INC_LOGI << "Node[" << static_cast<int32_t>(node_id) << "]";
    int32_t idx = 0;
    for(auto &iter : _statistics[node_id])
    {
        INC_LOGD << "idx" << idx << " ch_msg =" << HexFormat(iter.first);
        _monitor_shm->trans_stat[idx].ch_msg_id      = iter.first;
        _monitor_shm->trans_stat[idx].down_count     = iter.second.down_count;
        _monitor_shm->trans_stat[idx].down_err_count = iter.second.down_err_count;
        _monitor_shm->trans_stat[idx].up_count       = iter.second.up_count;
        _monitor_shm->trans_stat[idx].up_err_count   = iter.second.up_err_count;
        idx ++;
    }
    _mtx_stat[node_id].unlock();
}

void IncMonitor::fillShmTransDelay(uint8_t node_id)
{
    _monitor_shm->delay_stat.min_delay = _delay_status_map[node_id].delay_stat.min_delay.roundtrip_delay;
    _monitor_shm->delay_stat.max_delay = _delay_status_map[node_id].delay_stat.max_delay.roundtrip_delay;
}

void IncMonitor::fillShmEincErr(uint8_t node_id)
{
    _mtx_err_hist.lock();

    const size_t len = (_err_history_map[node_id].size() > MON_SHM_LEN_ERR_LIST) ? MON_SHM_LEN_ERR_LIST : _err_history_map[node_id].size(); /*PRQA S 3135 ++*/
    
    for(size_t idx = 0; idx < len; idx ++)
    {
        _monitor_shm->err_stat[idx].err_code   = _err_history_map[node_id][idx].err_code;
        _monitor_shm->err_stat[idx].err_msg_id = _err_history_map[node_id][idx].err_msg_id;
        _monitor_shm->err_stat[idx].err_ch     = _err_history_map[node_id][idx].err_ch;
        _monitor_shm->err_stat[idx].err_ts     = _err_history_map[node_id][idx].err_ts;
    }

    _mtx_err_hist.unlock();
}

uint16_t IncMonitor::getChannelMsg(uint8_t msg_id, uint8_t ch_id)
{
    uint32_t ret_msg = (static_cast<uint32_t>(ch_id) << 8U & 0xff00U);
    ret_msg |= static_cast<uint32_t>(msg_id);
    
    return static_cast<uint16_t>(ret_msg);
}


#ifdef INJECT_FAULT
void IncMonitor::injectLoop()
{
    INC_LOGI << "ENTER injectLoop";
    if(_inject_sem == SEM_FAILED || _inject_shm == nullptr)
    {
        INC_LOGE << "Invalid sem or shm for inject";
        return;
    }

    /*PRQA S 4079 EOF #This is Risk-free*/
    while(_do_inject_loop)
    {
        static_cast<void>(sem_wait(_inject_sem));
        if((_inject_shm->inject_node_id > TARGET_NODE_TC377) || (_inject_shm->inject_ch_id > CHAN_ID_INC_INTERNAL))
        {
            INC_LOGE << "Inject node_id over limit, node_id = " << static_cast<int32_t>(_inject_shm->inject_node_id) << " channel = " << static_cast<int32_t>(_inject_shm->inject_ch_id);
            _inject_shm->inject_ret = INJECT_ERR;
        }
        else
        {
            INC_LOGI << "Inject fault index success, node_id = " << static_cast<int32_t>(_inject_shm->inject_node_id)
                                      << ", ch_id = " << static_cast<int32_t>(_inject_shm->inject_ch_id)
                                       << ",  dir (down_true/up_false) = " << static_cast<int32_t>(_inject_shm->inject_dir)
                                         << ", trx_mode(sync_true/async_false) = " << static_cast<int32_t>(_inject_shm->inject_trx_mode)
                                         << ", fault = " << static_cast<int32_t>(_inject_shm->inject_fault);

            _inject_shm->inject_ret = INJECT_OK;
            IncRouter::getInstance()->faultInject(
                _inject_shm->inject_node_id,
                _inject_shm->inject_ch_id,
                _inject_shm->inject_dir,
                _inject_shm->inject_trx_mode,
                _inject_shm->inject_fault
            );
        }
        static_cast<void>(sem_post(_inject_sem));
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    INC_LOGI << "EXIT injectLoop";
}
#endif

}
}
