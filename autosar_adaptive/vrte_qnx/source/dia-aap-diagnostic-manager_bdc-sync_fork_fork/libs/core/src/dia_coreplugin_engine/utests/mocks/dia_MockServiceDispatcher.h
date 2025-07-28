/*!
 * \file
 *
 * \brief      Mock for ServiceDispatcher class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_SERVICE_DISPATCHER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_SERVICE_DISPATCHER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_ServiceDispatcher.h>

namespace dia {

namespace engine {

class MockServiceDispatcher
   : public ServiceDispatcher
{
public:
   //MockServiceDispatcher( ) //: ServiceDispatcher( )
   //{
   //   // Set default behavior
   //   //ON_CALL( *this, lookup ).WillByDefault( [ this ]( const MessageBuffer& msgBuffer ) -> tDiaResult {
   //   //   return mock_call_nonmock_lookup( msgBuffer );
   //   //} );
   //}

   MOCK_METHOD1( getServiceHandler, ServiceHandler * ( LookupKey * pKey ) );
   MOCK_CONST_METHOD0( bIsServiceActive, bool() );
   MOCK_METHOD0( resetServiceHandler, tDiaResult() );
   MOCK_METHOD1( lookup, tDiaResult( const MessageBuffer& msgBuffer ) );

   tDiaResult mock_call_nonmock_lookup( const MessageBuffer& msgBuffer )
   {
      return ServiceDispatcher::lookup( msgBuffer );
   }
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_SERVICE_DISPATCHER_H_INCLUDED
