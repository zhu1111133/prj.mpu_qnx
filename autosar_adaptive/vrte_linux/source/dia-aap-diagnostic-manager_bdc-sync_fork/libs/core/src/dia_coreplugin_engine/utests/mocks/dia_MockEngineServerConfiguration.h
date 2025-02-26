/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKENGINESERVERCONFIGURATION_H_
#define DIA_MOCKENGINESERVERCONFIGURATION_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_EngineServerConfiguration.h>
#include <dia_ServiceAccessInfo.h>
#include <dia_MessageBuffer.h>
#include <dia_trace.h>

namespace dia {

namespace engine {

class MockEngineServerConfiguration
   : public EngineServerConfiguration
{
public:
   //! class constructor
   MockEngineServerConfiguration( void );

   //! class destructor
   ~MockEngineServerConfiguration() override
   {
   }

   /* move from protected to public */
   tDiaResult loadSessions( const std::vector<uint8_t>& supportedSessions )
   {
      DIA_TR_SCOPE();

      return EngineServerConfiguration::loadSessions( supportedSessions );
   }

   MOCK_METHOD0( loadConfiguration, tDiaResult() );
   MOCK_CONST_METHOD1( validateProtocol, tDiaResult( const MessageBuffer& request ) );
   MOCK_CONST_METHOD3( validateRequest, tDiaResult( MessageBuffer const& request, Session const* f_pSession, std::list<std::shared_ptr<security::SecurityLevel>> const& f_SecurityLevels ) );

   MOCK_CONST_METHOD1( getServiceInfos, tDiaResult( std::vector<ServiceAccessInfo const*>& accessInfos ) );
   MOCK_CONST_METHOD1( getSubfunctionInfos, tDiaResult( std::vector<ServiceAccessInfo>& accessInfos ) );

   virtual tDiaResult mock_enableManufacturerSupplierConfiguration();
   virtual tDiaResult mock_disableManufacturerSupplierConfiguration();
};

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKENGINESERVERCONFIGURATION_H_ */
