//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_ENGINESERVERCONFIGURATION_H_INCLUDED
#define TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_ENGINESERVERCONFIGURATION_H_INCLUDED

#include <dia_SessionTimingParameter.h>

#include <vector>
#include <map>
#include <list>
#include <limits>

namespace dia {

namespace ukernel { class ConfigurationItem; }
namespace security { class SecurityLevel; }

namespace engine {

constexpr uint16_t DIA_C_U16_MAX_SESSION_PER_ENGINE         = 25U;
constexpr uint16_t DIA_C_U16_MAX_SECURITY_LEVELS_PER_ENGINE = 5U;

class EngineServerConfiguration
{
public:
   struct ServiceDataItem
   {
      //! service identifier
      uint8_t                                           mSID;
      //! diagnostic data identifier
      uint16_t                                          mDID;
      //! length of the DID
      uint16_t                                          mDIDLen;
      //! run level information
      uint8_t                                           mRunLevel;
      //! supported sessions
      std::vector<uint8_t>                              mSupportedSessions;
      //! supported security levels
      std::vector<UID>                                  mSupportedSecurityLevels;
      //! key is 16bit to cover case where we will use DID as key for legnth info
      //! <KEY <Min,Max>>
      std::map<uint16_t, std::pair<uint32_t, uint32_t>> mBytesLengthMap;
      //! key is 16bit to cover case where we will use DID as key for response legnth info
      //! <KEY <Min,Max>>
      std::map<uint16_t, std::pair<uint32_t, uint32_t>> mBytesRespLengthMap;
   };

   struct ServiceInfo
   {
      //! service identifier
      uint8_t  mSID;
      //! diagnostic data identifier
      uint8_t  mAccessInfo;
      //! length of the DID
      uint16_t mDIDLen;
      //! supported sessions
      uint8_t  mSupportedSessions[DIA_C_U16_MAX_SESSION_PER_ENGINE];
      //! supported security levels
      UID      mSupportedSecurityLevels[DIA_C_U16_MAX_SECURITY_LEVELS_PER_ENGINE];
   };

   EngineServerConfiguration( const char*, dia_enProtocol protocol = DIA_EN_PROTOCOL_UDS )
      : mPermissionCheckManufacturerValue{ false },
        mPermissionCheckSupplierValue{ false }
   {
      (void) protocol;
   }

   virtual ~EngineServerConfiguration()
   {
   }

   tDiaResult loadSessions( std::vector<uint8_t> const& )
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult loadSessions( std::vector<std::string> const& )
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult loadServiceInfo( std::vector<ServiceInfo> const& f_SrvInfoRep )
   {
      for( const auto& srvInfoRep : f_SrvInfoRep )
      {
         mSrvInfoRep.push_back( srvInfoRep );
      }

      return dia::DIA_SUCCESS;
   }

   tDiaResult loadServiceInfo( std::vector<ServiceDataItem> const& f_SrvDataRep )
   {
      for( const auto& srvDataRep : f_SrvDataRep )
      {
         mSrvDataRep.push_back( srvDataRep );
      }

      return dia::DIA_SUCCESS;
   }

   void loadSessionTimingParameters( t_SessionTimingParameterMap const& )
   {
   }

   void loadSessionTimingParameters( std::vector<std::string> const& )
   {
   }

   bool mPermissionCheckManufacturerValue;

   bool mPermissionCheckSupplierValue;

   std::vector<EngineServerConfiguration::ServiceInfo>     mSrvInfoRep;
   std::vector<EngineServerConfiguration::ServiceDataItem> mSrvDataRep;
};

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_ENGINESERVERCONFIGURATION_H_INCLUDED
