/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_ENGINE_SERVER__
#define __INCLUDED_DIA_ENGINE_SERVER__


#include <dia_ServiceHandler.h>
#include <gmock/gmock.h>
namespace dia {
namespace engine {


class EngineServer
{
public:

   MOCK_METHOD1( bAddServiceHandler, tDiaResult (ServiceHandler*) );
   virtual ~EngineServer () {}

   tDiaResult returnbAddServiceHandler;
};

} // namespace engine
} // namespace dia

#endif
