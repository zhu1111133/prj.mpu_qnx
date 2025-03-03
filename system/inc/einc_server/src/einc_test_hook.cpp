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
#include <thread>

#include "einc_test_hook.h"
#include "einc_log.h"
#include "einc_err.h"
#include "einc_config.h"

#include "impl_type_testevent.h"
#include "impl_type_inject_event_id.h"
#include "impl_type_test_exe_result.h"
#ifdef VRTE_R2408
#include "com/bosch/wave3/testinject/swtestinject_common.h"
#include "com/bosch/wave3/testinject/swtestinject_proxy.h"
#endif

using namespace wave3::einc; /*PRQA S 2519 ++*/

/**
 * @brief Construct a new EincErrInjectHandler:: EincErrInjectHandler object
 * 
 */
/* PRQA S 2895 EOF #RB_DEVIATION_PJ-W3_qacpp_2895 */
/* PRQA S 3080 EOF #RB_DEVIATION_PJ-W3_qacpp_3080 */
EincErrInjectHandler::EincErrInjectHandler()
    : _inject_sem{SEM_FAILED}
    , _shm_fd(-1)
    , _inject_shm(nullptr)
    , _inject_loop(false)
    , _inject_dir(0)
    , _inject_node_id(TARGET_NODE_INVALID)
    , _inject_ch_id(CHAN_ID_INVALID)
    , _inject_index(0)
{
    
}

/* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
#ifndef _UT_
EincErrInjectHandler::~EincErrInjectHandler()
{
    if(_inject_shm != nullptr)
    {
        if(_shm_fd != -1)
        {
            static_cast<void>(close(_shm_fd));
            _shm_fd = -1;
        }
        _inject_shm = nullptr;
    }

    if(_inject_sem != SEM_FAILED)
    {
        static_cast<void>(sem_close(_inject_sem));
        _inject_sem = SEM_FAILED;
    }
}
#endif

EincErrInjectHandler& EincErrInjectHandler::getInstance()
{
    static EincErrInjectHandler _instance;  /* PRQA S 2328 #RB_DEVIATION_PJ-W3_qacpp_2328 */

    return _instance;
}

/*PRQA S 3224 EOF #RB_DEVIATION_PJ-W3_qacpp_3224*/
/*PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600*/
void EincErrInjectHandler::init()
{
    LOGI << "EincErrInjectHandler::init";

    _inject_sem = sem_open(ERR_INJECT_SEM_NAME.c_str(), O_CREAT | O_EXCL, 0666, 0);
    if (_inject_sem == SEM_FAILED) 
    {
        LOGE << "unable to create semaphore, sem name =" << ERR_INJECT_SEM_NAME << "error =" << strerror(errno);
        return;
    }

    _shm_fd = shm_open(ERR_INJECT_SHM_NAME.c_str(), O_RDWR | O_CREAT | O_EXCL, 0666);
    if (_shm_fd == -1)
    {
        LOGE << "EincErrInjectHandler shm_open failed, name =" << ERR_INJECT_SHM_NAME
             <<   "with(O_RDWR | O_CREAT | O_EXCL), mFlags = 0x66, error =" << strerror( errno );
        static_cast<void>(sem_close(_inject_sem));
        _inject_sem = SEM_FAILED;
        return;
    }

    if( ftruncate( _shm_fd, sizeof(ErrInjectShmT) ) == -1 ) 
    {
        LOGE << "ftruncate error:" << strerror( errno );
        static_cast<void>(close(_shm_fd));
        _shm_fd = -1;
        
        static_cast<void>(sem_close(_inject_sem));
        _inject_sem = SEM_FAILED;

        return;
    }

    void* shm_tmp = mmap(nullptr, sizeof(ErrInjectShmT), PROT_READ | PROT_WRITE, MAP_SHARED, _shm_fd, 0);
    if (shm_tmp == MAP_FAILED)
    {
        LOGE << "ErrInjectShmT mmap failed, error =" << strerror( errno );
        static_cast<void>(close(_shm_fd));
        _shm_fd = -1;

        static_cast<void>(sem_close(_inject_sem));
        _inject_sem = SEM_FAILED;        
    }
    else
    {
        _inject_shm = static_cast<ErrInjectShmT *>(shm_tmp);
    }

    return;
}

void EincErrInjectHandler::start()
{
    _inject_loop = true;
    std::thread th_inject_shm(&EincErrInjectHandler::injectHandlerLoop, this);
    th_inject_shm.detach();
}

void EincErrInjectHandler::stop()
{
    _inject_loop = false;
}

void EincErrInjectHandler::injectHandlerLoop()
{
    LOGI << "ENTER injectHandlerLoop";
    
    if(_inject_sem == SEM_FAILED || _inject_shm == nullptr)
    {
        LOGE << "Invalid sem or shm";
        return;
    }

    while(_inject_loop)
    {
        static_cast<void>(sem_wait(_inject_sem));

        if((_inject_shm->inject_idx == 0) || (_inject_shm->inject_idx > 5))
        {
            LOGE << "Inject index over limit, index =" << static_cast<int32_t>(_inject_shm->inject_idx);
            _inject_shm->inject_ret = INJECT_ERR;            
        }
        else if(_inject_shm->inject_dir > 1)
        {
            LOGE << "Inject direction over limit, index =" << static_cast<int32_t>(_inject_shm->inject_dir);
            _inject_shm->inject_ret = INJECT_ERR;
        }
        else if(_inject_shm->inject_trx_mode > 1)
        {
            LOGE << "Inject trxmode over limit, index =" << static_cast<int32_t>(_inject_shm->inject_trx_mode);
            _inject_shm->inject_ret = INJECT_ERR;
        }
        else if((_inject_shm->inject_node_id != TARGET_NODE_MASTER_MCU))
        {
            LOGE << "Inject node id over limit, index =" << static_cast<int32_t>(_inject_shm->inject_node_id);
            _inject_shm->inject_ret = INJECT_ERR;
        }
        else if(!EincConfig::getInstance()->isChannelOn(_inject_shm->inject_ch_id))
        {
            LOGE << "Inject channel id over limit, index =" << static_cast<int32_t>(_inject_shm->inject_ch_id);
            _inject_shm->inject_ret = INJECT_ERR;
        }
        else if(_inject_shm->inject_idx == 3 && _inject_shm->inject_ch_id != CHAN_ID_EINC_INTERNAL)
        {
            LOGE << "Inject index 3 link lost, but channel is not EINC_INTERNAL, ch_id =" << static_cast<int32_t>(_inject_shm->inject_ch_id);
            _inject_shm->inject_ret = INJECT_ERR;
        }
        else
        {
            LOGI << "Inject error index success, dir =" << static_cast<int32_t>(_inject_shm->inject_dir)
                                      << ", trx_mode =" << static_cast<int32_t>(_inject_shm->inject_trx_mode)
                                       << ", node_id =" << static_cast<int32_t>(_inject_shm->inject_node_id)
                                         << ", ch_id =" << static_cast<int32_t>(_inject_shm->inject_ch_id)
                                         << ", index =" << static_cast<int32_t>(_inject_shm->inject_idx);
            _inject_dir     = _inject_shm->inject_dir;
            _inject_trx_mode = _inject_shm->inject_trx_mode;
            _inject_node_id = _inject_shm->inject_node_id;
            _inject_ch_id   = _inject_shm->inject_ch_id;
            _inject_index   = _inject_shm->inject_idx;
            _inject_shm->inject_ret = INJECT_OK;
        }
       
        static_cast<void>(sem_post(_inject_sem));

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    LOGI << "EXIT injectHandlerLoop";
}

bool EincErrInjectHandler::errorInjected(uint8_t dir, uint8_t trx_mode, uint8_t node_id, uint8_t ch_id, int32_t& error)
{
    bool ret = false;
    bool reset_inject = false;

    if(_inject_index != 0)
    {
        uint8_t tmp_node_id = node_id;

        if(trx_mode == INJECT_SSYNC)
        {
            tmp_node_id = _inject_node_id; // inject sync error, ignore node id
        }

        switch(_inject_index)
        {
        case 1: //inject E2E counter error
            if(_inject_dir == INJECT_UPLINK)
            {
                if((dir == _inject_dir) && (trx_mode == _inject_trx_mode) && (tmp_node_id == _inject_node_id) && (ch_id == _inject_ch_id))
                {
                    //only uplink data can occur this error
                    error = ERR_E2E_CHECK_COUNTER;
                    ret = true;
                    reset_inject = true;
                }
            }
            else
            {
                LOGW << "Inject E2E counter error is not applicable to Downlink";
                reset_inject = true;
            }
            break;
        case 2: //inject E2E CRC error
            if(_inject_dir == INJECT_UPLINK)
            {
                if((dir == _inject_dir) && (trx_mode == _inject_trx_mode) && (tmp_node_id == _inject_node_id) && (ch_id == _inject_ch_id))
                {
                    //only uplink data can occur this error
                    error = ERR_E2E_CHECK_CRC;
                    ret = true;
                    reset_inject = true;
                }
            }
            else
            {
                LOGW << "Inject E2E CRC error is not applicable to Downlink";
                reset_inject = true;
            }
            break;
        case 3: //inject EINC link error
            if((_inject_dir == INJECT_UPLINK) && (_inject_ch_id == CHAN_ID_EINC_INTERNAL))
            {
                if((dir == _inject_dir) && (trx_mode == INJECT_ASYNC) && (tmp_node_id == _inject_node_id) && (ch_id == _inject_ch_id))
                {
                    //only uplink data and Async transmission mode can occur this error
                    // link lost inject will be restored after heartbeat timeout
                    ret = true;
                }
            }
            else
            {
                LOGW << "Inject link lost error is not applicable to Downlink, and only for CHAN_ID_EINC_INTERNAL";
                reset_inject = true;
            }
            break;
        case 4: //inject EINC TRX error
            if((dir == _inject_dir) && (trx_mode == _inject_trx_mode) && (tmp_node_id == _inject_node_id) && (ch_id == _inject_ch_id))
            {
                if(dir == INJECT_DOWNLINK)
                {
                    error = ERR_SEND_FAIL;
                }
                else
                {
                    error = ERR_RECV_TIMEOUT;
                }

                ret = true;
                reset_inject = true;
            }
            break;
        case 5: //inject system error
            if((dir == _inject_dir) && (trx_mode == _inject_trx_mode) && (tmp_node_id == _inject_node_id) && (ch_id == _inject_ch_id))
            {
                error = ERR_INVALID_NETWORK_CONFIG;
                ret = true;
                reset_inject = true;
            }
            break;
        default:
            LOGI << "Unsupported inject index" << static_cast<int32_t>(_inject_index);
            reset_inject = true;
            break;
        }

        if(reset_inject)
        {
            resetInjectValue();
        }
    }

    return ret;
}

void EincErrInjectHandler::resetInjectValue()
{
    LOGI << "EincErrInjectHandler::resetInjectValue";
    _inject_dir = 0;
    _inject_node_id = TARGET_NODE_INVALID;
    _inject_ch_id = CHAN_ID_INVALID;
    _inject_index = 0;
}
