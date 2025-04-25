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

#include <vector>
#include <algorithm>
#include <cstring>
// #include <process.h>

#include "ara/core/promise.h"

#include "einc_skeleton_impl.h"
#include "einc_log.h"
#include "error/error_code.h"
#include "einc_config.h"
#include "einc_task.h"
#include "einc_safety_handler.h"

#include "inc_protocol/inc_protocol.h"

namespace wave3 {
namespace einc {

/**
 * @brief 
 * 
 * @param dest 
 * @param channel 
 * @param msg_id 
 * @param msg_data 
 */
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
/* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
#ifdef VRTE_R2408
ara::core::Future<com::bosch::wave3::einc::OutputMethodSendIncDataAsync> EincSkeletonImpl::MethodSendIncDataAsync(const uint8_t dest, const string channel, const uint8_t msg_id, const vector_uint8_t msg_data)
#else
void EincSkeletonImpl::MethodSendIncDataAsync(const uint8_t dest, const string channel, const uint8_t msg_id, const vector_uint8_t msg_data)
#endif
{
    int32_t  handle_ret = platform::inc::ERR_NONE;
    const uint8_t ch_id = EincConfig::getInstance()->getChannelId(channel.c_str());
    #ifdef VRTE_R2408
    ara::core::Promise<com::bosch::wave3::einc::OutputMethodSendIncDataAsync> promise;
    #endif
    vector_uint8_t inc_data = msg_data;
    inc_data.insert(inc_data.begin(), msg_id);
    if((ch_id != CHAN_ID_INVALID) && (msg_data.size() != 0))
    {
        vector_uint8_t inc_data = msg_data;
        inc_data.insert(inc_data.begin(), msg_id);
        handle_ret = platform::inc::inc_protocol::getInstance().sendAsync(dest, ch_id, inc_data.data(), static_cast<uint32_t>(inc_data.size()));
    }
    else
    {
        LOGE << "Channel info is invalid, input channel name = " << channel;
        handle_ret = platform::inc::ERR_INVALID_PARAM;
    }

    if(handle_ret == static_cast<int32_t>(inc_data.size()))
    {
        //if successful in handling a downlink message, try to restore the channel status
        EincConfig::getInstance()->restoreChannelStatus(ch_id);
    }
    else
    {
        EincConfig::getInstance()->setChannelStatus(ch_id, handle_ret);
        EincSafetyHandler::getInstance()->raiseSafetyError(handle_ret, dest, ch_id);
        LOGE << "Failed to ASYNC send message from ara::com interface";
    }

    #ifdef VRTE_R2408
    promise.set_value();
    return promise.get_future();
    #else
    return;
    #endif
}

/**
 * @brief 
 * 
 * @param dest 
 * @param channel 
 * @param msg_id 
 * @param msg_data 
 * @return ara::core::Future<OutputMethodSendIncDataSync> 
 */
ara::core::Future<com::bosch::wave3::einc::OutputMethodSendIncDataSync> EincSkeletonImpl::MethodSendIncDataSync(const uint8_t dest, const string channel, const uint8_t msg_id, const vector_uint8_t msg_data)
{
    LOGI << "ENTER MethodSendIncDataSSSSSync, tid[" << ara::log::HexFormat(gettid())
                      << "], channel [" << channel 
                      << "], msg size[" << msg_data.size() 
                      << "], msg_id[" << ara::log::HexFormat(msg_id)
                      << "], destination node[" << dest 
                      << "]";

    EincLogUtil::getInstance().traceMsgData(msg_data);

    const uint8_t ch_id = EincConfig::getInstance()->getChannelId(channel.c_str());
    
    int32_t  handle_ret = platform::inc::ERR_NONE;
    ara::core::Promise<com::bosch::wave3::einc::OutputMethodSendIncDataSync> promise;
    com::bosch::wave3::einc::OutputMethodSendIncDataSync ret;
    vector_uint8_t inc_data = msg_data;
    inc_data.insert(inc_data.begin(), msg_id);
    if((ch_id != CHAN_ID_INVALID) && (msg_data.size() != 0))
    {
        handle_ret = platform::inc::inc_protocol::getInstance().sendSync(dest, ch_id, inc_data.data(), static_cast<uint32_t>(inc_data.size()));
    }
    else
    {
        LOGE << "Channel info is invalid, input channel name = " << channel;
        handle_ret = platform::inc::ERR_INVALID_PARAM;
    }
#ifndef _UT_
    if(handle_ret != static_cast<int32_t>(inc_data.size()))
    {
        EincSafetyHandler::getInstance()->raiseSafetyError(handle_ret, dest, ch_id);
        LOGE << "Failed to SYNC send message from ara::com interface";
        ret.res = platform::inc::IncErrorUtil::getInstance().intlToExtErr(handle_ret);
        EincConfig::getInstance()->setChannelStatus(ch_id, handle_ret);
    }
    else
    {
        ret.res = static_cast<int32_t>(handle_ret);
        EincConfig::getInstance()->restoreChannelStatus(ch_id);
    }
#endif
    promise.set_value(ret);

    return promise.get_future();
}

}
}
