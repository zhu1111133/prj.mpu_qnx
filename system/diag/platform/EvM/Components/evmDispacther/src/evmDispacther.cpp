/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#include "evmDispacther.h"
#include "evmIncHandler.h"
#include "ara/core/promise.h"
#include "DiagLog.h"

using Diag::EvM::evmDispacther;

// Costructor
evmDispacther::evmDispacther()
{
    DIAG_LOG_I << "Dispacther Construct called.";
    m_cbks.clear();
    std::ignore = evmIncHandler::getInstance();
}

evmDispacther& evmDispacther::getInstance()
{
    static evmDispacther s_Instance;
    return s_Instance;
}

bool evmDispacther::sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, const std::vector<uint8_t>& msg_data) /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    std::ignore = evmIncHandler::getInstance().sendIncMsg(async, dest, msg_id, msg_data);
    return true;
}

bool evmDispacther::registCallback(uint8_t src, uint8_t msg_type, Cbk cbk)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    const auto k = std::make_tuple(src, msg_type);
    m_cbks[k] = std::move(cbk);
    return true;
}

bool evmDispacther::dispatchMsg(uint8_t src, uint8_t msg_id, const std::vector<uint8_t>& data, int32_t msg_status)
{
    bool bRet{false};
    const auto k = std::make_tuple(src, msg_id);
    if(0 != m_cbks.count(k))
    {
        const auto& cbk = m_cbks[k];
        if(cbk)
        {
            cbk(data,msg_status);
            bRet = true;
        }
        else
        {
            DIAG_LOG_W << "Found cbk of src:" << src << " msg_id:" << msg_id << " is nullptr.";
        }
    }
    else
    {
        DIAG_LOG_W << "Found cbk of src:" << src << " msg_id:" << msg_id << " failed.";
    }
    return bRet;
}

void evmDispacther::stop()      /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    evmIncHandler::getInstance().stop();
}
