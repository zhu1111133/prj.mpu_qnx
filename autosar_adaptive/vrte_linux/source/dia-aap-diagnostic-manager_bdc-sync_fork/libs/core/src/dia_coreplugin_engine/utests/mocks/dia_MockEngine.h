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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ENGINE_DIA_MOCK_ENGINE_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_MOCK_ENGINE_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_Engine.h>
#include <dia_EngineBody.h>
#include "dia_MockEngineConfiguration.h"

namespace dia {

namespace engine {

class MockEngine
   : public Engine
{
public:
   MockEngine()
      : Engine( "TEST", m_EngineConfiguration )
   {
   };

   MOCK_METHOD0( getName, const char* ( ) );
   MOCK_METHOD0( getUID, UID() );
   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( shutdown, tDiaResult() );
   MOCK_METHOD0( isServer, bool() );
   MOCK_METHOD0( isClient, bool() );


   MOCK_METHOD1( setBody, void ( EngineBody & body ) );

   MOCK_METHOD0( getConfiguration, const EngineConfiguration& ( ) );
   MOCK_METHOD0( isSetupDone, bool() );


   dia_MockEngineConfiguration m_EngineConfiguration;
};

} // namespace engine

} // namespace dia
#endif // DIA_COREPLUGIN_ENGINE_DIA_MOCK_ENGINE_H_INCLUDED
