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
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_SERVICE_ACCESS_INFO_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_SERVICE_ACCESS_INFO_H_INCLUDED

// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers
#include <vector>
#include <list>
#include <limits>

namespace dia {

namespace security { class SecurityLevel; }

namespace engine {

constexpr uint8_t  DIA_ACCESS_CONTROL_UNKNOWN_LEVEL = 0xFFU;
constexpr uint8_t  DIA_ACCESS_CONTROL_UNKNOWN_SID   = 0xFFU;
constexpr uint16_t DIA_ACCESS_CONTROL_UNKNOWN_DID   = 0xFFFFU;

class ServiceAccessInfo
{
public:
   //! default constructor
   ServiceAccessInfo();

   //! constructor
   //!
   //! \param[in] f_sid       -- service identifier
   //! \param[in] f_didLen    -- subfunction size
   //! \param[in] f_sessions  -- Llist of allowed Sessions
   //! \param[in] f_secLevels -- Llist of allowed security levels
   //! \param[in] f_minBytes  -- minimum length of request
   //! \param[in] f_maxBytes  -- maximum length of request
   ServiceAccessInfo( uint8_t const f_sid, uint8_t const f_didLen, std::vector<uint8_t> const& f_sessions, std::vector<UID> const& f_secLevels, uint32_t const f_minBytes = std::numeric_limits<uint32_t>::min(), uint32_t const f_maxBytes = std::numeric_limits<uint32_t>::max() );

   //! constructor
   //!
   //! \param[in] f_sid             -- service identifier
   //! \param[in] f_didLen          -- subfunction size
   //! \param[in] f_sessions        -- Llist of allowed Sessions
   //! \param[in] f_secLevels       -- Llist of allowed security levels
   //! \param[in] f_bytesLengthMap  -- Map with minimum and maximum length of request
   ServiceAccessInfo( uint8_t const f_sid, uint8_t const f_didLen, std::vector<uint8_t> const& f_sessions, std::vector<UID> const& f_secLevels, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesLengthMap );

   //! constructor
   //!
   //! \param[in] f_sid       -- service identifier
   //! \param[in] f_didLen    -- subfunction size
   //! \param[in] f_sessions  -- Llist of allowed Sessions
   //! \param[in] f_secLevels -- Llist of allowed security levels
   //! \param[in] f_minBytes  -- minimum length of request
   //! \param[in] f_maxBytes  -- maximum length of request
   ServiceAccessInfo( uint8_t const f_sid, uint8_t const f_didLen, std::vector<uint8_t>&& f_sessions, std::vector<UID>&& f_secLevels, uint32_t const f_minBytes = std::numeric_limits<uint32_t>::min(), uint32_t const f_maxBytes = std::numeric_limits<uint32_t>::max() );

   //! constructor
   //!
   //! \param[in] f_sid             -- service identifier
   //! \param[in] f_didLen          -- subfunction size
   //! \param[in] f_sessions        -- Llist of allowed Sessions
   //! \param[in] f_secLevels       -- Llist of allowed security levels
   //! \param[in] f_bytesLengthMap  -- Map with minimum and maximum length of request
   ServiceAccessInfo( uint8_t const f_sid, uint8_t const f_didLen, std::vector<uint8_t>&& f_sessions, std::vector<UID>&& f_secLevels, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesLengthMap );

   //! constructor
   //!
   //! \param[in] f_sid       -- service identifier
   //! \param[in] f_did       -- subfunction identifier
   //! \param[in] f_didLen    -- subfunction size
   //! \param[in] f_runLevel  -- runlevel which will be checked
   //! \param[in] f_sessions  -- Llist of allowed Sessions
   //! \param[in] f_secLevels -- Llist of allowed security levels
   //! \param[in] f_minBytes  -- minimum length of request
   //! \param[in] f_maxBytes  -- maximum length of request
   ServiceAccessInfo( uint8_t const f_sid, uint16_t const f_did, uint8_t const f_didLen, uint8_t const f_runLevel, std::vector<uint8_t> const& f_sessions, std::vector<UID> const& f_secLevels, uint32_t const f_minBytes = std::numeric_limits<uint32_t>::min(), uint32_t const f_maxBytes = std::numeric_limits<uint32_t>::max() );

   //! constructor
   //!
   //! \param[in] f_sid                 -- service identifier
   //! \param[in] f_did                 -- subfunction identifier
   //! \param[in] f_didLen              -- subfunction size
   //! \param[in] f_runLevel            -- runlevel which will be checked
   //! \param[in] f_sessions            -- Llist of allowed Sessions
   //! \param[in] f_secLevels           -- Llist of allowed security levels
   //! \param[in] f_bytesLengthMap      -- Map with minimum and maximum length of request
   //! \param[in] f_bytesRespLengthMap  -- Map with minimum and maximum response length of request
   ServiceAccessInfo( uint8_t const f_sid, uint16_t const f_did, uint8_t const f_didLen, uint8_t const f_runLevel, std::vector<uint8_t> const& f_sessions, std::vector<UID> const& f_secLevels, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesLengthMap, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesRespLengthMap );

   //! constructor
   //!
   //! \param[in] f_sid       -- service identifier
   //! \param[in] f_did       -- subfunction identifier
   //! \param[in] f_didLen    -- subfunction size
   //! \param[in] f_runLevel  -- runlevel which will be checked
   //! \param[in] f_sessions  -- Llist of allowed Sessions
   //! \param[in] f_secLevels -- Llist of allowed security levels
   //! \param[in] f_minBytes  -- minimum length of request
   //! \param[in] f_maxBytes  -- maximum length of request
   ServiceAccessInfo( uint8_t const f_sid, uint16_t const f_did, uint8_t const f_didLen, uint8_t const f_runLevel, std::vector<uint8_t>&& f_sessions, std::vector<UID>&& f_secLevels, uint32_t const f_minBytes = std::numeric_limits<uint32_t>::min(), uint32_t const f_maxBytes = std::numeric_limits<uint32_t>::max() );

   //! constructor
   //!
   //! \param[in] f_sid             -- service identifier
   //! \param[in] f_did             -- subfunction identifier
   //! \param[in] f_didLen          -- subfunction size
   //! \param[in] f_runLevel        -- runlevel which will be checked
   //! \param[in] f_sessions        -- Llist of allowed Sessions
   //! \param[in] f_secLevels       -- Llist of allowed security levels
   //! \param[in] f_bytesLengthMap  -- Map with minimum and maximum length of request
   ServiceAccessInfo( uint8_t const f_sid, uint16_t const f_did, uint8_t const f_didLen, uint8_t const f_runLevel, std::vector<uint8_t>&& f_sessions, std::vector<UID>&& f_secLevels, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesLengthMap );

   //! class destructor
   virtual ~ServiceAccessInfo()
   {
   }

   //! set service identifier
   //!
   //! \param[in] f_sid -- new service identifier
   void setServiceID( uint8_t const f_sid )
   {
      m_sid = f_sid;
   }

   //! retrieve service identifier
   //!
   //! \return service identifier
   uint8_t getServiceID() const
   {
      return m_sid;
   }

   //! set subfunction identifier
   //!
   //! \param[in] f_did -- new subfunction identifier
   void setSubFunctionID( uint16_t const f_did )
   {
      m_did = f_did;
   }

   //! retrieve subfunction identifier
   //!
   //! \return subfunction identifier
   uint16_t getSubFunctionID() const
   {
      return m_did;
   }

   //! set the subfunction size
   //!
   //! \param[in] f_didLen -- subfunction size
   void setSubDIDSize( uint8_t const f_didLen )
   {
      m_didLen = f_didLen;
   }

   //! retrieve the size of the subfunction in Bytes
   //!
   //! \return size of subfunction in bytes
   virtual uint8_t getSubDIDSize() const
   {
      return m_didLen;
   }

   //! assign the runlevel that specifies when the service can be processed
   //!
   //! \param[in] f_runLevel -- new runlevel
   void setRunLevel( uint8_t const f_runLevel )
   {
      m_runLevel = f_runLevel;
   }

   //! retrieve the runlevel that specifies when the service can be processed
   //!
   //! \return runlevel
   uint8_t getRunLevel() const
   {
      return m_runLevel;
   }

   //! check if the runlevel is supported in the given run level
   //!
   //! \param[in] f_runLevel -- runlevel which will be checked
   bool checkRunLevel( uint8_t const f_runLevel ) const
   {
      return( f_runLevel >= m_runLevel );
   }

   //! assign the support mode
   //!
   //! \param[in] f_mode -- new supported mode
   void setSupportMode( uint8_t const f_mode )
   {
      m_supportMode = f_mode;
   }

   //! retrieve the support mode
   //!
   //! \return supported mode
   uint8_t getSupportMode() const
   {
      return m_supportMode;
   }

   //! assign the list of allowed sessions
   //!
   //! \param[in] f_allowedSessions -- new list of allowed sessions
   void setSessions( std::vector<uint8_t> const& f_allowedSessions );

   //! add the given session id (only added if valid)
   //!
   //! \param[in] f_session -- new session which will be added if valid
   void addSession( uint8_t const f_session );

   //! retrieve the list of allowed sessions
   //!
   //! \return list of allowed sessions
   std::vector<uint8_t> const& getSessions() const
   {
      return m_sessionRep;
   }

   //! assign the list of allowed security levels
   //!
   //! \param[in] f_allowedSecurityLevels -- new list of allowed security levels
   void setSecurityLevels( std::vector<UID> const& f_allowedSecurityLevels );

   //! add the given security level (only added if valid)
   //!
   //! \param[in] f_secLevel -- new security level which will be added if valid
   void addSecurityLevel( UID const f_secLevel );

   //! retrieve the list of allowed security levels
   //!
   //! \return list of security levels
   const std::vector<UID>& getSecurityLevels() const
   {
      return m_secLevelRep;
   }

   //! Get minimum length of request defined by f_idx.
   //!
   //! \param[in] f_idx -- id used for lookup (default == 0U)
   //!
   //! \return minimum number of bytes per request
   virtual uint32_t getMinBytes( uint16_t const f_idx = 0U ) const;

   //! Get minimum response length of request defined by f_idx.
   //!
   //! \param[in] f_idx -- id used for lookup (default == 0U)
   //!
   //! \return minimum response number of bytes per request
   uint32_t getMinRespBytes( uint16_t const f_idx = 0U ) const;

   //! Assign minimum length of request
   //!
   //! \param[in] f_minBytes -- minimum length of request
   //! \param[in] f_idx -- id used for lookup (default == 0U)
   void setMinBytes( uint32_t f_minBytes, uint16_t const f_idx = 0U )
   {
      m_bytesLengthMap[f_idx].first = f_minBytes;
   }

   //! Get maximum length of request defined by f_idx.
   //!
   //! \param[in] f_idx -- id used for lookup (default == 0U)
   //!
   //! \return maximum number of bytes per request
   virtual uint32_t getMaxBytes( uint16_t const f_idx = 0U ) const;

   //! assign maximum length of request
   //!
   //! \param[in] f_maxBytes -- maximum length of request
   //! \param[in] f_idx -- id used for lookup (default == 0U)
   void setMaxBytes( uint32_t const f_maxBytes, uint16_t const f_idx = 0U )
   {
      m_bytesLengthMap[f_idx].second = f_maxBytes;
   }

   virtual bool supportsSubfunction( uint16_t const key ) const
   {
      return( m_bytesLengthMap.end() != m_bytesLengthMap.find( key ) );
   }

   //! check if the service is supported in the given session
   //!
   //! \param[in] f_session -- Session which will be checked
   //!
   //! \return true if service is supported in given session, otherwise false.
   virtual bool checkSession( uint8_t const f_session ) const;

   //! check if the service is supported for the given security levels
   //!
   //! \return true if service is supported in ALL given security levels, otherwise false.
   bool checkSecurityLevels( std::list<std::shared_ptr<security::SecurityLevel>> const& f_activeSecurityLevels ) const;

   //! trace dump of the member values
   void showMemberValues() const;

   //! return true, if at least one security level is configured
   virtual bool getSecurityAccessConfigured() const;

private:
   uint8_t                                           m_sid { DIA_ACCESS_CONTROL_UNKNOWN_SID };         //!< service identifier
   uint16_t                                          m_did { DIA_ACCESS_CONTROL_UNKNOWN_DID };         //!< service data identifier (subfunction)
   uint8_t                                           m_didLen { 0U };                                  //!< number of bytes used for the DID
   uint8_t                                           m_runLevel { DIA_ACCESS_CONTROL_UNKNOWN_LEVEL };  //!< runlevel that has to be reached before the service can be executed
   std::vector<uint8_t>                              m_sessionRep;                                     //!< repository of supported sessions
   std::vector<UID>                                  m_secLevelRep;                                    //!< repository of supported security level
   uint8_t                                           m_supportMode { DIA_C_U8_UDS_SERVICE_SUPPORTED }; //!<
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> m_bytesLengthMap;                                 //!< Length map with <idx, (min, max)>
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> m_bytesRespLengthMap;                             //!< Response Length map with <idx, (min, max)>
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_SERVICE_ACCESS_INFO_H_INCLUDED
