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
#include <cstring>
// #include <sys/neutrino.h>
#include <inttypes.h>

#include "einc_safety_handler.h"
#include "einc_safety_err.h"
#include "einc_config.h"
#include "einc_log.h"
#include "error/error_code.h"
#ifdef _W3_DEBUG_
#include "einc_test_hook.h"
#endif

/*PRQA S 3135, 2635, 3881 EOF*/

using namespace wave3::einc;  /* PRQA S 2519 #RB_DEVIATION_PJ-W3_qacpp_2519 */

/**
 * @brief
 *
 */
MonitorCyclicMsg::MonitorCyclicMsg(const CyclicMsgT& c_msg)
{
    _cyclicMsg.origin_node = c_msg.origin_node;
    _cyclicMsg.ch_id  = c_msg.ch_id;
    _cyclicMsg.msg_id = c_msg.msg_id;
    _cyclicMsg.timeout = c_msg.timeout;
    _cyclicMsg.monitored = c_msg.monitored;

    _in_monitor = true;
    _left_time = 0;
    _expiry_max_times = 10;
}

MonitorCyclicMsg::~MonitorCyclicMsg()
{

}

/* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
void MonitorCyclicMsg::startMonitor()
{
    uint32_t sleep_time = _cyclicMsg.timeout / 10; // timer step is 1/10 timeout(unit ms)

    LOGI << "startMonitor, node" << _cyclicMsg.origin_node
         << "ch_id" << ara::log::HexFormat(_cyclicMsg.ch_id)
         << "msg_id" << ara::log::HexFormat(_cyclicMsg.msg_id)
         << "sleep_time" << sleep_time
         << "init lef_time" << _left_time;

    /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
    std::thread th([&](){
        while(_in_monitor)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
            if(_left_time >  sleep_time)
            {//LOGE << "clock" << std::clock() << "msg_id" << ara::log::HexFormat(_cyclicMsg.msg_id) << "ch_id" << ara::log::HexFormat(_cyclicMsg.ch_id) << "\n";
                _left_time -= sleep_time; //left_time reduces one step of timeout per loop
            }
            else
            {
                //left_time less than one timer step, raise timerout error
                LOGE << "NOT recv msg_id" << ara::log::HexFormat(_cyclicMsg.msg_id)
                    << "before timeout" << _cyclicMsg.timeout
                    << "from node" << _cyclicMsg.origin_node
                    << "channel" << ara::log::HexFormat(_cyclicMsg.ch_id);

                raiseTimeoutError(_cyclicMsg.origin_node, _cyclicMsg.ch_id, _cyclicMsg.msg_id);

                -- _expiry_max_times;
                if(_expiry_max_times < 0)
                {
                    LOGE << "NOT recv msg_id" << ara::log::HexFormat(_cyclicMsg.msg_id) 
                        << "over max times" << _expiry_max_times
                        << "stop monitoring!!";
                    break; //
                }

                resetLeftTime();
            }
        }

        LOGI << "Exit safetymonitor loop, msg_id" << ara::log::HexFormat(_cyclicMsg.msg_id) << "ch_id" << ara::log::HexFormat(_cyclicMsg.ch_id);
    });
    th.detach();
}

void MonitorCyclicMsg::stopMonitor()
{
    _in_monitor = false;
}

void MonitorCyclicMsg::resetLeftTime()
{
    _left_time = _cyclicMsg.timeout;
}

/*PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212*/
void MonitorCyclicMsg::raiseTimeoutError(uint8_t node_id, uint8_t ch_id, uint8_t msg_id)
{
    //internal error switches to external safety error
    uint32_t safety_errcode = (EINC_EPL_ERRCODE_CYCLIC_MSG_TIMEOUT & 0xff000000U) |
                              (node_id << 16 & 0x00ff0000U) |
                              (ch_id << 8 & 0x0000ff00U) |
                              (msg_id  & 0x000000ffU);
    (void)safety_errcode;

    //report safety error
    // SS_ReturnType_t ret;
    // SS_ErrorReportFrame_t err_rpt_frame;
    // err_rpt_frame.ReporterId = EINC_EPL_REPORT_ID;
    // err_rpt_frame.ErrorCode = safety_errcode;
    // err_rpt_frame.Error_Attribute = 0x00;
    // err_rpt_frame.timestamp = static_cast<uint32_t>(ClockCycles());

 //   (void)err_rpt_frame;

    // ret = NvEpl_ReportError(err_rpt_frame);
    // if( SS_E_OK == ret )
    // {
    //     LOGI << "Reported SW OK, ErrorCode =" << ara::log::HexFormat(err_rpt_frame.ErrorCode) << ", timestamp =" << err_rpt_frame.timestamp;
    // }
    // else
    // {
    //     LOGE << "Reported SW failed, ErrorCode =" << ara::log::HexFormat(err_rpt_frame.ErrorCode) << ", timestamp =" << err_rpt_frame.timestamp;
    // }
}

/**
 * @brief
 *
 */
EincSafetyHandler* EincSafetyHandler::_instance = nullptr;

std::once_flag EincSafetyHandler::_flag;

std::vector<CyclicMsgT> EincSafetyHandler::_vec_cyclic_msg_config = {
    {TARGET_NODE_MASTER_MCU, 0x06, 0x01, 10 * 2, true},
    {TARGET_NODE_MASTER_MCU, 0x06, 0x02, 50 + 20, true},
    {TARGET_NODE_MASTER_MCU, 0x06, 0x03, 500 + 50, true}
};

EincSafetyHandler* EincSafetyHandler::getInstance()
{
    if (_instance == nullptr)
    {
        std::call_once(_flag, []()
                       {
                           _instance = new EincSafetyHandler(); // new(std::nothrow)
                       });
    }

    return _instance;
}

void EincSafetyHandler::init()
{
    parseSafetyConfig();

    setupSafetyDebounceMap();

    // SS_ReturnType_t ret = NvEplInit();
    // LOGI << "NvEplInit return " << ret;
}

void EincSafetyHandler::start()
{
    //start cyclic message monitor
    /* PRQA S 4687 EOF #RB_DEVIATION_PJ-W3_qacpp_4687 */
    for(auto it = _map_mon_cyclic_msg.begin(); it !=  _map_mon_cyclic_msg.end(); it++)  /* PRQA S 4297 #RB_DEVIATION_PJ-W3_qacpp_4297 */
    {
        it->second->startMonitor();
    }
}

void EincSafetyHandler::stop()
{
    for(auto it = _map_mon_cyclic_msg.begin(); it !=  _map_mon_cyclic_msg.end(); it++)  /* PRQA S 4297 #RB_DEVIATION_PJ-W3_qacpp_4297 */
    {
        it->second->stopMonitor();
    }
}

void EincSafetyHandler::parseSafetyConfig()
{
    for(auto &c_msg : _vec_cyclic_msg_config)
    {
        //key = node (8b) + channel id (8b) + msg id (8b)
        uint32_t key = static_cast<uint32_t>((c_msg.origin_node << 16 & 0x00ff0000) | (c_msg.ch_id << 8 & 0x0000ff00) | (c_msg.msg_id & 0x000000ff));

        if(_map_mon_cyclic_msg.find(key) == _map_mon_cyclic_msg.end())
        {
            if(c_msg.monitored)
            {
                std::shared_ptr<MonitorCyclicMsg> ptr_mon_c_msg = std::make_shared<MonitorCyclicMsg>(c_msg);
                std::ignore = _map_mon_cyclic_msg.insert(std::pair<uint32_t, std::shared_ptr<MonitorCyclicMsg>>(key, ptr_mon_c_msg));
            }
            else
            {
                LOGE << "NOT monitor msg, node id" << ara::log::HexFormat(c_msg.origin_node)
                     << "ch_id" << ara::log::HexFormat(c_msg.ch_id)
                     << "msg_id" << ara::log::HexFormat(c_msg.msg_id);
            }
        }
        else
        {
            LOGW << "EincSafetyHandler::parseSafetyConfig, key" << ara::log::HexFormat(key) << "already in _map_mon_cyclic_msg";
        }
    }
}

void EincSafetyHandler::insertSafetyDebounceMap(uint8_t node_id, uint8_t ch_id)
{
    //for each safety error except timeout error
    uint32_t error_code = ((EINC_EPL_ERRCODE_E2E_COUNTER_ERR & 0xff000000U) | (node_id << 16 & 0x00ff0000U) | (ch_id << 8 & 0x0000ff00U));
    _map_safety_debounce[error_code] = 0;

    error_code = ((EINC_EPL_ERRCODE_CRC_VERIFY_FAIL & 0xff000000U) | (node_id << 16 & 0x00ff0000U) | (ch_id << 8 & 0x0000ff00U));
    _map_safety_debounce[error_code] = 0;

    error_code = ((EINC_EPL_ERRCODE_LINK_LOST & 0xff000000U) | (node_id << 16 & 0x00ff0000U) | (ch_id << 8 & 0x0000ff00U));
    _map_safety_debounce[error_code] = 0;

    error_code = ((EINC_EPL_ERRCODE_TRX_FAIL & 0xff000000U) | (node_id << 16 & 0x00ff0000U) | (ch_id << 8 & 0x0000ff00U));
    _map_safety_debounce[error_code] = 0;

    error_code = ((EINC_EPL_ERRCODE_SYSYEM_ERR & 0xff000000U) | (node_id << 16 & 0x00ff0000U) | (ch_id << 8 & 0x0000ff00U));
    _map_safety_debounce[error_code] = 0;
}

void EincSafetyHandler::setupSafetyDebounceMap()
{
    for(uint8_t ch_id = CHAN_ID_SYSTEM_STATE; ch_id <= CHAN_ID_EINC_INTERNAL; ch_id ++)
    {
        if(EincConfig::getInstance()->isChannelOn(ch_id))
        {
            //for safety error from MASTER MCU
            uint8_t node_id = TARGET_NODE_MASTER_MCU;
            insertSafetyDebounceMap(node_id, ch_id);

            //for safety error from SLAVE MCU
            // node_id = TARGET_NODE_SLAVE_MCU;
            // insertSafetyDebounceMap(node_id, ch_id);
        }
    }
    LOGI << "setupSafetyDebounceMap size =" << _map_safety_debounce.size();
}

bool EincSafetyHandler::errorExceedThreshold(uint32_t error_code)
{
    bool ret = false;

    if(_map_safety_debounce.find(error_code) != _map_safety_debounce.end())
    {
        LOGI << "Current times of error_code[" << ara::log::HexFormat(error_code) << "] is " <<  _map_safety_debounce[error_code];
        _map_safety_debounce[error_code] ++;
        if(_map_safety_debounce[error_code] >= SAFETY_ERROR_REPORT_THRESHOLD)
        {
            ret = true;
            _map_safety_debounce[error_code] = 0;
        }
    }
    else
    {
        LOGE << "_map_safety_debounce has no error code =" << ara::log::HexFormat(error_code);
    }

    return ret;
}

void EincSafetyHandler::raiseSafetyError(int32_t intl_err, uint8_t node_id, uint8_t ch_id, uint8_t comm_mode)
{
    LOGI << "EincSafetyHandler::raiseSafetyError, intl_err" << ara::log::HexFormat(intl_err)
                                               << "node_id" << static_cast<int32_t>(node_id)
                                                << "ch_id"  << ara::log::HexFormat(ch_id)
                                             << "comm_mode" << static_cast<int32_t>(comm_mode);

    //internal error switches to external safety error
    uint32_t safety_errcode = internalToSafetyErr(intl_err, node_id, ch_id, comm_mode);

    if(safety_errcode == EINC_EPL_ERRCODE_INVALID)
    {
        return;
    }

    if(errorExceedThreshold(safety_errcode) )
    {
        LOGE << "Do not support raiseSafetyError";

        //report safety error
        // SS_ReturnType_t ret;
        // SS_ErrorReportFrame_t err_rpt_frame;
        // err_rpt_frame.ReporterId = EINC_EPL_REPORT_ID;
        // err_rpt_frame.ErrorCode = safety_errcode;
        // err_rpt_frame.Error_Attribute = 0x00;
        // err_rpt_frame.timestamp = static_cast<uint32_t>(ClockCycles());
        // static_cast<void>(ret);
        // static_cast<void>(err_rpt_frame);

        // ret = NvEpl_ReportError(err_rpt_frame);

        // if( SS_E_OK == ret )
        // {
        //     LOGI << "Reported Nv EPL OK, ErrorCode =" << ara::log::HexFormat(err_rpt_frame.ErrorCode) << ", timestamp =" << err_rpt_frame.timestamp;
        // }
        // else
        // {
        //     LOGE << "Reported Nv EPL failed, ErrorCode =" << ara::log::HexFormat(err_rpt_frame.ErrorCode) << ", timestamp =" << err_rpt_frame.timestamp;
        // }
    }
    else
    {
        LOGE << "Below debounce, do NOT report safety err for internal err code " << ara::log::HexFormat(intl_err) << "node_id" << node_id << "ch_id" << ara::log::HexFormat(ch_id) << "comm_mode" << comm_mode;
    }

}

uint32_t EincSafetyHandler::internalToSafetyErr(int32_t intl_err, uint8_t node_id, uint8_t ch_id, uint8_t comm_mode)
{
    static_cast<void>(comm_mode);

    uint32_t ret_err = EINC_EPL_ERRCODE_INVALID;

    switch(intl_err)
    {
    case platform::inc::ERR_FILE_NOT_EXIST:
    case platform::inc::ERR_PARSE_FILE_FAILED:
    case platform::inc::ERR_INVALID_NETWORK_CONFIG:
    case platform::inc::ERR_INVALID_NETWORK_PARAM:
        ret_err = EINC_EPL_ERRCODE_SYSYEM_ERR;
        break;
    case platform::inc::ERR_E2E_CHECK_COUNTER:
        ret_err = EINC_EPL_ERRCODE_E2E_COUNTER_ERR;
        break;
    case platform::inc::ERR_E2E_CHECK_CRC:
        ret_err = EINC_EPL_ERRCODE_CRC_VERIFY_FAIL;
        break;
    case platform::inc::ERR_LINK_LOST:
        ret_err = EINC_EPL_ERRCODE_LINK_LOST;
        break;
    case platform::inc::ERR_SEND_FAIL:
    case platform::inc::ERR_SEND_NOT_COMPLETE:
    case platform::inc::ERR_RECV_TIMEOUT:
        ret_err = EINC_EPL_ERRCODE_TRX_FAIL;
        break;
    default:
        LOGE << "No safety error or Unknown internal error id" << ara::log::HexFormat(intl_err);
        break;
    }

    if(ret_err != EINC_EPL_ERRCODE_INVALID)
    {
        //return ((ret_err & 0xff000000) | (node_id << 16 & 0x00ff0000) | (ch_id << 8 & 0x0000ff00) | (comm_mode  & 0x000000ff));
        return ((ret_err & 0xff000000U) | (node_id << 16 & 0x00ff0000U) | (ch_id << 8 & 0x0000ff00U));
    }
    else
    {
        return ret_err;
    }
}

void EincSafetyHandler::setRecvCyclicMsg(uint8_t origin, uint8_t ch_id, uint8_t msg_id)
{
    uint32_t node_ch_msg = static_cast<uint32_t>((origin << 16 & 0x00ff0000) | (ch_id << 8 & 0x0000ff00) | (msg_id & 0x000000ff));

    if(_map_mon_cyclic_msg.find(node_ch_msg) != _map_mon_cyclic_msg.end())
    {
        _map_mon_cyclic_msg[node_ch_msg]->resetLeftTime();
    }
}
