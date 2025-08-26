/*!
 * \file
 *
 * \brief      Mock for ServiceHandler class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_SERVICE_HANDLER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_SERVICE_HANDLER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_ServiceHandler.h>

namespace dia {

namespace engine {

class dia_MockServiceHandler
   : public ServiceHandler
{
public:
   dia_MockServiceHandler()
   {
   }

   dia_MockServiceHandler( const char* name )
      : ServiceHandler( name )
   {
   }

   MOCK_METHOD0( vPreProcessRequest, void() );
   MOCK_METHOD1( vProcessRequest, void (const std::vector<tArgsType>&) );
   MOCK_METHOD0( postProcessRequest, void() );
   MOCK_METHOD0( vOnTimeout, void() );
   MOCK_METHOD0( vOnCancel, void() );
   MOCK_METHOD1( setName, tDiaResult( const char* name ) );
   MOCK_CONST_METHOD0( getName, const char* ( ) );
   MOCK_CONST_METHOD0( getProcessingTimeoutValue, uint32_t() );
   MOCK_METHOD1( setSpecificProcessingTimeoutValue, void (uint32_t) );
   MOCK_METHOD1( makeLookupKeys, tDiaResult( std::vector<LookupKey*>& ) );

   void mock_SetGenericSid( uint8_t sid )
   {
      mGenericSid = sid;
   }

   uint8_t getGenericSid() const override
   {
      return mGenericSid;
   }

protected:
   uint8_t mGenericSid { 0U };
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_SERVICE_HANDLER_H_INCLUDED
