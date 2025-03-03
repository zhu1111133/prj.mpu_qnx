/*!
 * \file
 *
 * \brief      Mock for Session class
 *
 * \details    Mock for Session class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKSESSION_H_
#define DIA_MOCKSESSION_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_Session.h>

namespace dia {

namespace engine {

class dia_MockSession
   : public Session
{
public:
   dia_MockSession( uint8_t sessionID, EngineServer& engine, const SessionTimingParameter& sessionTimingParameter )
      : Session( sessionID, engine, sessionTimingParameter )
   {
   }

   // deprecated
   dia_MockSession( uint8_t sessionID, EngineServer& engine )
      : Session( sessionID, engine )
   {
   }

   ~dia_MockSession() override
   {
   }

   MOCK_METHOD0( onEnterSession, tDiaResult() );
   MOCK_METHOD0( onLeaveSession, tDiaResult() );
   MOCK_METHOD1( getResponseParameters, tDiaResult( std::vector<uint8_t>& ) );
   MOCK_METHOD0( getID, uint8_t( void ) );

protected:
   //! deprecated class constructor
   dia_MockSession( void )
   {
   }
};

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKSESSION_H_ */
