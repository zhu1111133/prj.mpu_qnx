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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ENGINE_UDS__
#define __INCLUDED_DIA_ENGINE_UDS__

#include <dia_core.h>

#include <dia_EngineServer.h>
#include <dia_Event.h>

namespace dia {

namespace engine {

class EngineUds
   : public EngineServer
{
public:
   EngineUds() = default;

   EngineUds( const char* name, EngineServerConfiguration& config );

   ~EngineUds() override;

   tDiaResult postEvent( ukernel::Event* pEvent ) override;
};

} // namespace engine

} // namespace dia

#endif // __INCLUDED_DIA_ENGINE_UDS__
