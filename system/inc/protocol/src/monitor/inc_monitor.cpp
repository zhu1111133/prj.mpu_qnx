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
    : _mtx_err_hist() /*PRQA S 4050 ++*/
    , _delay_msg_id(0xaa)
    , _delay_msg_data(100, 0xaa)
    , _timestamp_dl(0)
    , _timestamp_ul(0)
    , _do_monitor_loop(false)
    , _in_delay_test(false)
    , _monitor_sem{SEM_FAILED}
    , _shm_fd(-1)
    , _monitor_shm(nullptr)
    , _do_monitor_shm_loop(false)
    , _monitor_thread(nullptr)
    , _cmd_thread(nullptr)
{
    clearErrorHistory();
    clearTransceiveDelay();
}

IncMonitor::~IncMonitor()
{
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

    std::string sem_name = "/" + _user_name + MON_SEM_NAME;
    _monitor_sem = sem_open(sem_name.c_str(), O_CREAT, 0666, 0);
    INC_LOGI << "monitor_sem : " << _monitor_sem;
    if (_monitor_sem == SEM_FAILED) 
    {
        INC_LOGE << "unable to create semaphore, sem name = " << sem_name << " error =" << strerror(errno);
        return;
    }

    int32_t ret = initShm();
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

    return 0;
}

void IncMonitor::start()
{
    _do_monitor_loop = true;
    _do_monitor_shm_loop = true;
    _monitor_thread = std::make_shared<std::thread>(&IncMonitor::monitorLoop, this);
    _cmd_thread = std::make_shared<std::thread>(&IncMonitor::monitorShmLoop, this);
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
        std::string sem_name = "/" + _user_name + MON_SEM_NAME;
        static_cast<void>(sem_close(_monitor_sem));
        static_cast<void>(sem_unlink(sem_name.c_str()));
        _monitor_sem = SEM_FAILED;
    }

    if(_monitor_shm != nullptr)
    {
        static_cast<void>(close(_shm_fd));
        _shm_fd = -1;
        std::string shm_name = "/" + _user_name + MON_SHM_NAME;
        static_cast<void>(shm_unlink(shm_name.c_str()));

        static_cast<void>(munmap(_monitor_shm, sizeof(MonitorShmT)));
        _monitor_shm = nullptr;
    }
}

void IncMonitor::monitorLoop()  /* PRQA S 2755 #RB_DEVIATION_PJ-W3_qacpp_2755 */
{
    INC_LOGI << "ENTER monitorLoop";

    while(_do_monitor_loop.load())
    {
        printTransceiveStat();
        printErrorHistory();

        startDelayTest(TARGET_NODE_MASTER_MCU);

        printTransceiveDelay();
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

        switch(_monitor_shm->monitor_cmd.cmd)
        {
            case MON_CMD_QRY_TRANS_STATUS:
                INC_LOGI << "recv MON_CMD_QRY_TRANS_STATUS";
                fillShmTransStat();
                break;
            case MON_CMD_QRY_TRANS_DELAY:
                INC_LOGI << "recv MON_CMD_QRY_TRANS_DELAY";
                fillShmTransDelay();
                break;
            case MON_CMD_QRY_EINC_ERR:
                INC_LOGI << "recv MON_CMD_QRY_EINC_ERR";
                fillShmEincErr();
                break;
            default:
                INC_LOGE << "Invalid monitor cmd " << static_cast<int32_t>(_monitor_shm->monitor_cmd.cmd);
                break;
        }
        _monitor_shm->monitor_cmd.cmd = MON_CMD_INVALID;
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
            uint8_t ch_id = static_cast<uint8_t>(iter.first >> 8 & 0x00ff);
            uint8_t msg_id = static_cast<uint8_t>(iter.first & 0x00ff);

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
    _err_history.clear();
}

void IncMonitor::raiseError(uint8_t node_id, uint8_t msg_id, uint8_t ch_id, int32_t err_code)
{
    INC_LOGI << "IncMonitor::raiseError"
         << " ch_id " << HexFormat(ch_id)
         << ", msg_id " << HexFormat(msg_id)
         << ", err_code " << HexFormat(err_code);

    if(IncErrorUtil::getInstance().needUpdateIncStatus(err_code))
    {
        // int32_t ext_err = IncErrorUtil::getInstance().intlToExtErr(err_code);
    
        if(node_id == TARGET_NODE_MASTER_MCU)
        {
            // EincTask::getInstance()->sendEventIncStatusMasterMcuInd(ch_id);
            // EincTask::getInstance()->sendEventIncStatus(ch_id);
            // INC_LOGW << "raiseError, but invalid node" << static_cast<int32_t>(node_id);
        }
        else
        {
            INC_LOGW << "raiseError, but invalid node" << static_cast<int32_t>(node_id);
        }
    }

    /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
    _mtx_err_hist.lock();

    TransceiveErrT error;

    error.err_ch = ch_id;
    error.err_msg_id = msg_id;
    error.err_code = err_code;
    error.err_ts = clock();

    _err_history.insert(error);
    _mtx_err_hist.unlock();                                                     
}

void IncMonitor::printErrorHistory()
{
    INC_LOGI << "Print error history";
    _err_history.print();
}

void IncMonitor::clearTransceiveDelay()
{
    _delay_set_master_mcu.min_delay.roundtrip_delay = 0;
    _delay_set_master_mcu.max_delay.roundtrip_delay = 0;
}

void IncMonitor::startDelayTest(uint8_t node_id)
{
    INC_LOGI << "EINTER transeiveLoopTest" << node_id;

    int32_t  handle_ret = ERR_NONE;

    _in_delay_test = true;

    markTimestampT1();
    
    //start timer TODO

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
    if(_in_delay_test)
    {
        markTimestampT2();

        recordDelay(node_id, _timestamp_dl, _timestamp_ul);

        _in_delay_test = false;
    }
    else
    {
        INC_LOGE << "Wrong _in_delay_test value";
    }

}

bool IncMonitor::inDelayTest() const
{
    return _in_delay_test;
}

void IncMonitor::recordDelay(uint8_t node_id, uint64_t t1, uint64_t t2)
{
    if(t1 > t2)
    {
        INC_LOGE << "ignore invalid t1" << t1 << "t2" << t2;
        return;
    }

    uint64_t delay = t2 - t1;

    if(node_id == TARGET_NODE_MASTER_MCU)
    {
        if(_delay_set_master_mcu.max_delay.roundtrip_delay == 0)
        {
            _delay_set_master_mcu.max_delay.roundtrip_delay = delay;
        }

        if(_delay_set_master_mcu.min_delay.roundtrip_delay == 0)
        {
            _delay_set_master_mcu.min_delay.roundtrip_delay = delay;
        }

        _delay_set_master_mcu.max_delay.roundtrip_delay  
            = (delay > _delay_set_master_mcu.max_delay.roundtrip_delay ? delay : _delay_set_master_mcu.max_delay.roundtrip_delay);

        
        _delay_set_master_mcu.min_delay.roundtrip_delay  
            = (delay < _delay_set_master_mcu.min_delay.roundtrip_delay ? delay : _delay_set_master_mcu.min_delay.roundtrip_delay);
    }
    else
    {
        INC_LOGE << "Invalid node id " << static_cast<int32_t>(node_id);
    }
}

void IncMonitor::markTimestampT1()
{
    //get t1
    struct timespec ts;
    static_cast<void>(clock_gettime(CLOCK_REALTIME, &ts));
    _timestamp_dl = (ts.tv_sec*1000000) + (ts.tv_nsec/1000); //micro sec 
}

void IncMonitor::markTimestampT2()
{
    //get t2
    struct timespec ts;
    static_cast<void>(clock_gettime(CLOCK_REALTIME, &ts));
    _timestamp_ul = (ts.tv_sec*1000000) + (ts.tv_nsec/1000); //micro sec 
}

void IncMonitor::printTransceiveDelay() const
{
    INC_LOGI << "Print transceiveDelay";
    INC_LOGI << "Max round trip delay [" << _delay_set_master_mcu.max_delay.roundtrip_delay << " us]";
    INC_LOGI << "Min round trip delay [" << _delay_set_master_mcu.min_delay.roundtrip_delay << " us]";
}

/*PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212*/
void IncMonitor::recordEincLog(uint8_t node, uint8_t* output, uint32_t len)
{
    uint8_t log_msg[EINC_LOG_MAX_LEN + 1] = {0x00};
    uint32_t cp_len = (len <= EINC_LOG_MAX_LEN ? len :  EINC_LOG_MAX_LEN);
    /* PRQA S 4884 EOF #RB_DEVIATION_PJ-W3_qacpp_4884 */
    /* PRQA S 2849 EOF #RB_DEVIATION_PJ-W3_qacpp_2849 */
    /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    std::ignore = memcpy(log_msg, output, cp_len); /*PRQA S 3840 ++*/

    INC_LOGI << "[MCU EINC LOG][Node" << static_cast<int32_t>(node) <<"]" << log_msg;
}

void IncMonitor::fillShmTransStat()
{
    size_t idx = 0;
    for(auto& mtx : _mtx_stat)
    {
        if(idx >= (MON_SHM_NUM_CHANNEL * MON_SHM_NUM_MSG_PER_CHANNEL))
        {
            INC_LOGW << "idx over size limit of _monitor_shm->trans_stat_master_mcu, idx =" << idx;           
            break;
        }  
        mtx.second.lock();
        INC_LOGI << "Node[" << static_cast<int32_t>(mtx.first) << "]";
        for(auto &iter : _statistics[mtx.first])
        {
            INC_LOGD << "idx" << idx << "ch_msg =" << HexFormat(iter.first);
            _monitor_shm->trans_stat_master_mcu[idx].ch_msg_id = iter.first;
            _monitor_shm->trans_stat_master_mcu[idx].down_count = iter.second.down_count;
            _monitor_shm->trans_stat_master_mcu[idx].up_count = iter.second.up_count;
            idx ++;

        }
        mtx.second.unlock();
    }
}

void IncMonitor::fillShmTransDelay()
{
    _monitor_shm->delay_master_mcu.min_delay = _delay_set_master_mcu.min_delay.roundtrip_delay;
    _monitor_shm->delay_master_mcu.max_delay = _delay_set_master_mcu.max_delay.roundtrip_delay;
}

void IncMonitor::fillShmEincErr()
{
    _mtx_err_hist.lock();

    size_t len = (_err_history.size() > MON_SHM_LEN_ERR_LIST) ? MON_SHM_LEN_ERR_LIST : _err_history.size(); /*PRQA S 3135 ++*/
    
    for(size_t idx = 0; idx < len; idx ++)
    {
        _monitor_shm->err_stat[idx].err_code   = _err_history[idx].err_code;
        _monitor_shm->err_stat[idx].err_msg_id = _err_history[idx].err_msg_id;
        _monitor_shm->err_stat[idx].err_ch     = _err_history[idx].err_ch;
        _monitor_shm->err_stat[idx].err_ts     = _err_history[idx].err_ts;
    }

    _mtx_err_hist.unlock();
}

uint16_t IncMonitor::getChannelMsg(uint8_t msg_id, uint8_t ch_id)
{
    uint32_t ret_msg = (static_cast<uint32_t>(ch_id) << 8U & 0xff00U);
    ret_msg |= static_cast<uint32_t>(msg_id);
    
    return static_cast<uint16_t>(ret_msg);
}


}
}
