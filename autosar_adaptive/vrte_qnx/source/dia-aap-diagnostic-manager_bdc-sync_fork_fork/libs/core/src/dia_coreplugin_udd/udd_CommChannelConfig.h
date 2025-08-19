/*!
 * \file
 *
 * \brief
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
#ifndef __INCLUDED_UDD_COMMUNICATION_CHANNEL_CONFIGURATION__
#define __INCLUDED_UDD_COMMUNICATION_CHANNEL_CONFIGURATION__

#include <dia_core.h>

namespace dia {

namespace udd {

constexpr uint16_t UDD_CHANNEL_EXT_CONFIG_ELEM_MAX = 20U;

//#############################################################################
//#
//# A unique range for project specific channel IDs is reserved
//#
//#############################################################################

// start addresses of known channel ranges
constexpr uint32_t UDD_CHANNEL_RANGE_START_COMMON = 0x00000000U;

} // namespace udd

} // namespace dia

// the following macros might be used to assign property IDs to a certain range
#define UDD_CHANNEL_COMMON( cid )   ( ( (uint32_t) ( cid ) ) | dia::udd::UDD_CHANNEL_RANGE_START_COMMON )

namespace dia {

namespace udd {

//#############################################################################
//#
//# Common Property Key Definitions
//#
//#############################################################################
constexpr uint32_t UDD_CHANNEL_UID_UNKNOWN = 0xFFFFFFFFU;

constexpr uint32_t UDD_CHANNEL_UID_UDS_CAN     = UDD_CHANNEL_RANGE_START_COMMON | 0x00000001U;
constexpr uint32_t UDD_CHANNEL_UID_UDS_RUN_IN  = UDD_CHANNEL_RANGE_START_COMMON | 0x00000002U;
constexpr uint32_t UDD_CHANNEL_UID_UDS_BURN_IN = UDD_CHANNEL_RANGE_START_COMMON | 0x00000003U;
constexpr uint32_t UDD_CHANNEL_UID_UDS_LIN     = UDD_CHANNEL_RANGE_START_COMMON | 0x00000004U;
constexpr uint32_t UDD_CHANNEL_UID_UDS_TCPIP   = UDD_CHANNEL_RANGE_START_COMMON | 0x00000005U;
constexpr uint32_t UDD_CHANNEL_UID_UDS_DOIP    = UDD_CHANNEL_RANGE_START_COMMON | 0x00000006U;

// LAST: 0x00000003

//--- physical layer types ----------------------------------------------------

enum class udd_enChannelPhysicalLayer : uint8_t
{
   UDD_CHANNEL_PHYSICAL_LAYER_UNKNOWN = 0,
   UDD_CHANNEL_PHYSICAL_LAYER_BLUETOOTH,
   UDD_CHANNEL_PHYSICAL_LAYER_CAN,
   UDD_CHANNEL_PHYSICAL_LAYER_ETHERNET,
   UDD_CHANNEL_PHYSICAL_LAYER_FLEXRAY,
   UDD_CHANNEL_PHYSICAL_LAYER_LIN,
   UDD_CHANNEL_PHYSICAL_LAYER_LOCAL,
   UDD_CHANNEL_PHYSICAL_LAYER_RS232,
   UDD_CHANNEL_PHYSICAL_LAYER_SPI,
   UDD_CHANNEL_PHYSICAL_LAYER_USB,
   UDD_CHANNEL_PHYSICAL_LAYER_COUNT
};

//--- protocol types ----------------------------------------------------------

enum class udd_enChannelProtocol : uint8_t
{
   UDD_CHANNEL_PROTOCOL_UNKNOWN = 0,
   UDD_CHANNEL_PROTOCOL_UDS,
   UDD_CHANNEL_PROTOCOL_COUNT
};

struct udd_ChannelInfo
{
   //! unique identifier of the UDD channel
   uint32_t                   mUID;
   //! LUN (logical unit identifier) to refer to sub channel
   uint32_t                   mLUN;
   //! physical layer used by the UDD channel
   udd_enChannelPhysicalLayer mPhysicalLayer;
   //! protocol used on the UDD channel
   udd_enChannelProtocol      m_protocol;
   //! control flags for the UDD channel
   uint32_t                   mControlFlags;
   //! data field for additional configuration
   uint32_t                   mChannelExtData[UDD_CHANNEL_EXT_CONFIG_ELEM_MAX];
};

constexpr uint32_t UDD_CHANNEL_FLAG_RX_ENABLE   = 0x00000001U;
constexpr uint32_t UDD_CHANNEL_FLAG_RXTX_ENABLE = 0x00000003U;
constexpr uint32_t UDD_CHANNEL_FLAG_TX_ENABLE   = 0x00000002U;

//#############################################################################
//#
//# Detailed descriptions of common properties
//#
//#############################################################################

const udd_ChannelInfo
   aCommonChannelData[] =
{
   // channel UID                   // LUN   // phys. layer                      // protocol                   // flags                         // extended data field
   { UDD_CHANNEL_UID_UDS_CAN,    0U, udd_enChannelPhysicalLayer::UDD_CHANNEL_PHYSICAL_LAYER_CAN,   udd_enChannelProtocol::UDD_CHANNEL_PROTOCOL_UDS,     UDD_CHANNEL_FLAG_RX_ENABLE,   { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U } },
   { UDD_CHANNEL_UID_UDS_LIN,    0U, udd_enChannelPhysicalLayer::UDD_CHANNEL_PHYSICAL_LAYER_LIN,   udd_enChannelProtocol::UDD_CHANNEL_PROTOCOL_UNKNOWN, UDD_CHANNEL_FLAG_RX_ENABLE,   { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U } },
   { UDD_CHANNEL_UID_UDS_RUN_IN, 0U, udd_enChannelPhysicalLayer::UDD_CHANNEL_PHYSICAL_LAYER_LOCAL, udd_enChannelProtocol::UDD_CHANNEL_PROTOCOL_UDS,     UDD_CHANNEL_FLAG_RXTX_ENABLE, { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U } }
};

} // namespace udd

} // namespace dia
#endif /* __INCLUDED_UDD_COMMUNICATION_CHANNEL_CONFIGURATION__ */
