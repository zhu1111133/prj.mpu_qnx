/*!
 * \file
 *
 * \brief      mock for DoIP_Channel
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2023 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "gmock/gmock.h"

#ifndef MOCK_DOIP_CHANNEL_H
#define MOCK_DOIP_CHANNEL_H

// project includes
#include "DoIP_Channel.h"

// 3rd library headers
#include "gmock/gmock.h"

namespace dia {

namespace doip {

/**
 * @brief Mock class for DoIP_Channel.
 *
 * This class is used for mocking the DoIP_Channel class in unit tests.
 * It inherits from the DoIP_Channel class and overrides its methods with mock implementations.
 */
class Mock_DoIP_Channel
   : public DoIP_Channel
{
public:
   // constructor
   Mock_DoIP_Channel( DoIP_Connection& oConn, uint16_t u16TargetAddress )
      : DoIP_Channel( oConn, u16TargetAddress )
   {
   }

   MOCK_METHOD( uint32_t, rxStartOfReception, ( uint32_t f_len ) );
   MOCK_METHOD( void, vRxIndication, ( uint8_t f_au8Data[], uint32_t f_len ) );
   MOCK_METHOD( void, vTxConfirmation, ( bool bOk ) );
   MOCK_METHOD( void, vRxError, ( uint32_t u32Error ) );
   MOCK_METHOD( void, vTraceStackDump, ( ), ( const ) );
   MOCK_METHOD0( vCallCancelEvent, void() );
};

} // namespace doip

} // namespace dia

#endif
