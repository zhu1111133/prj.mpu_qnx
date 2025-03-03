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
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include "dia_defsUds.h"
#include "dia_ServiceAccessInfo.h"
#include <dia_security.h>
#include <dia_SecurityLevel.h>

// 3rd library headers

// C++ standard library headers
#include <vector>
#include <algorithm>


namespace dia {

namespace engine {

//-----------------------------------------------------------------------------

ServiceAccessInfo::ServiceAccessInfo()
{
}

//-----------------------------------------------------------------------------

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_sid, uint8_t const f_didLen, std::vector<uint8_t> const& f_sessions,
                                      std::vector<UID> const& f_secLevels,
                                      uint32_t const f_minBytes, uint32_t const f_maxBytes )
   : m_sid( f_sid ),
     m_didLen( f_didLen ),
     m_sessionRep( f_sessions ),
     m_secLevelRep( f_secLevels ),
     m_bytesLengthMap( { { 0U, std::make_pair( f_minBytes, f_maxBytes ) } } )
{
   showMemberValues();
}

//-----------------------------------------------------------------------------

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_sid, uint8_t const f_didLen, std::vector<uint8_t> const& f_sessions,
                                      std::vector<UID> const& f_secLevels,
                                      std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesLengthMap )
   : m_sid( f_sid ),
     m_didLen( f_didLen ),
     m_sessionRep( f_sessions ),
     m_secLevelRep( f_secLevels ),
     m_bytesLengthMap( f_bytesLengthMap )
{
   showMemberValues();
}

//-----------------------------------------------------------------------------

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_sid, uint8_t const f_didLen, std::vector<uint8_t>&& f_sessions,
                                      std::vector<UID>&& f_secLevels,
                                      uint32_t const f_minBytes, uint32_t const f_maxBytes )
   :  m_sid( f_sid ),
      m_didLen( f_didLen ),
      m_sessionRep( std::move( f_sessions ) ),
      m_secLevelRep( std::move( f_secLevels ) ),
      m_bytesLengthMap( { { 0U, std::make_pair( f_minBytes, f_maxBytes ) } } )
{
   showMemberValues();
}

//-----------------------------------------------------------------------------

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_sid, uint8_t const f_didLen, std::vector<uint8_t>&& f_sessions,
                                      std::vector<UID>&& f_secLevels,
                                      std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesLengthMap )
   :  m_sid( f_sid ),
      m_didLen( f_didLen ),
      m_sessionRep( std::move( f_sessions ) ),
      m_secLevelRep( std::move( f_secLevels ) ),
      m_bytesLengthMap( f_bytesLengthMap )
{
   showMemberValues();
}

//-----------------------------------------------------------------------------

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_sid, uint16_t const f_did, uint8_t const f_didLen,
                                      uint8_t const f_runLevel, std::vector<uint8_t> const& f_sessions, std::vector<UID> const& f_secLevels,
                                      uint32_t const f_minBytes, uint32_t const f_maxBytes )
   : m_sid( f_sid ),
     m_did( f_did ),
     m_didLen( f_didLen ),
     m_runLevel( f_runLevel ),
     m_sessionRep( f_sessions ),
     m_secLevelRep( f_secLevels ),
     m_bytesLengthMap( { { 0U, std::make_pair( f_minBytes, f_maxBytes ) } } )
{
   showMemberValues();
}

//-----------------------------------------------------------------------------

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_sid, uint16_t const f_did, uint8_t const f_didLen,
                                      uint8_t const f_runLevel, std::vector<uint8_t> const& f_sessions, std::vector<UID> const& f_secLevels,
                                      std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesLengthMap,
                                      std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesRespLengthMap )
   : m_sid( f_sid ),
     m_did( f_did ),
     m_didLen( f_didLen ),
     m_runLevel( f_runLevel ),
     m_sessionRep( f_sessions ),
     m_secLevelRep( f_secLevels ),
     m_bytesLengthMap( f_bytesLengthMap ),
     m_bytesRespLengthMap( f_bytesRespLengthMap )
{
   showMemberValues();
}

//-----------------------------------------------------------------------------

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_sid, uint16_t const f_did, uint8_t const f_didLen,
                                      uint8_t const f_runLevel, std::vector<uint8_t>&& f_sessions, std::vector<UID>&& f_secLevels,
                                      uint32_t const f_minBytes, uint32_t f_maxBytes )
   :  m_sid( f_sid ),
      m_did( f_did ),
      m_didLen( f_didLen ),
      m_runLevel( f_runLevel ),
      m_sessionRep( std::move( f_sessions ) ),
      m_secLevelRep( std::move( f_secLevels ) ),
      m_bytesLengthMap( { { 0U, std::make_pair( f_minBytes, f_maxBytes ) } } )
{
   showMemberValues();
}

//-----------------------------------------------------------------------------

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_sid, uint16_t const f_did, uint8_t const f_didLen,
                                      uint8_t const f_runLevel, std::vector<uint8_t>&& f_sessions, std::vector<UID>&& f_secLevels,
                                      std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_bytesLengthMap )
   :  m_sid( f_sid ),
      m_did( f_did ),
      m_didLen( f_didLen ),
      m_runLevel( f_runLevel ),
      m_sessionRep( std::move( f_sessions ) ),
      m_secLevelRep( std::move( f_secLevels ) ),
      m_bytesLengthMap( f_bytesLengthMap )
{
   showMemberValues();
}

//-----------------------------------------------------------------------------

uint32_t ServiceAccessInfo::getMinBytes( uint16_t const f_idx ) const
{
   uint32_t outMinBytes { 0U };

   auto const it = m_bytesLengthMap.find( f_idx );

   if( it != m_bytesLengthMap.end() )
   {
      outMinBytes = it->second.first;
   }

   DIA_DBG_TR_VRB( "Min Bytes for IDX = %u with value = %u", static_cast<uint32_t>( f_idx ), outMinBytes );

   return outMinBytes;
}

//-----------------------------------------------------------------------------

uint32_t ServiceAccessInfo::getMinRespBytes( uint16_t const f_idx ) const
{
   uint32_t outMinBytes { 0U };

   auto const it = m_bytesRespLengthMap.find( f_idx );

   if( it != m_bytesRespLengthMap.end() )
   {
      outMinBytes = it->second.first;
   }

   DIA_DBG_TR_VRB( "Min Bytes for IDX = %u with value = %u", static_cast<uint32_t>( f_idx ), outMinBytes );

   return outMinBytes;
}

//-----------------------------------------------------------------------------

uint32_t ServiceAccessInfo::getMaxBytes( uint16_t const f_idx ) const
{
   uint32_t outMaxBytes { std::numeric_limits<uint32_t>::max() };

   auto const it = m_bytesLengthMap.find( f_idx );

   if( it != m_bytesLengthMap.end() )
   {
      outMaxBytes = it->second.second;
   }

   DIA_DBG_TR_VRB( "Max Bytes for IDX = %u with value = %u", static_cast<uint32_t>( f_idx ), outMaxBytes );

   return outMaxBytes;
}

//-----------------------------------------------------------------------------

void ServiceAccessInfo::setSessions( std::vector<uint8_t> const& f_allowedSessions )
{
   DIA_TR_SCOPE();

   if( !f_allowedSessions.empty() )
   {
      for( auto const it1 : f_allowedSessions )
      {
         DIA_DBG_TR_INF( "      Setting session 0x%02x", it1 );
         uint8_t const session { it1 };

         if( defsUds::DIA_C_U8_UDS_SESSION_INVALID != session )
         {
            DIA_DBG_TR_INF( "      Session valid" );
            std::vector<uint8_t>::const_iterator const it2 { find( m_sessionRep.begin(), m_sessionRep.end(), session ) };

            if( it2 == m_sessionRep.end() )
            {
               DIA_DBG_TR_INF( "      adding session 0x%02x", session );
               m_sessionRep.push_back( session );
            }
            else
            {
               DIA_DBG_TR_INF( "      not added session 0x%02x. ALREADY EXISTS!", session );
            }
         }
      }
   }
}

//-----------------------------------------------------------------------------

void ServiceAccessInfo::addSession( uint8_t const f_session )
{
   if( 0U != f_session )
   {
      const std::vector<uint8_t>::const_iterator iter { find( m_sessionRep.begin(), m_sessionRep.end(), f_session ) };

      if( iter == m_sessionRep.end() )
      {
         m_sessionRep.push_back( f_session );
      }
   }
}

//-----------------------------------------------------------------------------

bool ServiceAccessInfo::checkSession( uint8_t const f_session ) const
{
   bool retVal { false };

   std::vector<uint8_t>::const_iterator const it { find( m_sessionRep.begin(), m_sessionRep.end(), f_session ) };

   if( it != m_sessionRep.end() )
   {
      retVal = true;
      DIA_DBG_TR_INF( "Session with number 0x%x found.", static_cast<uint32_t>( f_session ) );
   }
   else
   {
      DIA_TR_WRN( "Session with number 0x%x NOT found.", static_cast<uint32_t>( f_session ) );

#if defined( DIA_ENABLE_DBG_TRACE )
      DIA_DBG_TR_INF( "Supported Sessions:" );

      for( auto val : m_sessionRep )
      {
         DIA_DBG_TR_INF( "  0x%x", static_cast<uint32_t>( val ) );
      }
#endif // DIA_ENABLE_DBG_TRACE
   }

   return retVal;
}

//-----------------------------------------------------------------------------

void ServiceAccessInfo::setSecurityLevels( std::vector<UID> const& f_allowedSecurityLevels )
{
   if( !f_allowedSecurityLevels.empty() )
   {
      for( std::vector<UID>::const_iterator it1 { f_allowedSecurityLevels.begin() }; it1 != f_allowedSecurityLevels.end(); ++it1 )
      {
         UID                                    secLevel { ( *it1 ) };
         const std::vector<UID>::const_iterator it2 { std::find( m_secLevelRep.begin(), m_secLevelRep.end(), secLevel ) };

         if( it2 == m_secLevelRep.end() )
         {
            m_secLevelRep.push_back( secLevel );
         }
      }
   }
}

//-----------------------------------------------------------------------------

void ServiceAccessInfo::addSecurityLevel( UID const f_secLevel )
{
   const std::vector<UID>::const_iterator iter { std::find( m_secLevelRep.begin(), m_secLevelRep.end(), f_secLevel ) };

   if( iter == m_secLevelRep.end() )
   {
      m_secLevelRep.push_back( f_secLevel );
   }
}

//-----------------------------------------------------------------------------

bool ServiceAccessInfo::checkSecurityLevels( std::list<std::shared_ptr<security::SecurityLevel>> const& f_activeSecurityLevels ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "NUMBER OF CONFIGURED SECURITY LEVELS: %d", m_secLevelRep.size() );

   for( const auto configLevel: m_secLevelRep )
   {
      DIA_TR_INF( "CONFIGURED LEVEL: 0x%08x", configLevel );
   }

   DIA_TR_INF( "NUMBER OF ACTIVE SECURITY LEVELS: %d", f_activeSecurityLevels.size() );
   auto const configIter = std::find( m_secLevelRep.begin(), m_secLevelRep.end(), security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE );

   if( configIter != m_secLevelRep.end() )
   {
      DIA_TR_INF( "SECURITY ACCESS ALLOWED (DIA_UID_SECURITY_LEVEL_NOT_ACTIVE CONFIGURED) !!" );

      return true;
   }

   // all configured security levels must be matched !!

   bool isActiveLevelFound { false };

   for( const auto configIter : m_secLevelRep )
   {
      if( ( 0U < configIter ) && ( security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE != configIter ) )
      {
         for( const auto& activeLevelIter : f_activeSecurityLevels )
         {
            if( ( activeLevelIter ) && ( ( activeLevelIter )->getUID() == ( configIter ) ) )
            {
               isActiveLevelFound = true;
               break;
            }
         }

         if( isActiveLevelFound )
         {
            break;
         }
      }
   }

//   bool isActiveLevelFound = false;
//
//   for ( configIter = m_secLevelRep.begin(); (isActiveLevelFound == false) && (configIter != m_secLevelRep.end()); ++configIter )
//   {
//      if ( (*configIter) == DIA_UID_SECURITY_LEVEL_NOT_ACTIVE ) continue;
//      // TBC: we assume OR combination of active levels here, thus only one of the active levels need to be configured
//      std::list<dia_SecurityLevel*>::const_iterator activeLevelIter =  f_activeSecurityLevels.begin();
//      for ( ; activeLevelIter !=  f_activeSecurityLevels.end(); ++activeLevelIter )
//      {
//         if ( (*activeLevelIter) && ((*activeLevelIter)->getUID() == (*configIter)))
//         {
//            // the configured security level is active, so we can stop searching at this point
//            isActiveLevelFound = true;
//         }
//      }
//   }

   // bool isSecurityAccessAllowed = ( matchedLevels == static_cast<uint16_t>( m_secLevelRep.size() ) );
   DIA_TR_INF( "SECURITY ACCESS %s !!", ( ( isActiveLevelFound ) ? "ALLOWED" : "DENIED" ) );

   return isActiveLevelFound;

//   if ( !isActiveLevelFound )
//   {
//      DIA_TR_INF("SECURITY ACCESS DENIED !!");
//      return false;
//   }
//
//   DIA_TR_INF("SECURITY ACCESS ALLOWED !!");
//   return true;
}

//-----------------------------------------------------------------------------

void ServiceAccessInfo::showMemberValues() const
{
#if defined( DIA_ENABLE_DBG_TRACE )
   DIA_TR_INF( "SID                %u", m_sid );
   DIA_TR_INF( "DID                %hu", m_did );
   DIA_TR_INF( "DIDLen             %u", m_didLen );
   DIA_TR_INF( "Runlevel           %u", m_runLevel );

   std::string tmpString {};

   for( auto const& val : m_sessionRep )
   {
      tmpString += std::to_string( val ) + " ";
   }
   DIA_TR_INF( "Sessions           %s", tmpString );

   tmpString.clear();

   for( auto const& val : m_secLevelRep )
   {
      tmpString += std::to_string( val ) + " ";
   }
   DIA_TR_INF( "SecLevels          %s", tmpString );

   DIA_TR_INF( "SupportMode        %u", m_supportMode );

   for( auto const& val : m_bytesLengthMap )
   {
      DIA_TR_INF( "BytesLengthMap Key %u", val.first );
      DIA_TR_INF( "BytesLengthMap Min %u", val.second.first );
      DIA_TR_INF( "BytesLengthMap Max %u", val.second.second );
   }
#endif // DIA_ENABLE_DBG_TRACE
}

//-----------------------------------------------------------------------------

bool ServiceAccessInfo::getSecurityAccessConfigured() const
{
   bool isConfigured { false };

   for( auto secLevel : getSecurityLevels() )
   {
      if( ( 0U != secLevel ) &&
          ( security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE != secLevel ) )
      {
         DIA_TR_INF( "found configured SecLevelId %lu", secLevel );
         isConfigured = true;
         break;
      }
   }

   return isConfigured;
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
