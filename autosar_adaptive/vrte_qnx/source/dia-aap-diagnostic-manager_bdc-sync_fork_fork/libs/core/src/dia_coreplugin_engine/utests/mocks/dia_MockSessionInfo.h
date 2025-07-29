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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ENGINE_UTESTS_MOCKS_DIA_MOCK_SESSION_INFO_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_UTESTS_MOCKS_DIA_MOCK_SESSION_INFO_H_INCLUDED

#include <dia_SessionInfo.h>

namespace dia {

namespace engine {

class MockSessionInfo
   : public SessionInfo
{
public:
   MockSessionInfo( uint8_t const f_svcId )
      : SessionInfo( f_svcId )
   {
   }

   ~MockSessionInfo()
   {
   }

   MOCK_METHOD( tDiaResult, set, ( engine::EngineServer * f_engineServer_p, const uint8_t f_newSessionId, const uint8_t f_oldSessionId ) );
   MOCK_METHOD( uint8_t, getCurSessionId, ( ), ( const ) );
   MOCK_METHOD( uint8_t, getPrevSessionId, ( ), ( const ) );
   MOCK_METHOD( bool, getSvcSupported, ( ), ( const ) );
   MOCK_METHOD( bool, getSvcSupportedInCurSession, ( ), ( const ) );
   MOCK_METHOD( bool, getSvcSupportedInPrevSession, ( ), ( const ) );
   MOCK_METHOD( bool, getInfoValid, ( ), ( const ) );
   MOCK_METHOD( bool, getSecurityAccessConfigured, ( ), ( const ) );
};

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_UTESTS_MOCKS_DIA_MOCK_SESSION_INFO_H_INCLUDED
