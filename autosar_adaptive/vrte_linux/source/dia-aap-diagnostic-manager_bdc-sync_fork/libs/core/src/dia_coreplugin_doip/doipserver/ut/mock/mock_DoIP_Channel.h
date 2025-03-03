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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include "gmock/gmock.h"

#ifndef MOCK_DOIP_CHANNEL_H
#define MOCK_DOIP_CHANNEL_H

#include "gmock/gmock.h"
#include "mock_types.h"


#include "DoIP_Channel.h"

namespace dia {

namespace doip {

class Mock_DoIP_Channel
   : public DoIP_Channel
{
public:
   Mock_DoIP_Channel( DoIP_Connection& oConn, uint16_t u16TargetAddress )
      : DoIP_Channel( oConn, u16TargetAddress )
   {
   }

   ~Mock_DoIP_Channel() override
   {
   }

   virtual void vTraceStackDump() const
   {
   }

   MOCK_METHOD1( rxStartOfReception, uint32_t( uint32_t ) );
   MOCK_METHOD2( vRxIndication, void (uint8_t [], uint32_t) );
   MOCK_METHOD1( vTxConfirmation, void (bool) );
   MOCK_METHOD1( vRxError, void (uint32_t) );
};

} // namespace doip

} // namespace dia

#endif
