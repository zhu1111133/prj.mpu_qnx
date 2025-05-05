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
#include <inttypes.h>

#ifdef QNX
#include <sys/neutrino.h>
#endif

#include "einc_safety_handler.h"
#include "einc_safety_err.h"
#include "einc_config.h"
#include "einc_log.h"
#include "error/error_code.h"

#ifdef HORIZON
extern "C" {
#include "diaglib.h"
}
#endif

/*PRQA S 3135, 2635, 3881 EOF*/

namespace wave3
{
namespace einc
{

/**
 * @brief
 *
 */
EincSafetyHandler* EincSafetyHandler::_instance = nullptr;

std::once_flag EincSafetyHandler::_flag;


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
    setupSafetyDebounceMap();

    #ifdef ORIN
    SS_ReturnType_t ret = NvEplInit();
    LOGI << "NvEplInit return " << ret;
    #endif
}

void EincSafetyHandler::start()
{
    LOGI << "EincSafetyHandler::start stub";
}

void EincSafetyHandler::stop()
{
    LOGI << "EincSafetyHandler::stop stub";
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
    std::vector<uint8_t> vec_ch_id;
    EincConfig::getInstance()->getChannelIdSet(vec_ch_id);

    for(const auto ch_id : vec_ch_id)
    {
        /*PRQA S 4117 EOF #The is false positive.*/
        /*PRQA S 4143 EOF #The is false positive.*/
        uint8_t node_id = TARGET_NODE_MASTER_MCU;
        insertSafetyDebounceMap(node_id, ch_id);

        #ifdef ZEEKR
        node_id = TARGET_NODE_TC377;
        insertSafetyDebounceMap(node_id, ch_id);
        #endif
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

void EincSafetyHandler::raiseSafetyError(int32_t intl_err, uint8_t node_id, uint8_t ch_id)
{
    LOGI << "EincSafetyHandler::raiseSafetyError, intl_err" << ara::log::HexFormat(intl_err)
                                               << "node_id" << static_cast<int32_t>(node_id)
                                                << "ch_id"  << ara::log::HexFormat(ch_id);

    //internal error switches to external safety error
    const uint32_t safety_errcode = internalToSafetyErr(intl_err, node_id, ch_id);

    if(safety_errcode == EINC_EPL_ERRCODE_INVALID)
    {
        return;
    }

    if(errorExceedThreshold(safety_errcode) )
    {
        #ifdef ORIN
        // report safety error
        SS_ReturnType_t ret;
        SS_ErrorReportFrame_t err_rpt_frame;
        err_rpt_frame.ReporterId = EINC_EPL_REPORT_ID;
        err_rpt_frame.ErrorCode = safety_errcode;
        err_rpt_frame.Error_Attribute = 0x00;
        err_rpt_frame.timestamp = static_cast<uint32_t>(ClockCycles());
        static_cast<void>(err_rpt_frame);
        ret = NvEpl_ReportError(err_rpt_frame);

        if( SS_E_OK == ret )
        {
            LOGI << "Reported Nv EPL OK, ErrorCode =" << ara::log::HexFormat(err_rpt_frame.ErrorCode) << ", timestamp =" << err_rpt_frame.timestamp;
        }
        else
        {
            LOGE << "Reported Nv EPL failed, ErrorCode =" << ara::log::HexFormat(err_rpt_frame.ErrorCode) << ", timestamp =" << err_rpt_frame.timestamp;
        }
        #endif

        #ifdef HORIZON
        /*PRQA S 2410 EOF #.This is Risk-Free*/
        uint8_t payload[ERROR_BYTE_SUM];
        payload[ERROR_CODE_INDEX]    = static_cast<uint8_t>((safety_errcode & 0xff000000U) >> 24);
        payload[ERROR_NODE_INDEX]    = static_cast<uint8_t>((safety_errcode & 0x00ff0000U) >> 24);
        payload[ERROR_CHANNEL_INDEX] = static_cast<uint8_t>((safety_errcode & 0x0000ff00U) >> 24);
        /*PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
        const int32_t ret = hb_diag_send_event_payload(EINC_EPL_REPORT_ID, EINC_EPL_EVENT_ID, EventStaFail, payload);
        
        LOGE << "Reported FAULT ON HORIZON, ErrorCode = " << ara::log::HexFormat(safety_errcode) << ", ret = " << ret;
        #endif
        
    }
    else
    {
        LOGE << "Below debounce, do NOT report safety err for internal err code " << ara::log::HexFormat(intl_err) << "node_id" << node_id << "ch_id" << ara::log::HexFormat(ch_id);
    }

}

uint32_t EincSafetyHandler::internalToSafetyErr(int32_t intl_err, uint8_t node_id, uint8_t ch_id)
{
    uint32_t ret_err = EINC_EPL_ERRCODE_INVALID;

    switch(intl_err)
    {
    case platform::inc::ERR_FILE_NOT_EXIST:
    case platform::inc::ERR_PARSE_FILE_FAILED:
    case platform::inc::ERR_INVALID_NETWORK_CONFIG:
    case platform::inc::ERR_INVALID_NETWORK_PARAM:
    {
        ret_err = EINC_EPL_ERRCODE_SYSYEM_ERR;
        break;
    }
        
    case platform::inc::ERR_E2E_CHECK_COUNTER:
    {
        ret_err = EINC_EPL_ERRCODE_E2E_COUNTER_ERR;
        break;
    }

    case platform::inc::ERR_E2E_CHECK_CRC:
    {
        ret_err = EINC_EPL_ERRCODE_CRC_VERIFY_FAIL;
        break;
    }
        
    case platform::inc::ERR_LINK_LOST:
    {
        ret_err = EINC_EPL_ERRCODE_LINK_LOST;
        break;
    }
        
    case platform::inc::ERR_SEND_FAIL:
    case platform::inc::ERR_SEND_NOT_COMPLETE:
    case platform::inc::ERR_RECV_TIMEOUT:
    {
        ret_err = EINC_EPL_ERRCODE_TRX_FAIL;
        break;
    }
    default:
    {
        LOGE << "No safety error or Unknown internal error id" << ara::log::HexFormat(intl_err);
        break;
    }
        
    }

    if(ret_err != EINC_EPL_ERRCODE_INVALID)
    {
        return ((ret_err & 0xff000000U) | (node_id << 16 & 0x00ff0000U) | (ch_id << 8 & 0x0000ff00U));
    }
    else
    {
        return ret_err;
    }
}
}
}
