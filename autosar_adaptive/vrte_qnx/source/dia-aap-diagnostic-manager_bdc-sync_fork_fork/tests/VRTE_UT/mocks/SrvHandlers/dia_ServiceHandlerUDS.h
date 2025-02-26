/*!
 * \file    dia_ServiceHandlerUDS.h
 *
 * \class   ServiceHandlerUDS
 *
 * \brief   Mock for ServiceHandlerUDS Class implementation
 *
 * \ingroup  mock
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_SERVICEHANDLERUDS_MOCK_H_
#define DIA_SERVICEHANDLERUDS_MOCK_H_

#include <dia_ServiceHandler.h>
#include <dia_MessageBuffer.h>
#include "gmock/gmock.h"

namespace dia {

namespace engine {

class ServiceHandlerUDS
   : public ServiceHandler
{
public:
   ServiceHandlerUDS( const char*, uint8_t sid, uint8_t did )
      : mSID( sid ),
        mDID( did ),
        mDIDLen( 1U ),
        msg( new MessageBuffer() )
   {
   }

   ServiceHandlerUDS( const char*, uint8_t sid, uint16_t did )
      : mSID( sid ),
        mDID( did ),
        mDIDLen( 2 ),
        msg( new MessageBuffer() )
   {
   }

   ServiceHandlerUDS( const char*, uint32_t )
      : mSID( 1 ),
        mDID( 1 ),
        mDIDLen( 2 ),
        msg( new MessageBuffer() )
   {
   }

   ServiceHandlerUDS( const char*, uint8_t sid, uint8_t did, uint32_t )
      : mSID( sid ),
        mDID( did ),
        mDIDLen( 1U ),
        msg( new MessageBuffer() )
   {
   }

   ServiceHandlerUDS( const char*, uint8_t sid, uint16_t did, uint32_t )
      : mSID( sid ),
        mDID( did ),
        mDIDLen( 2 ),
        msg( new MessageBuffer() )
   {
   }

   ServiceHandlerUDS( const char*, uint8_t sid, uint32_t )
      : mSID( sid ),
        mDID( 1 ),
        mDIDLen( 2 ),
        msg( new MessageBuffer() )
   {
   }

   virtual ~ServiceHandlerUDS()
   {
   };

   void vOnTimeout( void ) override
   {
   }

   void vOnCancel( void ) override
   {
   }

   tDiaResult makeLookupKeys( std::vector<LookupKey*>& ) override
   {
      return DIA_SUCCESS;
   }

   virtual uint8_t getSID( void ) const
   {
      return mSID;
   }

   virtual uint16_t getDID( void ) const
   {
      return mDID;
   }

   void vProcessRequest( const std::vector<tArgsType>& ) override
   {
   }

   MOCK_METHOD0( oDiagMsgBuffer, MessageBuffer & ( void ) );
   MOCK_METHOD1( vSendErrorCodeAsNRC, void ( const uint32_t diaErroCode ) );
   MOCK_CONST_METHOD1( vSendNegativeResponse, void ( uint8_t errCode ) );
   MOCK_CONST_METHOD0( vResReadyAndQuit, void ( void ) );
   MOCK_CONST_METHOD0( vCancellationConfirmed, void ( void ) );

protected:
   uint8_t        mSID;
   uint16_t       mDID;
   uint16_t       mDIDLen;
   MessageBuffer* msg;
};

} // namespace engine

} // namespace dia
#endif /* DIA_SERVICEHANDLERUDS_MOCK_H_ */
