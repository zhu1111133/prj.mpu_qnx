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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_SessionInfo.h>
#include <dia_defsUds.h>
#include <dia_EngineServer.h>
#include <dia_EngineServerConfiguration.h>

// C++ standard library headers

namespace dia {

namespace engine {

void SessionInfo::trace()
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "curSessionId=%d <-- prevSessionId=%d", m_curSessionId, m_prevSessionId );

   if( m_serviceAccessInfoForCurSession )
   {
      DIA_TR_INF( "AccessInfo for current session:" );
      m_serviceAccessInfoForCurSession->showMemberValues();
   }

   if( !m_infoValid )
   {
      DIA_TR_INF( "m_infoValid is false" );

      return;
   }

   DIA_TR_INF( "m_svcSupported              (0x%02X) = %u", m_svcId, m_svcSupported );
   DIA_TR_INF( "m_svcSupportedInCurSession  (id:%u) = %u", m_curSessionId, m_svcSupportedInCurSession );
   DIA_TR_INF( "m_svcSupportedInPrevSession (id:%u) = %u", m_prevSessionId, m_svcSupportedInPrevSession );
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult SessionInfo::set( engine::EngineServer* f_engineServer_p, const uint8_t f_newSessionId, const uint8_t f_oldSessionId )
{
   DIA_TR_SCOPE();

   m_infoValid = false;

   m_curSessionId  = f_newSessionId;
   m_prevSessionId = f_oldSessionId;

   if( DIA_SUCCESS != determineAccessInfo( f_engineServer_p ) )
   {
      DIA_TR_ERR( "Determine access info failed." );

      return DIA_FAILED;
   }

   m_infoValid = true;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult SessionInfo::determineAccessInfo( engine::EngineServer* f_engineServer_p )
{
   DIA_TR_SCOPE();

   std::shared_ptr<engine::ServiceAccessInfo> serviceAccessInfoForPrevSession { nullptr };

   if( ( DIA_SUCCESS != determineAccessInfo( f_engineServer_p, m_prevSessionId, serviceAccessInfoForPrevSession, m_svcSupportedInPrevSession ) ) ||
       ( DIA_SUCCESS != determineAccessInfo( f_engineServer_p, m_curSessionId, m_serviceAccessInfoForCurSession, m_svcSupportedInCurSession ) ) )
   {
      DIA_TR_ERR( "determineAccessInfo returned error" );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult SessionInfo::determineAccessInfo( engine::EngineServer* f_engineServer_p, uint8_t const f_sessionId, std::shared_ptr<engine::ServiceAccessInfo>& f_dest_sp, bool& f_svcSupportedInSession )
{
   DIA_TR_SCOPE();

   if( nullptr == f_engineServer_p )
   {
      DIA_TR_ERR( "f_engineServer_p is nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult errorCode { DIA_FAILED };

   f_dest_sp = f_engineServer_p->getServerConfiguration().getServiceConfiguration( m_svcId, f_sessionId, errorCode );

   return handleErrorCode( errorCode, f_sessionId, f_svcSupportedInSession );
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult SessionInfo::handleErrorCode( tDiaResult const f_errorCode, uint8_t const f_sessionId, bool& f_svcSupportedInSession )
{
   DIA_TR_SCOPE();

   tDiaResult retVal { DIA_SUCCESS };

   switch( f_errorCode )
   {
      case DIA_SUCCESS:
         m_svcSupported          = true;
         f_svcSupportedInSession = true;
         break;

      case DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION:
         DIA_TR_INF( "Service 0x%02X is not supported by session %u.", m_svcId, f_sessionId );
         m_svcSupported          = true;
         f_svcSupportedInSession = false;
         break;

      case DIA_E_ACCESS_SERVICE_NOT_SUPPORTED:
         DIA_TR_INF( "Service 0x%02X is not supported at all.", m_svcId );
         m_svcSupported          = false;
         f_svcSupportedInSession = false;
         break;

      default:
         DIA_TR_ERR( "internal error" );
         retVal = DIA_FAILED;
         break;
   }

   return retVal;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool SessionInfo::getSecurityAccessConfigured() const
{
   bool isConfigured { false };

   if( nullptr != m_serviceAccessInfoForCurSession )
   {
      for( auto secLevel : m_serviceAccessInfoForCurSession->getSecurityLevels() )
      {
         if( ( 0U != secLevel ) &&
             ( security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE != secLevel ) )
         {
            DIA_TR_INF( "found configured SecLevelId %lu", secLevel );
            isConfigured = true;
            break;
         }
      }
   }

   return isConfigured;
}

} // namespace engine

} // namespace dia
