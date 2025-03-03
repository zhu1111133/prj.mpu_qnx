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

/// @file src/app/FlashAdapter/Components/McuUpdater/inc/mcuupdatermsgrequest.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       hhi2sgh
/// @version
/// @remarks

#ifndef MCU_UPDATER_MCU_UPDATE_MSG_REQUEST_HPP__
#define MCU_UPDATER_MCU_UPDATE_MSG_REQUEST_HPP__

#include "componentParameterRef.hpp"
#include "doipmessagedefine.hpp"
// #include "doiptype.hpp"
#include "typesdefine.hpp"
#include <condition_variable>

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
/*PRQA S 1034 EOF*/
#define DebugLP                                      \
    bosch::bsw::swupdate::log::LogContextCapturer(   \
        *bosch::bsw::swupdate::log::Logger::get(),   \
        bosch::bsw::swupdate::log::LogLevel::LDebug, \
        __builtin_FILE(),                            \
        __builtin_FUNCTION(),                        \
        static_cast<UInt32>(__builtin_LINE()),       \
        "MCUMsgRequest")
class McuUpdateMessageRequest
{
public:
    McuUpdateMessageRequest(ComponentParameterRef& paraRef,
                            UInt16 srcLogicalAddress,
                            UInt16 dstLogicalAddress,
                            String dstIpAddress,
                            String printTag);
    virtual ~McuUpdateMessageRequest() = default;

    Int32 connectUds();

    // send diag message to mcu
    Int32 sendUdsMsg(const UInt8* buffer, UInt32 length);

    // receive diag message from mcu
    //Int32 getUdsMsg(UInt8* buffer);

    Int32 getUdsMsg(Vector<UInt8>& vBuffer);

    void disConnectUds() const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() { return "MCUMsgRequest"; }
    static void receiveMsgCallBackHandler(UInt8* msg, UInt32 msgLen, void* context);

private:
    ComponentParameterRef& m_paraRef;
    UInt16 m_srcLogicalAddress;
    UInt16 m_dstLogicalAddress;
    String m_dstIpAddress;
    String m_printTag;
    UInt16 m_entryIdAddress;
    Vector<UInt8> m_vRecvMsg{};
    UInt8 m_protocolVersion;
    std::condition_variable m_recvCV{};
    std::mutex m_waitMsgMutex{};
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  // MCU_UPDATER_MCU_UPDATE_MSG_REQUEST_HPP__
