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
#ifndef DIA_COREPLUGIN_ENGINE_DIA_SESSION_INFO_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_SESSION_INFO_H_INCLUDED

// project headers
#include <dia_EngineServer.h>
#include <dia_ServiceAccessInfo.h>
#include <dia_security.h>

// C++ standard library headers

namespace dia {

namespace engine {

class SessionInfo
{
public:
   SessionInfo( uint8_t const f_svcId )
      : m_svcId( f_svcId )
   {
   }

   virtual ~SessionInfo() = default;

   //! Set session info
   virtual tDiaResult set( engine::EngineServer* f_engineServer_p, const uint8_t f_newSessionId, const uint8_t f_oldSessionId );

   //! Provide current session Id
   virtual uint8_t getCurSessionId() const
   {
      return m_curSessionId;
   }

   //! Provide previous session Id
   virtual uint8_t getPrevSessionId() const
   {
      return m_prevSessionId;
   }

   //! Provide information if the service with m_svcId is supported in principle
   virtual bool getSvcSupported() const
   {
      return m_svcSupported;
   }

   //! Provide information if the service with m_svcId is supported in the current session
   virtual bool getSvcSupportedInCurSession() const
   {
      return m_svcSupportedInCurSession;
   }

   //! Provide information if the service with m_svcId was supported in the previous session
   virtual bool getSvcSupportedInPrevSession() const
   {
      return m_svcSupportedInPrevSession;
   }

   //! Provide information whether all the other requestable data is valid or not
   virtual bool getInfoValid() const
   {
      return m_infoValid;
   }

   //! Provide information if security access permission is configured for the current session
   virtual bool getSecurityAccessConfigured() const;

   //! Trace the internal data
   void trace();

protected:
   uint8_t const m_svcId;

   tDiaResult determineAccessInfo( engine::EngineServer* f_engineServer_p );
   tDiaResult determineAccessInfo( engine::EngineServer* f_engineServer_p, uint8_t const f_sessionId, std::shared_ptr<engine::ServiceAccessInfo>& f_dest_sp, bool& f_svcSupportedInSession );

   tDiaResult handleErrorCode( tDiaResult const f_errorCode, uint8_t const f_sessionId, bool& f_svcSupportedInSession );

   uint8_t m_curSessionId { 0U };
   uint8_t m_prevSessionId { 0U };

   std::shared_ptr<engine::ServiceAccessInfo> m_serviceAccessInfoForCurSession { nullptr };

   bool m_infoValid { false };
   bool m_svcSupported { false };
   bool m_svcSupportedInCurSession { false };
   bool m_svcSupportedInPrevSession { false };
};

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_DIA_SESSION_INFO_H_INCLUDED
