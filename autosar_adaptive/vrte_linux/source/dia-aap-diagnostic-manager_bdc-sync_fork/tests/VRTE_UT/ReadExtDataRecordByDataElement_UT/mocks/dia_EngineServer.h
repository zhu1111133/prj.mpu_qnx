/*!
 * \file    dia_EngineServer.h
 *
 * \class   EngineServer
 *
 * \brief      Mock for EngineServer Class header
 *
 * \ingroup  mock
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_MOCK_DIA_ENGINE_SERVER__
#define __INCLUDED_MOCK_DIA_ENGINE_SERVER__

#include <dia_ServiceHandler.h>
#include <gmock/gmock.h>

namespace dia {

namespace engine {

class EngineServer
{
public:
   MOCK_METHOD1( bAddServiceHandler, tDiaResult( ServiceHandler* ) );
   virtual ~EngineServer()
   {
   }
};

} // namespace engine

} // namespace dia

#endif
