#ifndef COM_SOMEIP_HEADER_GEN_HPP
#define COM_SOMEIP_HEADER_GEN_HPP
#define SomeipHeaderGen SomeipHeaderGen_Stub

#include "ara/com/types.h"
#include "config/someip/Service.hpp"

#include "gmock/gmock.h"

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

class Mock_SomeipHeaderGen
{
public:
    ~Mock_SomeipHeaderGen() = default;
    MOCK_METHOD3_T(addHeader, bool(uint8_t*, uint32_t, const SomeipEventContext&));
    MOCK_METHOD3_T(checkHeader, bool(const uint8_t*, uint32_t, const SomeipEventContext&));

    static Mock_SomeipHeaderGen& getInstance()
    {
        static Mock_SomeipHeaderGen instance;
        return instance;
    }
};

/**
 * @brief Class used on the application side to add SOME/IP headers to events
 */
class SomeipHeaderGen
{
public:
    /**
     * @brief Destructor
     */
    ~SomeipHeaderGen()
    {
    }

    static const uint32_t HEADER_SIZE          = 8;      ///< Size of the SOME/IP header
    static const uint16_t COM_CLIENT_ID        = 0x0000; ///< SOME/IP Client ID
    static const uint8_t COM_PROTOCOL_VERSION  = 1;      ///< SOME/IP Protocol version
    static const uint8_t COM_INTERFACE_VERSION = 1;      ///< SOME/IP Interface version
    static const uint8_t COM_MESSAGE_TYPE
        = 2; ///< SOME/IP Message type. This value is equivalent with ara::com::someip::e_message_type::NOTIFICATION
    static const uint8_t COM_RETURN_CODE
        = 0; ///< SOME/IP Return code. This value is equivalent with ara::com::someip::e_return_code::E_OK

    static const uint8_t CLIENT_ID_INDEX_H  = 0; ///< Position of the high byte Client ID in the buffer
    static const uint8_t CLIENT_ID_INDEX_L  = 1; ///< Position of the low byte Client ID in the buffer
    static const uint8_t SESSION_ID_INDEX_H = 2; ///< Position of the high byte Session ID in the buffer
    static const uint8_t SESSION_ID_INDEX_L = 3; ///< Position of the low byte Session ID in the buffer
    static const uint8_t PROTOCOL_INDEX     = 4; ///< Position of the Protocol version in the buffer
    static const uint8_t INTERFACE_INDEX    = 5; ///< Position of the Interface version in the buffer
    static const uint8_t MESSAGE_TYPE_INDEX = 6; ///< Position of the Message type in the buffer
    static const uint8_t RETURN_CODE_INDEX  = 7; ///< Position of the Return code in the buffer

    /**
     * @brief Function that adds the SOME/IP header to a buffer. The header will be placed at the begging of the buffer,
     * and the buffer must be at least @ref HEADER_SIZE. The SOME/IP header is composed of:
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
    static bool addHeader(uint8_t f_buffer[], uint32_t f_bufferSize, const SomeipEventContext& f_eventCtx)
    {
        return Mock_SomeipHeaderGen::getInstance().addHeader(f_buffer, f_bufferSize, f_eventCtx);
    }

    /**
     * @brief Function that checks the SOME/IP header from a buffer. The header is be placed at the begging of the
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
    static bool checkHeader(const uint8_t f_buffer[], uint32_t f_bufferSize, const SomeipEventContext& f_eventCtx)
    {
        return Mock_SomeipHeaderGen::getInstance().checkHeader(f_buffer, f_bufferSize, f_eventCtx);
    }

private:
    static const uint32_t TP_HEADER_SIZE = 12; ///< Size of header for SOME/IP-TP
};

} // namespace binding
} // namespace com

#endif // COM_SOMEIP_HEADER_GEN_HPP
