//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#include "binding/SomeipHeaderGen.hpp"

#include <mutex>

namespace com
{
namespace binding
{
bool SomeipHeaderGen::addHeader(uint8_t f_buffer[], uint32_t f_bufferSize, SomeipEventContext f_eventCtx)
{
    if (f_bufferSize < HEADER_SIZE)
    {
        return false;
    }

    f_buffer[CLIENT_ID_INDEX_H] = static_cast<uint8_t>(CLIENT_ID >> 8U) & 0xFFU;
    f_buffer[CLIENT_ID_INDEX_L] = static_cast<uint8_t>(CLIENT_ID & 0xFFU);

    bool l_TpMessage{false};

    if (f_eventCtx.transportProtocol == COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp)
    {
        if (f_eventCtx.eventSegmentLength < TP_HEADER_SIZE)
        {
            return false;
        }
        l_TpMessage = (((f_eventCtx.eventSegmentLength - TP_HEADER_SIZE) / 16U) * 16U) < (f_bufferSize - HEADER_SIZE);
    }

    if (l_TpMessage || f_eventCtx.sessionHandling)
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is a mutex and should not be marked as const", true) */
        // clang-format on
        static std::mutex l_mutex;

        std::lock_guard<std::mutex> l_lock(l_mutex);
        static uint16_t l_sessionId{0U}; // session id can have values between 0x1 and 0xFFFF
        if (l_sessionId == 0xFFFFU)
        {
            l_sessionId = 1U;
        }
        else
        {
            l_sessionId++;
        }
        f_buffer[SESSION_ID_INDEX_H] = static_cast<uint8_t>(l_sessionId >> 8U) & 0xFFU;
        f_buffer[SESSION_ID_INDEX_L] = static_cast<uint8_t>(l_sessionId & 0xFFU);
    }
    else
    {
        f_buffer[SESSION_ID_INDEX_H] = 0U;
        f_buffer[SESSION_ID_INDEX_L] = 0U;
    }

    f_buffer[PROTOCOL_INDEX]     = PROTOCOL_VERSION;
    f_buffer[INTERFACE_INDEX]    = f_eventCtx.majorVer;
    f_buffer[MESSAGE_TYPE_INDEX] = MESSAGE_TYPE;
    f_buffer[RETURN_CODE_INDEX]  = RETURN_CODE;

    return true;
}

bool SomeipHeaderGen::checkHeader(const uint8_t f_buffer[], uint32_t f_bufferSize, SomeipEventContext f_eventCtx)
{
    // check header size
    if (f_bufferSize < HEADER_SIZE)
    {
        return false;
    }

    // check client ID
    if ((f_buffer[CLIENT_ID_INDEX_H] != (static_cast<uint8_t>(CLIENT_ID >> 8U) & 0xFFU))
        || (f_buffer[CLIENT_ID_INDEX_L] != (static_cast<uint8_t>(CLIENT_ID & 0xFFU))))
    {
        return false;
    }

    // check session ID
    bool l_TpMessage{false};
    if (f_eventCtx.transportProtocol == COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp)
    {
        if (f_eventCtx.eventSegmentLength < TP_HEADER_SIZE)
        {
            return false;
        }
        l_TpMessage = (((f_eventCtx.eventSegmentLength - TP_HEADER_SIZE) / 16U) * 16U) < (f_bufferSize - HEADER_SIZE);
    }

    if (l_TpMessage || f_eventCtx.sessionHandling)
    {
        if ((f_buffer[SESSION_ID_INDEX_H] == 0U) && (f_buffer[SESSION_ID_INDEX_L] == 0U))
        {
            return false;
        }
    }
    else
    {
        // There is no need to check session ID, in case that Session Handling is not active.
        // [SWS_CM_EXT_10291_1] states the session ID shall be 0 when an event is sent,
        // but [SWS_CM_EXT_10292] does not mention checking the session ID when an event is received.
        // [PRS_SOMEIP_00935] states a receiver shall ignore the Session ID in case that
        // Session Handling is not active.
    }
    return ((f_buffer[PROTOCOL_INDEX] == PROTOCOL_VERSION) && (f_buffer[INTERFACE_INDEX] == f_eventCtx.majorVer)
            && (f_buffer[MESSAGE_TYPE_INDEX] == MESSAGE_TYPE) && (f_buffer[RETURN_CODE_INDEX] == RETURN_CODE));
}

} // namespace binding
} // namespace com
