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
#ifndef __INCLUDED_DIA_ENGINE_MANAGER__
#define __INCLUDED_DIA_ENGINE_MANAGER__

#include <dia_Engine.h>
#include <dia_EngineServer.h>
#include <dia_EngineDefs.h>

#include "gmock/gmock.h"

using testing::_;

namespace dia {
namespace engine {

class EngineManager
{
public:
   static EngineManager* getInstance()
   {
      if( nullptr == mpInstance )
      {
         mpInstance = new EngineManager();
      }

      return mpInstance;
   }

   virtual tDiaResult addEngine(Engine&) { return dia::DIA_SUCCESS; }
   virtual tDiaResult removeEngine(Engine&) { return dia::DIA_SUCCESS; }

   MOCK_METHOD2( queryEngineServer, tDiaResult (UID uid, EngineServer** engineServer) );
   MOCK_CONST_METHOD0( getEngines, const std::map<UID,Engine*>& () );

   virtual ~EngineManager () {}

   static EngineManager* mpInstance;
   static bool isReturnNullPtrForGetInstance;
};

EngineManager* getInstanceOfEngineManager();

} // namespace engine
} // namespace dia
#endif /* __INCLUDED_DIA_ENGINE_MANAGER__ */
