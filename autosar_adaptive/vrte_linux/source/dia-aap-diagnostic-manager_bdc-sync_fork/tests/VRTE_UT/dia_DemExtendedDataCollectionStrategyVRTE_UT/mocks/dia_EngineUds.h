/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup tests/VRTE_UT
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ENGINE_UDS__
#define __INCLUDED_DIA_ENGINE_UDS__

#include <dia_core.h>

#include <dia_EngineServer.h>
#include <dia_EngineServerConfiguration.h>
#include <dia_Event.h>
#include <dia_DiagSession.h>

namespace dia {

namespace engine {

class EngineUds
   : public EngineServer
{
public:
   EngineUds() = default;

   EngineUds( const char* name, EngineServerConfiguration& config );

   virtual ~EngineUds()
   {
   }

   MOCK_CONST_METHOD1( vEmit, void (ukernel::Event * pEvent) );
};

} // namespace engine

} // namespace dia

#endif // __INCLUDED_DIA_ENGINE_UDS__
