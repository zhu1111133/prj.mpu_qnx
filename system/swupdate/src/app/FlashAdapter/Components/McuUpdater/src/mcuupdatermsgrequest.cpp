/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/doip/mcuupdaterequest.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       hhi2sgh
/// @version
/// @remarks

#include "mcuupdatermsgrequest.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <thread>
#include <chrono>
#include <type_traits>

#include "DoIPClient.h"
// #include "doiptype.hpp"
#include "logcontext.hpp"
#include "logcontextcapturer.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
McuUpdateMessageRequest::McuUpdateMessageRequest(ComponentParameterRef& paraRef,
                                                 UInt16 srcLogicalAddress,
                                                 UInt16 dstLogicalAddress,
                                                 String dstIpAddress,
                                                 String printTag)
    : m_paraRef(paraRef), m_srcLogicalAddress(std::move(srcLogicalAddress)), m_dstLogicalAddress(std::move(dstLogicalAddress)), m_dstIpAddress(std::move(dstIpAddress)), m_printTag(std::move(printTag)), m_entryIdAddress(0), m_protocolVersion(DOIP_PROTOCOL_VERSION_V2)
{
    Log_Debug(m_paraRef.log) << m_printTag
                             << "McuUpdateMessageRequest: src logical address: "
                             << std::hex << static_cast<Int32>(m_srcLogicalAddress)
                             << ", dst logical address: "
                             << static_cast<Int32>(m_dstLogicalAddress)
                             << ", dst ip address: " << m_dstIpAddress
                             << ", doip version: " << static_cast<UInt32>(m_protocolVersion);
}

Int32 McuUpdateMessageRequest::connectUds()
{
    Int32 ret{0};
    // UInt8 retryCounter{0};
    Log_Debug(m_paraRef.log) << m_printTag << " McuUpdateMessageRequest: connectUds()";

    // reactive_label:
    Log_Debug(m_paraRef.log) << m_printTag << "DoIP_CreateClient begin.";
    if (DoIP_CreateClient(&m_entryIdAddress, m_dstIpAddress.c_str(), DOIP_TCP_PORT_DATA, m_srcLogicalAddress, m_dstLogicalAddress) != 0) {
        Log_Error(m_paraRef.log) << m_printTag << "connectUds: DoIP_CreateClient() failed! "
                                 << ", doip version: " << static_cast<UInt32>(m_protocolVersion);
        ret = -1;
        return ret;
    }

    if (DoIP_SetProtocolVersion(m_entryIdAddress, m_protocolVersion) != 0) {
        Log_Error(m_paraRef.log) << m_printTag << "connectUds: DoIP_SetProtocolVersion() failed! "
                                 << ", doip version: " << static_cast<UInt32>(m_protocolVersion);
        ret = -1;
        return ret;
    }

    if (DoIP_StartClient(m_entryIdAddress, DOIP_ROUTING_ACTIVATION_TIMEOUT) != 0) {
        Log_Warn(m_paraRef.log) << m_printTag << "connectUds: DoIP_StartClient() failed! "
                                << ", doip version: " << static_cast<UInt32>(m_protocolVersion);
        ret = -1;
    }

    if (ret == 0) {
        Log_Debug(m_paraRef.log) << m_printTag << "DoIP_StartClient: dst ip address: " << m_dstIpAddress
                                 << " m_entryIdAddress: " << static_cast<Int32>(m_entryIdAddress);
        // register msg receive callback function
        /* PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_qacpp_3705 */
        /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
        /* PRQA S 0228 EOF #RB_DEVIATION_PJ-W3_qacpp_0228 */
        /* PRQA S 4741 EOF #RB_DEVIATION_PJ-W3_qacpp_4741 */
        ret = DoIP_RegisterDiagRespCallbackFunction(m_entryIdAddress, &receiveMsgCallBackHandler, reinterpret_cast<void*>(this));
        Log_Debug(m_paraRef.log) << m_printTag << "DoIP_RegisterDiagRespCallbackFunction result = " << ret
                                 << " entityId = " << m_entryIdAddress;
    }

    return ret;
}

Int32 McuUpdateMessageRequest::sendUdsMsg(const UInt8* buffer, UInt32 length)
{
    Int32 sendBytes{0};
    if (nullptr != buffer) {
        /* PRQA S 3066 EOF #RB_DEVIATION_PJ-W3_qacpp_3066 */
        uint8_t* sendData = const_cast<uint8_t*>(buffer);
        if (DoIP_SendDiagnosticRequest(m_entryIdAddress, sendData, length) != 0) {
            Log_Error(m_paraRef.log) << m_printTag << "DoIP_SendDiagnosticRequest failed!";
            sendBytes = -1;
        }
    }
    return sendBytes;
}

void McuUpdateMessageRequest::receiveMsgCallBackHandler(UInt8* msg, UInt32 msgLen, void* context)
{
    McuUpdateMessageRequest* mcuReqPtr = static_cast<McuUpdateMessageRequest*>(context);
    if (mcuReqPtr == nullptr) {
        DebugLP << "receiveMsgCallBackHandler empty callback!" << std::endl;
        return;
    }

    Vector<UInt8>().swap(mcuReqPtr->m_vRecvMsg);
    std::lock_guard<std::mutex> lk(mcuReqPtr->m_waitMsgMutex);
    std::ignore = mcuReqPtr->m_vRecvMsg.insert(mcuReqPtr->m_vRecvMsg.begin(), msg, msg + msgLen);
    mcuReqPtr->m_recvCV.notify_all();
}

Int32 McuUpdateMessageRequest::getUdsMsg(Vector<UInt8>& vBuffer)
{
    std::unique_lock<std::mutex> lk(m_waitMsgMutex);
    Int32 recvLen{0};
    if (!m_vRecvMsg.empty()) {
        if (m_vRecvMsg.size() > 0) {
            std::ignore = vBuffer.insert(vBuffer.begin(), m_vRecvMsg.begin(), m_vRecvMsg.end());
            recvLen = static_cast<Int32>(m_vRecvMsg.size());
        }
    }
    else {
        if (m_recvCV.wait_for(lk, std::chrono::milliseconds(P2_CLIENT_TIMEOUT)) != std::cv_status::timeout) {
            if (m_vRecvMsg.size() > 0) {
                std::ignore = vBuffer.insert(vBuffer.begin(), m_vRecvMsg.begin(), m_vRecvMsg.end());
                recvLen = static_cast<Int32>(m_vRecvMsg.size());
            }
        }
    }
    Vector<UInt8>().swap(m_vRecvMsg);
    return recvLen;
}

void McuUpdateMessageRequest::disConnectUds() const
{
    DoIP_ShutdownClient(m_entryIdAddress);
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
