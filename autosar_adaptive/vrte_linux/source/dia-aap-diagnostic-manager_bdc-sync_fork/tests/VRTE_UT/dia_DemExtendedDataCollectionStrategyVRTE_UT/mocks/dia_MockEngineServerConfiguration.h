/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_ENGINE_SERVER_CONFIGURATION_H_
#define TESTS_VRTE_UT_MOCKS_ENGINE_SERVER_CONFIGURATION_H_

#include "gmock/gmock.h"
#include <dia_EngineServerConfiguration.h>
#include <dia_EngineConfiguration.h>

using namespace dia::engine;
using namespace dia;

class MockEngineServerConfiguration
{
public:
   //mock methods
   MOCK_CONST_METHOD1( validateProtocol, tDiaResult( MessageBuffer const& ) );
   MOCK_CONST_METHOD2( querySessions, tDiaResult( LookupKey const&, std::vector<uint8_t>& ) );
   MOCK_CONST_METHOD4( querySubFuncIDs, tDiaResult( Session const*, uint8_t const, std::vector<uint8_t>&, uint16_t const ) );
   MOCK_METHOD1( updateSessions, tDiaResult( std::vector<uint8_t> const& ) );
   MOCK_METHOD1( updateSessions, tDiaResult( std::vector<std::string> const& ) );
   //MOCK_METHOD1( updateServiceInfo, tDiaResult( std::map<uint8_t, std::shared_ptr<ServiceAccessInfo>> const& ) );
   //MOCK_METHOD1( updateServiceInfo, tDiaResult( std::vector<std::shared_ptr<ServiceAccessInfo>> const& ) );
   //MOCK_METHOD1( updateServiceSubfunctionInfo, tDiaResult( std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> const& ) );
   //MOCK_CONST_METHOD1( getServiceInfos, tDiaResult( std::vector<ServiceAccessInfo const*>& ) );
   //MOCK_CONST_METHOD1( getSubfunctionInfos, tDiaResult( std::vector<ServiceAccessInfo>& ) );
   MOCK_CONST_METHOD1( calcSubFuncKey, uint32_t( LookupKey const& ) );
   //MOCK_CONST_METHOD1( calcSubFuncKey, uint32_t( std::shared_ptr<ServiceAccessInfo> const& ) );
   MOCK_CONST_METHOD2( calcSubFuncKey, uint32_t( uint8_t const, uint16_t const ) );
   MOCK_METHOD1( loadSessions, tDiaResult( std::vector<uint8_t> const& ) );
   MOCK_METHOD1( loadSessions, tDiaResult( std::vector<std::string> const& ) );
   MOCK_METHOD1( loadServiceInfo_1, tDiaResult( std::vector<EngineServerConfiguration::ServiceInfo> const& ) );
   MOCK_METHOD1( loadServiceInfo_2, tDiaResult( std::vector<EngineServerConfiguration::ServiceDataItem> const& ) );
   MOCK_METHOD1( loadServiceInfo_3, tDiaResult( std::vector<std::string> const& ) );
   MOCK_METHOD1( loadSessionTimingParameters_1, void( t_SessionTimingParameterMap const& ) );
   MOCK_METHOD1( loadSessionTimingParameters_2, void( std::vector<std::string> const& ) );

};

MockEngineServerConfiguration* mockEngineServerConfigurationptr { nullptr };

namespace dia 
{
namespace engine 
{

tDiaResult EngineServerConfiguration::validateProtocol( MessageBuffer const& f_Request ) const
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->validateProtocol( f_Request );
}

tDiaResult EngineServerConfiguration::querySessions( LookupKey const& f_Key, std::vector<uint8_t>& f_OutSupportedSessions ) const
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->querySessions( f_Key, f_OutSupportedSessions );
}

tDiaResult EngineServerConfiguration::querySubFuncIDs( Session const* f_pSession, uint8_t const f_Service, std::vector<uint8_t>& f_OutSupportedIdents, uint16_t const f_BitMask ) const
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->querySubFuncIDs( f_pSession, f_Service, f_OutSupportedIdents, f_BitMask );
}

tDiaResult EngineServerConfiguration::updateSessions( std::vector<uint8_t> const& f_SupportedSessions )
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->updateSessions( f_SupportedSessions );
}

tDiaResult EngineServerConfiguration::updateSessions( std::vector<std::string> const& f_ConfigTreePath )
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->updateSessions( f_ConfigTreePath );
}

tDiaResult EngineServerConfiguration::updateServiceInfo( std::map<uint8_t, std::shared_ptr<ServiceAccessInfo>> const& f_SrvInfo )
{
   //return mockEngineServerConfigurationptr->updateServiceInfo( f_SrvInfo );
   (void)f_SrvInfo;
   tDiaResult retCode { DIA_SUCCESS };
   return retCode;
}

tDiaResult EngineServerConfiguration::updateServiceInfo( std::vector<std::shared_ptr<ServiceAccessInfo>> const& f_SrvInfo )
{
   //return mockEngineServerConfigurationptr->updateServiceInfo( f_SrvInfo );
   (void)f_SrvInfo;
   tDiaResult retCode { DIA_SUCCESS };
   return retCode;
}

tDiaResult EngineServerConfiguration::updateServiceSubfunctionInfo( std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> const& f_SrvSubfuncInfo )
{
   //return mockEngineServerConfigurationptr->updateServiceSubfunctionInfo( f_SrvSubfuncInfo );
   (void)f_SrvSubfuncInfo;
   tDiaResult retCode { DIA_SUCCESS };
   return retCode;
}

tDiaResult EngineServerConfiguration::getServiceInfos( std::vector<ServiceAccessInfo const*>& f_AccessInfos ) const
{
   //return mockEngineServerConfigurationptr->getServiceInfos( f_AccessInfos );
   (void)f_AccessInfos;
   tDiaResult retCode { DIA_SUCCESS };
   return retCode;
}

tDiaResult EngineServerConfiguration::getSubfunctionInfos( std::vector<ServiceAccessInfo>& f_AccessInfos ) const
{
   //return mockEngineServerConfigurationptr->getSubfunctionInfos( f_AccessInfos );
   (void)f_AccessInfos;
   tDiaResult retCode { DIA_SUCCESS };
   return retCode;
}

uint32_t EngineServerConfiguration::calcSubFuncKey( LookupKey const& f_Key ) const
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return 0U;
   }
   return mockEngineServerConfigurationptr->calcSubFuncKey( f_Key );
}

uint32_t EngineServerConfiguration::calcSubFuncKey( std::shared_ptr<ServiceAccessInfo> const& f_Key ) const
{
   //return mockEngineServerConfigurationptr->calcSubFuncKey( f_Key );
   (void)f_Key;
   uint32_t subFuncKey = 1U;
   return subFuncKey;
}

uint32_t EngineServerConfiguration::calcSubFuncKey( uint8_t const f_Sid, uint16_t const f_Did ) const
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return 0U;
   }
   return mockEngineServerConfigurationptr->calcSubFuncKey( f_Sid, f_Did );
}

tDiaResult EngineServerConfiguration::loadSessions( std::vector<uint8_t> const& f_SupportedSessions )
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->loadSessions( f_SupportedSessions );
}

tDiaResult EngineServerConfiguration::loadSessions( std::vector<std::string> const& f_ConfigTreePath )
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->loadSessions( f_ConfigTreePath );
}

tDiaResult EngineServerConfiguration::loadServiceInfo( std::vector<EngineServerConfiguration::ServiceInfo> const& f_SrvInfoRep )
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->loadServiceInfo_1( f_SrvInfoRep );
}

tDiaResult EngineServerConfiguration::loadServiceInfo( std::vector<EngineServerConfiguration::ServiceDataItem> const& f_SrvDataRep )
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->loadServiceInfo_2( f_SrvDataRep );
}

tDiaResult EngineServerConfiguration::loadServiceInfo( std::vector<std::string> const& f_ConfigTreePath )
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockEngineServerConfigurationptr->loadServiceInfo_3( f_ConfigTreePath );
}

void EngineServerConfiguration::loadSessionTimingParameters( t_SessionTimingParameterMap const& f_SessionTimingParametersMap )
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return;
   }
   return mockEngineServerConfigurationptr->loadSessionTimingParameters_1( f_SessionTimingParametersMap );
}

void EngineServerConfiguration::loadSessionTimingParameters( std::vector<std::string> const& f_ConfigTreePath )
{
   if (!mockEngineServerConfigurationptr)
   {
      std::cerr << "Initialize mockEngineServerConfigurationptr!" << std::endl;
      return;
   }
   return mockEngineServerConfigurationptr->loadSessionTimingParameters_2( f_ConfigTreePath );
}

EngineConfiguration::EngineConfiguration()
{}

EngineConfiguration::EngineConfiguration( const char* name, dia_enProtocol protocol )
{
   (void)name;
   (void)protocol;
}

EngineConfiguration::~EngineConfiguration()
{}

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_ENGINE_SERVER_CONFIGURATION_H_
