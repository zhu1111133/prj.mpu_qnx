/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_ENGINE_SERVER__
#define __INCLUDED_DIA_ENGINE_SERVER__

#include <dia_Engine.h>
#include <dia_EngineServerConfiguration.h>
#include <dia_ServiceHandler.h>
#include <dia_Event.h>

namespace dia {

namespace engine {

class EngineServer
   : public Engine
{
public:
   EngineServer() = default;

   EngineServer( const char* name, EngineServerConfiguration& config )
      : Engine( name, config )
   {
   }

   virtual tDiaResult bAddServiceHandler( ServiceHandler* )
   {
      return dia::DIA_SUCCESS;
   }

   virtual tDiaResult bAddServiceHandler( ServiceHandler*, uint16_t, tArgsType* )
   {
      return dia::DIA_SUCCESS;
   }

   virtual tDiaResult bAddServiceHandler( ServiceHandler*, uint16_t, const uint8_t* )
   {
      return dia::DIA_SUCCESS;
   }

   virtual tDiaResult bAddServiceHandler( ServiceHandler*, uint16_t, const uint8_t*, uint16_t, tArgsType* )
   {
      return dia::DIA_SUCCESS;
   }

   virtual tDiaResult postEvent( ukernel::Event* pEvent ) = 0;

   virtual ~EngineServer()
   {
   }
};

} // namespace engine

} // namespace dia

#endif
