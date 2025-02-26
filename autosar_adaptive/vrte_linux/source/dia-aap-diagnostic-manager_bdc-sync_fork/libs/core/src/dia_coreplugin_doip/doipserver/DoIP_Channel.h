/*!
 * \file
 *
 * \brief      definition of a DoIP channel
 *
 * \details    a channel is a communication pipe between a DoIP tester entity
 *             and one node in the sub-network behind the DoIP server where
 *             this stack serves as gateway.
 *             (this may also be internal pipe to another local process)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DOIP_DOIP_CHANNEL_H_INCLUDED
#define DIA_COREPLUGIN_DOIP_DOIP_CHANNEL_H_INCLUDED
// project headers
#include "DoIP_ServerCfg.h"

// 3rd library headers

// C++ standard library headers

namespace dia {
namespace doip {

class DoIP_Connection;
class DoIP_Protocol;


class DoIP_Channel
{
public:
   DoIP_Channel( DoIP_Connection& oConn, uint16_t u16TargetAddress );

   virtual ~DoIP_Channel();

   virtual void vTraceStackDump() const = 0;

   const uint16_t cu16TargetAddress;

   virtual uint32_t rxStartOfReception( uint32_t f_len )             = 0;
   virtual void vRxIndication( uint8_t f_au8Data[], uint32_t f_len ) = 0;
   virtual void vTxConfirmation( bool bOk )                          = 0;
   virtual void vRxError( uint32_t u32Error )                        = 0;

   virtual bool isFunctionalTA() const
   {
      // ISO/SAE-reserved functional group addresses are from 0xE000 to 0xE3FF

      // vehicle manufacturer defined functional group addresses are from 0xE400 to 0xEFFF
      return( ( this->cu16TargetAddress >= 0xE000U ) &&
              ( this->cu16TargetAddress <= 0xEFFFU ) );
   }

   virtual bool isPhysicalTA() const
   {
      return( !isFunctionalTA() );
   }

protected:
   DoIP_Connection& oConn;
};

} // namespace doip
} // namespace dia

#endif // DIA_COREPLUGIN_DOIP_DOIP_CHANNEL_H_INCLUDED
