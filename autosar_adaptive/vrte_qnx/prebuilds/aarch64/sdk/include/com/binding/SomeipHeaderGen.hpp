//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SOMEIP_HEADER_GEN_HPP
#define COM_SOMEIP_HEADER_GEN_HPP

#include "SerializedSample.hpp"
#include "ara/com/types.h"
#include "config/someip/Service.hpp"

namespace com
{
namespace binding
{
/** \brief SOME/IP event context */
struct SomeipEventContext
{
    uint8_t majorVer{};     ///< The SOME/IP Service Interface Major Version
    bool sessionHandling{}; ///< The session handling flag
    COMCLIENTFlatBuffer::TransportLayerProtocolEnum transportProtocol{}; ///< The transport layer protocol
    uint32_t eventSegmentLength{};                                       ///< The maximum length of the SOME/IP segment.
};

/**
 * @brief Class used on the application side to add SOME/IP headers to events
 */
class SomeipHeaderGen
{
public:
    static const uint32_t HEADER_SIZE{8U};     ///< Size of the SOME/IP header
    static const uint16_t CLIENT_ID{0x0000U};  ///< SOME/IP Client ID
    static const uint8_t PROTOCOL_VERSION{1U}; ///< SOME/IP Protocol version
    static const uint8_t MESSAGE_TYPE{
        2U}; ///< SOME/IP Message type. This value is equivalent with ara::com::someip::e_message_type::NOTIFICATION
    static const uint8_t RETURN_CODE{
        0U}; ///< SOME/IP Return code. This value is equivalent with ara::com::someip::e_return_code::E_OK

    static const uint8_t CLIENT_ID_INDEX_H{0U};  ///< Position of the high byte Client ID in the buffer
    static const uint8_t CLIENT_ID_INDEX_L{1U};  ///< Position of the low byte Client ID in the buffer
    static const uint8_t SESSION_ID_INDEX_H{2U}; ///< Position of the high byte Session ID in the buffer
    static const uint8_t SESSION_ID_INDEX_L{3U}; ///< Position of the low byte Session ID in the buffer
    static const uint8_t PROTOCOL_INDEX{4U};     ///< Position of the Protocol version in the buffer
    static const uint8_t INTERFACE_INDEX{5U};    ///< Position of the Interface version in the buffer
    static const uint8_t MESSAGE_TYPE_INDEX{6U}; ///< Position of the Message type in the buffer
    static const uint8_t RETURN_CODE_INDEX{7U};  ///< Position of the Return code in the buffer

    /**
     * @brief Function that adds the SOME/IP header to a buffer. The header will be placed at the begining of the
     * buffer, and the buffer must be at least @ref HEADER_SIZE. The SOME/IP header is composed of:
     *  - Request ID(Client ID/Session ID) [4 bytes]
     *  - Protocol Version [1 byte]
     *  - Interface Version [1 byte]
     *  - Message Type [1 byte]
     *  - Return Code [1 byte]
     *
     * @param f_buffer Buffer where to place the someip header.
     * @param f_bufferSize Total size of the @ref f_buffer. The buffer must be at least @ref HEADER_SIZE
     * @param f_eventCtx Context of the Some/IP event. The context is used to calculate if the event is of
     * type SOME/IP-TP
     * @return true if the someip header was added to the buffer, otherwise false
     */
    static bool addHeader(uint8_t* f_buffer, uint32_t f_bufferSize, SomeipEventContext f_eventCtx);

    /**
     * @brief Function that checks the SOME/IP header from a buffer. The header is be placed at the begining of the
     * buffer, and the buffer must be at least @ref HEADER_SIZE. The SOME/IP header is composed of:
     *  - Request ID(Client ID/Session ID) [4 bytes]
     *  - Protocol Version [1 byte]
     *  - Interface Version [1 byte]
     *  - Message Type [1 byte]
     *  - Return Code [1 byte]
     *
     * @param f_buffer Buffer where to place the someip header.
     * @param f_bufferSize Total size of the @ref f_buffer. The buffer must be at least @ref HEADER_SIZE
     * @param f_eventCtx Context of the Some/IP event. The context is used to calculate if the event is of
     * type SOME/IP-TP
     * @return true if the someip header is as expected, otherwise false
     */
    static bool checkHeader(const uint8_t* f_buffer, uint32_t f_bufferSize, SomeipEventContext f_eventCtx);

private:
    static const uint32_t TP_HEADER_SIZE{12U}; ///< Size of header for SOME/IP-TP
};

} // namespace binding
} // namespace com

#endif // COM_SOMEIP_HEADER_GEN_HPP
