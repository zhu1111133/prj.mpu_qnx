/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_ENGINE_SERVER_CONFIGURATION_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_ENGINE_SERVER_CONFIGURATION_H_INCLUDED

#include <dia_core.h>
#include "dia_EngineConfiguration.h"
#include "dia_SessionTimingParameter.h"
#include <dia_trace.h>
#include <vector>
#include <map>
#include <list>
#include <limits>

namespace dia {

namespace security {

class SecurityLevel;

}

namespace engine {

class MessageBuffer;
class ServiceAccessInfo;
class Session;
class LookupKey;
class EngineServer;

constexpr uint16_t DIA_C_U16_MAX_SESSION_PER_ENGINE         = 25U;
constexpr uint16_t DIA_C_U16_MAX_SECURITY_LEVELS_PER_ENGINE = 5U;

class EngineServerConfiguration
   : public EngineConfiguration
{
public:
   class ServiceDataItem
   {
public:
      //! Constructor
      ServiceDataItem()
      {
      }

      //! Constructor
      //!
      //! \param[in] f_Sid                      -- service identifier
      //! \param[in] f_Did                      -- diagnostic data identifier
      //! \param[in] f_DidLen                   -- length of the DID
      //! \param[in] f_RunLevel                 -- run level information
      //! \param[in] f_SupportedSessions        -- supported sessions
      //! \param[in] f_SupportedSecurityLevels  -- supported security levels
      //! \param[in] f_BytesLengthMap           -- map with length information for this service
      //! \param[in] f_BytesRespLengthMap       -- map with response length information for this service
      ServiceDataItem( uint8_t f_Sid, uint16_t f_Did, uint16_t f_DidLen, uint8_t f_RunLevel,
                       std::vector<uint8_t> f_SupportedSessions, std::vector<UID> f_SupportedSecurityLevels,
                       std::map<uint16_t, std::pair<uint32_t, uint32_t>> f_BytesLengthMap     = { { 0U, std::make_pair( 0U, std::numeric_limits<uint32_t>::max() ) } },
                       std::map<uint16_t, std::pair<uint32_t, uint32_t>> f_BytesRespLengthMap = { { 0U, std::make_pair( 0U, std::numeric_limits<uint32_t>::max() ) } }
                       )
         : mSID( f_Sid ),
           mDID( f_Did ),
           mDIDLen( f_DidLen ),
           mRunLevel( f_RunLevel ),
           mSupportedSessions( f_SupportedSessions ),
           mSupportedSecurityLevels( f_SupportedSecurityLevels ),
           mBytesLengthMap( f_BytesLengthMap ),
           mBytesRespLengthMap( f_BytesRespLengthMap )
      {
      }

      //! Constructor
      //!
      //! \param[in] f_Sid                      -- service identifier
      //! \param[in] f_Did                      -- diagnostic data identifier
      //! \param[in] f_DidLen                   -- length of the DID
      //! \param[in] f_RunLevel                 -- run level information
      //! \param[in] f_SupportedSessions        -- supported sessions
      //! \param[in] f_SupportedSecurityLevels  -- supported security levels
      //! \param[in] f_MinBytes                 -- minimum length of this service
      //! \param[in] f_MaxBytes                 -- maximum length of this service
      //! \param[in] f_MinRespBytes             -- minimum response length of this service
      //! \param[in] f_MaxRespBytes             -- maximum response length of this service
      ServiceDataItem( uint8_t f_Sid, uint16_t f_Did, uint16_t f_DidLen, uint8_t f_RunLevel,
                       std::vector<uint8_t> f_SupportedSessions, std::vector<UID> f_SupportedSecurityLevels,
                       uint32_t f_MinBytes, uint32_t f_MaxBytes, uint32_t f_MinRespBytes = std::numeric_limits<uint32_t>::min(), uint32_t f_MaxRespBytes = std::numeric_limits<uint32_t>::max()
                       )
         : mSID( f_Sid ),
           mDID( f_Did ),
           mDIDLen( f_DidLen ),
           mRunLevel( f_RunLevel ),
           mSupportedSessions( f_SupportedSessions ),
           mSupportedSecurityLevels( f_SupportedSecurityLevels ),
           mBytesLengthMap( { { 0U, std::make_pair( f_MinBytes, f_MaxBytes ) } } ),
           mBytesRespLengthMap( { { 0U, std::make_pair( f_MinRespBytes, f_MaxRespBytes ) } } )
      {
      }

      //! service identifier
      uint8_t mSID;
      //! diagnostic data identifier
      uint16_t mDID;
      //! length of the DID
      uint16_t mDIDLen;
      //! run level information
      uint8_t mRunLevel;
      //! supported sessions
      std::vector<uint8_t> mSupportedSessions;
      //! supported security levels
      std::vector<UID> mSupportedSecurityLevels;
      //! If map is empty we will use 0 and std::max, otherwise we will perform a lookup in this map
      //! key is 16bit to cover case where we will use DID as key for length info
      //! <KEY <Min,Max>>
      std::map<uint16_t, std::pair<uint32_t, uint32_t>> mBytesLengthMap { { 0U, { 0U, std::numeric_limits<uint32_t>::max() } } };
      //! If map is empty we will use 0 and std::max, otherwise we will perform a lookup in this map
      //! key is 16bit to cover case where we will use DID as key for response length info
      //! <KEY <Min,Max>>
      std::map<uint16_t, std::pair<uint32_t, uint32_t>> mBytesRespLengthMap { { 0U, { 0U, std::numeric_limits<uint32_t>::max() } } };
   };

   struct ServiceInfo
   {
      //! service identifier
      uint8_t  mSID { 0U };
      //! diagnostic data identifier
      uint8_t  mAccessInfo { 0U };
      //! length of the DID
      uint16_t mDIDLen { 0U };
      //! supported sessions
      uint8_t  mSupportedSessions[DIA_C_U16_MAX_SESSION_PER_ENGINE] {};               // all elements initialized with 0U (Zero-Initialization);
      //! supported security levels
      UID      mSupportedSecurityLevels[DIA_C_U16_MAX_SECURITY_LEVELS_PER_ENGINE] {}; // all elements initialized with 0U (Zero-Initialization);
   };

public:
   //! class destructor
   ~EngineServerConfiguration() override
   {
   }

   //! Validate if protocol is equal to DIA_EN_PROTOCOL_UDS
   //!
   //! \param[in] f_Request -- message buffer which contains the request
   //!
   //! \return true if protocol is DIA_EN_PROTOCOL_UDS, otherwise false.
   virtual tDiaResult validateProtocol( MessageBuffer const& f_Request ) const;

   //! Get all supported Sessions
   //!
   //! \return std::vector with ids of supported sessions
   std::vector<uint8_t> const& getSessions() const
   {
      return mSupportedSessions;
   }

   //! Get map of Session and TimingParameter
   //!
   //! \return t_SessionTimingParameterMap with mapping between Session and TimingParameter
   t_SessionTimingParameterMap const& getSessionTimingParameters() const
   {
      return mSessionTimingParameters;
   }

   //! get reference on subfunction configuration repository
   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> const& getSubFunctionConfiguration() const
   {
      return static_cast<std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> const&>( mSubFuncRep );
   }

   //! Get shared pointer on service configuration
   std::shared_ptr<ServiceAccessInfo> getServiceConfiguration( uint8_t const f_SvcId ) const;

   virtual std::shared_ptr<ServiceAccessInfo> getServiceConfiguration( uint8_t const f_SvcId, uint8_t f_sessionID, tDiaResult& f_errorCode ) const;

   //! Get shared pointer on sub function configuration and fill output parameter errorCode with error information
   std::shared_ptr<ServiceAccessInfo> getSubFunctionConfiguration( MessageBuffer const& f_Request, uint8_t f_sessionID, tDiaResult& f_errorCode ) const;

   //! Get Sessions referenced by a LookupKey
   //!
   //! \param[in]  f_Key                  -- Key used to identify all supported Sessions
   //! \param[out] f_OutSupportedSessions -- Supported session as vector
   //!
   //! \return DIA_SUCCESS
   tDiaResult querySessions( LookupKey const& f_Key, std::vector<uint8_t>& f_OutSupportedSessions ) const;

   //! Returns a list of all available SubFuncIDs (DIDs) according the defined parameters (session & bitMask)
   //!
   //! \param[in]  f_Session            -- session for which the function shall read the data
   //! \param[in]  f_Service            -- id of service
   //! \param[out] f_OutSupportedIdents -- list where response is stored
   //! \param[in]  f_BitMask            -- if given only DIDs which match it will be returned. Usecase: if you have a certain high-byte you can read all low-bytes of that range
   //!
   //! \return True if query was successful, otherwise false.
   tDiaResult querySubFuncIDs( Session const* f_pSession, uint8_t const f_Service, std::vector<uint8_t>& f_OutSupportedIdents, uint16_t const f_BitMask = 0xFFFF ) const;

   //! Load/add information about the supported diagnostic sessions into mSupportedSessions
   //!
   //! \param[in] f_SupportedSessions -- new supported sessions identified by ID
   //!
   //! \return DIA_SUCCESS after adding new information
   tDiaResult updateSessions( std::vector<uint8_t> const& f_SupportedSessions );

   //! Load/add complete Session information (SessionID, P2Timing, etc.) about the supported diagnostic sessions from ConfigurationTree
   //!
   //! \param[in] f_ConfigTreePath -- Path to the Configuration Subtree
   //!
   //! \return DIA_SUCCESS after adding new information
   tDiaResult updateSessions( std::vector<std::string> const& f_ConfigTreePath );

   //! Load information about the supported diagnostic services like SessionControl, ECUReset, ...
   //!
   //! \param[in] f_SrvInfo -- a map of ServiceAccessInfo elements which shall be added
   //!
   //! \return DIA_SUCCESS after adding new information
   //!
   //! \todo Should be unique_ptr?!
   //! \todo what is the first element of the map is used for?
   tDiaResult updateServiceInfo( std::map<uint8_t, std::shared_ptr<ServiceAccessInfo>> const& f_SrvInfo );

   //! load information about the supported diagnostic services like SessionControl, ECUReset, ...
   //!
   //! \param[in] f_SrvInfo -- a vector of ServiceAccessInfo elements which shall be added
   //!
   //! \return DIA_SUCCESS after adding new information
   //!
   //! \todo Should be unique_ptr?!
   tDiaResult updateServiceInfo( std::vector<std::shared_ptr<ServiceAccessInfo>> const& f_SrvInfo );

   //! load information about the supported subfunctions of supported diagnostic services
   tDiaResult updateServiceSubfunctionInfo( std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> const& f_SrvSubfuncInfo );

   //! \todo: out value should be a shared_ptr?
   //! \todo: check with other projects
   virtual tDiaResult getServiceInfos( std::vector<ServiceAccessInfo const*>& f_AccessInfos ) const;

   //! \todo: out value should be a shared_ptr?
   //! \todo: check with other projects
   virtual tDiaResult getSubfunctionInfos( std::vector<ServiceAccessInfo>& f_AccessInfos ) const;

   //! Is manufacturer permission check enabled
   //!
   //! \return true if check is enabled, otherwise false.
   virtual bool getManufacturerPermissionCheckValue() const
   {
      return mPermissionCheckManufacturerValue;
   }

   //! Is supplier permission check enabled
   //!
   //! \return true if check is enabled, otherwise false.
   virtual bool getSupplierPermissionCheckValue() const
   {
      return mPermissionCheckSupplierValue;
   }

   //! calculate and return subFunctionKey from (key.getSID() << 16U) | key.getSubFuncID()
   //!
   //! \param[in] f_Key -- Key object used to compute subfunction key.
   //!
   //! \return calculated subfunction key
   uint32_t calcSubFuncKey( LookupKey const& f_Key ) const;

protected:
   //! calculate and return subFunctionKey from (key.getSID() << 16U) | key.getSubFuncID()
   //!
   //! \param[in] f_Key -- Key object used to compute subfunction key.
   //!
   //! \return calculated subfunction key
   uint32_t calcSubFuncKey( std::shared_ptr<ServiceAccessInfo> const& f_Key ) const;

   //! calculate and return key for access to MessageLengthInfo repository
   //!
   //! \param[in] f_Sid -- Service Identifier value
   //! \param[in] f_Did -- Data Identifier value
   //!
   //! \return calculated subfunction key ((f_Sid << 16U) | f_Did)
   uint32_t calcSubFuncKey( uint8_t const f_Sid, uint16_t const f_Did ) const;

   //! deprecated class constructor (no implementation)
   EngineServerConfiguration() = delete;

   //! class constructor
   //!
   //! \param[in] f_Name     -- Name of the Server
   //! \param[in] f_Protocol -- Protocol used by the Server
   EngineServerConfiguration( char const* f_pName, dia_enProtocol const f_Protocol = DIA_EN_PROTOCOL_UDS )
      : EngineConfiguration( f_pName, f_Protocol )
   {
   }

   //! Load information about the supported diagnostic sessions
   //! \deprecated will be removed in the future! We are now using ConfigurationManager
   tDiaResult loadSessions( std::vector<uint8_t> const& f_SupportedSessions );

   //! Load information about the supported diagnostic sessions from ConfigurationManager
   //!
   //! \param[in] f_ConfigTreePath -- Path to the Configuration Subtree
   //!
   //! \return tDiaResult
   tDiaResult loadSessions( std::vector<std::string> const& f_ConfigTreePath );

   //! Load information about the supported diagnostic services like SessionControl, ECUReset, ...
   //! \deprecated will be removed in the future! We are now using ConfigurationManager
   tDiaResult loadServiceInfo( std::vector<ServiceInfo> const& f_SrvInfoRep );

   //! Load information about the supported subfunctions of supported diagnostic services
   //! \deprecated will be removed in the future! We are now using ConfigurationManager
   tDiaResult loadServiceInfo( std::vector<ServiceDataItem> const& f_SrvDataRep );

   //! Load new service information from ConfigurationManager
   //!
   //! \param[in] f_ConfigTreePath -- Path to the Configuration Subtree
   //!
   //! \return tDiaResult
   tDiaResult loadServiceInfo( std::vector<std::string> const& f_ConfigTreePath );

   //! Load sessionTimingParametersMap
   //! \deprecated will be removed in the future! We are now using ConfigurationManager
   void loadSessionTimingParameters( t_SessionTimingParameterMap const& f_SessionTimingParametersMap );

   //! Load new session timing parameter from ConfigurationManager
   //!
   //! \param[in] f_ConfigTreePath -- Path to the Configuration Subtree
   void loadSessionTimingParameters( std::vector<std::string> const& f_ConfigTreePath );

private:
   //! Add all elements of f_supportedSessions to mSupportedSessions, which are not already present there
   //!
   //! \param[in] f_SupportedSessions -- sessions which shall be added to mSupportedSessions
   void addToSupportedSessions( const std::vector<uint8_t>& f_supportedSessions );

protected:
   //! supported sessions
   std::vector<uint8_t>        mSupportedSessions;
   t_SessionTimingParameterMap mSessionTimingParameters;

   //! map that provides access information on service level
   std::map<uint8_t, std::shared_ptr<ServiceAccessInfo>> mServiceRep;

   //! map that provides access information on subfunction level / [subFunctionKey][sessionId]
   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> mSubFuncRep;

   //! holds the value of manufacturer validation check
   bool mPermissionCheckManufacturerValue { false };

   //! holds the value of supplier validation check
   bool mPermissionCheckSupplierValue { false };
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_ENGINE_SERVER_CONFIGURATION_H_INCLUDED
