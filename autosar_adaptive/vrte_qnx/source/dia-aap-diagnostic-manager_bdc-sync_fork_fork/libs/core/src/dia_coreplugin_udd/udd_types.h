/*!
 * \file
 *
 * \brief      UDD Types
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_UDD_UDD_TYPES_H_INCLUDED
#define DIA_COREPLUGIN_UDD_UDD_TYPES_H_INCLUDED

namespace dia {

namespace udd {

enum class udd_eCommChannelType : uint8_t
{
   enCCTYPE_UNKNOWN = 0,
   enCCTYPE_CAN,
   enCCTYPE_LIN,
   enCCTYPE_MOST,
   enCCTYPE_FLEXRAY,
   enCCTYPE_USB,
   enCCTYPE_TCPIP,
   enCCTYPE_BLUETOOTH,
   enCCTYPE_RS232,
   enCCTYPE_COUNT
};

enum class udd_eCommProtocol : uint8_t
{
   enCPROT_UNKNOWN = 0,
   enCPROT_UDS,
   enCPROT_MCNET,
   enCPROT_GMLAN,
   enCPROT_COUNT
};

// enum eCommDataType
//{
//    enCDTYPE_UNKNOWN = 0,
//    enCDTYPE_CTRL_EVENT,
//    enCDTYPE_CTRL_REQUEST,
//    enCDTYPE_CTRL_RESPONSE,
//    enCDTYPE_DATA_EVENT,
//    enCDTYPE_DATA_REQUEST,
//    enCDTYPE_DATA_RESPONSE,
//    enCDTYPE_COUNT
//};

enum class udd_eCommParamType : uint8_t
{
   enCPT_UNKNOWN = 0,
   enCPT_BOOL,
   enCPT_U8,
   enCPT_U16,
   enCPT_U32,
   enCPT_STR,
   enCPT_COUNT
};

//} // end of namespace

constexpr uint8_t UDD_C_U8_CHANNEL_UNKNOWN   = 0x00U;
constexpr uint8_t UDD_C_U8_CHANNEL_CAN       = 0x01U;
constexpr uint8_t UDD_C_U8_CHANNEL_LIN       = 0x02U;
constexpr uint8_t UDD_C_U8_CHANNEL_MOST      = 0x03U;
constexpr uint8_t UDD_C_U8_CHANNEL_FLEXRAY   = 0x04U;
constexpr uint8_t UDD_C_U8_CHANNEL_USB       = 0x05U;
constexpr uint8_t UDD_C_U8_CHANNEL_ETHERNET  = 0x06U;
constexpr uint8_t UDD_C_U8_CHANNEL_BLUETOOTH = 0x07U;
constexpr uint8_t UDD_C_U8_CHANNEL_RS232     = 0x08U;

constexpr uint8_t UDD_C_U8_PROTOCOL_UNKNOWN = 0x00U;
constexpr uint8_t UDD_C_U8_PROTOCOL_UDS     = 0x01U;
constexpr uint8_t UDD_C_U8_PROTOCOL_MCNET   = 0x02U;

constexpr uint8_t UDD_C_U8_OPCODE_UNKNOWN               = 0x00U;
constexpr uint8_t UDD_C_U8_OPCODE_CONTROL               = 0x01U; // internal request
constexpr uint8_t UDD_C_U8_OPCODE_REQUEST               = 0x02U; // external request
constexpr uint8_t UDD_C_U8_OPCODE_RESPONSE              = 0x03U; // external response
constexpr uint8_t UDD_C_U8_OPCODE_RESPONSE_ON_EVENT     = 0x04U; // external response on event
constexpr uint8_t UDD_C_U8_OPCODE_STATUS                = 0x05U; // internal status
constexpr uint8_t UDD_C_U8_OPCODE_CONFIRMATION          = 0x06U; // confirmation after a message was sent to external tester
constexpr uint8_t UDD_C_U8_OPCODE_ERROR                 = 0x07U;
constexpr uint8_t UDD_C_U8_OPCODE_REGISTRATION          = 0x08U;
constexpr uint8_t UDD_C_U8_OPCODE_REGISTRATION_STATUS   = 0x09U;
constexpr uint8_t UDD_C_U8_OPCODE_DEREGISTRATION        = 0x0AU;
constexpr uint8_t UDD_C_U8_OPCODE_DEREGISTRATION_STATUS = 0x0BU;

constexpr uint16_t UDD_C_U16_MSG_UNKNOWN             = 0x0000U;
constexpr uint16_t UDD_C_U16_MSG_CONTROL             = 0x0001U;
constexpr uint16_t UDD_C_U16_MSG_REQUEST             = 0x0002U;
constexpr uint16_t UDD_C_U16_MSG_RESPONSE            = 0x0003U;
constexpr uint16_t UDD_C_U16_MSG_TESTER_DISCONNECTED = 0x0004U;
constexpr uint16_t UDD_C_U16_MSG_BUS_RELEASED        = 0x0005U;
constexpr uint16_t UDD_C_U16_MSG_IGNITION            = 0x0006U;

} // namespace udd

} // namespace dia

#endif // DIA_COREPLUGIN_UDD_UDD_TYPES_H_INCLUDED
