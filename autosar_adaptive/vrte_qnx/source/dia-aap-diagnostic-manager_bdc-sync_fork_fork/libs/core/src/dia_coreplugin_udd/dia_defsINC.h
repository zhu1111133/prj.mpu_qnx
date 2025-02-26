/*!
 * \file
 *
 * \brief      Defines for INC Communication Channel
 *
 * \details    Defines for INC Communication Channel
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2016 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_DEFS_INC__
#define __INCLUDED_DIA_DEFS_INC__

namespace dia {

namespace udd {

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// component status
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// PDU IDs
constexpr uint8_t SCC_DIAGNOSIS_C_COMPONENT_STATUS = 0x20;
constexpr uint8_t SCC_DIAGNOSIS_R_COMPONENT_STATUS = 0x21;

constexpr uint16_t SCC_DIAGNOSIS_COMPONENT_STATUS_MSGLEN            = 4;
constexpr uint8_t  SCC_DIAGNOSIS_COMPONENT_STATUS_IDX_STATUS        = 1;
constexpr uint8_t  SCC_DIAGNOSIS_COMPONENT_STATUS_IDX_MAJOR_VERSION = 2;
constexpr uint8_t  SCC_DIAGNOSIS_COMPONENT_STATUS_IDX_MINOR_VERSION = 3;
constexpr uint8_t  SCC_DIAGNOSIS_COMPONENT_STATUS_UNKNOWN           = 0x00;
constexpr uint8_t  SCC_DIAGNOSIS_COMPONENT_STATUS_ACTIVE            = 0x01;
constexpr uint8_t  SCC_DIAGNOSIS_COMPONENT_STATUS_INACTIVE          = 0x02;
constexpr uint8_t  SCC_DIAGNOSIS_COMPONENT_STATUS_MAJOR_VERSION     = 0x01;
constexpr uint8_t  SCC_DIAGNOSIS_COMPONENT_STATUS_MINOR_VERSION     = 0x00;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// state update
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// PDU IDs
constexpr uint8_t SCC_DIAGNOSIS_C_STATE_UPDATE = 0x34;
constexpr uint8_t SCC_DIAGNOSIS_R_STATE_UPDATE = 0x35;

constexpr uint8_t SCC_DIAGNOSIS_C_STATE_UPDATE_MSGLEN         = 7;
constexpr uint8_t SCC_DIAGNOSIS_C_STATE_UPDATE_IDX_SESSION_ID = 2;
constexpr uint8_t SCC_DIAGNOSIS_C_STATE_UPDATE_IDX_BITMASK_1  = 3;
constexpr uint8_t SCC_DIAGNOSIS_C_STATE_UPDATE_IDX_BITMASK_2  = 4;
constexpr uint8_t SCC_DIAGNOSIS_C_STATE_UPDATE_IDX_BITMASK_3  = 5;
constexpr uint8_t SCC_DIAGNOSIS_C_STATE_UPDATE_IDX_BITMASK_4  = 6;

constexpr uint32_t SCC_DIAGNOSIS_C_STATE_UPDATE_TESTER_PRESENT_BITMASK = 0x80000000;
constexpr uint32_t SCC_DIAGNOSIS_C_STATE_UPDATE_INITIAL_BITMASK        = 0xFFFFFFFF;
constexpr uint32_t SCC_DIAGNOSIS_C_STATE_UPDATE_OPMODE_STATUSMASK      = 0x00780000;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// force state change
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// PDU IDs
constexpr uint8_t SCC_DIAGNOSIS_C_FORCE_STATE_CHANGE = 0x46;
constexpr uint8_t SCC_DIAGNOSIS_R_FORCE_STATE_CHANGE = 0x47;

constexpr uint8_t SCC_DIAGNOSIS_C_FORCE_STATE_CHANGE_MSGLEN         = 7;
constexpr uint8_t SCC_DIAGNOSIS_C_FORCE_STATE_CHANGE_IDX_SESSION_ID = 2;
constexpr uint8_t SCC_DIAGNOSIS_C_FORCE_STATE_CHANGE_IDX_BITMASK_1  = 3;
constexpr uint8_t SCC_DIAGNOSIS_C_FORCE_STATE_CHANGE_IDX_BITMASK_2  = 4;
constexpr uint8_t SCC_DIAGNOSIS_C_FORCE_STATE_CHANGE_IDX_BITMASK_3  = 5;
constexpr uint8_t SCC_DIAGNOSIS_C_FORCE_STATE_CHANGE_IDX_BITMASK_4  = 6;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// diagnosis request
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// PDU IDs
constexpr uint8_t SCC_DIAGNOSIS_C_REQUEST = 0x30;
constexpr uint8_t SCC_DIAGNOSIS_R_REQUEST = 0x31;

constexpr uint8_t SCC_DIAGNOSIS_C_REQUEST_MSGLEN_MIN = 2;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// diagnosis response
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// PDU IDs
constexpr uint8_t SCC_DIAGNOSIS_C_DIAG_RESPONSE = 0x32;
constexpr uint8_t SCC_DIAGNOSIS_R_DIAG_RESPONSE = 0x33;

constexpr uint16_t SCC_DIAGNOSIS_R_DIAG_RESPONSE_MSGLEN      = 2;
constexpr uint8_t  SCC_DIAGNOSIS_DIAG_RESPONSE_IDX_TP_MARKER = 0;
constexpr uint8_t  SCC_DIAGNOSIS_DIAG_RESPONSE_TP_MARKER     = 0x00;

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

constexpr uint16_t SCC_DIAGNOSIS_C_MIN_MSGLEN        = 2;
constexpr uint16_t SCC_DIAGNOSIS_CONFIRMATION_MSGLEN = 2;

constexpr uint16_t SCC_DIAGMSG_IDX_MSG_ID     = 0;
constexpr uint16_t SCC_DIAGMSG_IDX_CHANNEL_ID = 1;

constexpr uint32_t DIA_REMOVE_SECURITY_LEVEL_BITMASK    = 0x807FFFFF;                      // = 1000 0000 0111 1111 1111 1111 1111 1111, remove Bit 1 - 8 = Project specific Security Levels
constexpr uint32_t DIA_SECURITY_LEVEL_NUMBER_LEFT_SHIFT = 23;                              // security level from property is shifted by 23 to left, so as to be added into state bitmask

constexpr uint8_t DIA_C_U8_INVALID_CHANNEL_ID = 0xFF;

constexpr uint16_t DIA_C_U16_INC_DEFAULT_MSG_SIZE = 4100;                            // Need space for INC header + max. 4095 bytes via ISOTP

} // namespace udd

} // namespace dia
#endif /* __INCLUDED_DIA_DEFS_INC__ */
