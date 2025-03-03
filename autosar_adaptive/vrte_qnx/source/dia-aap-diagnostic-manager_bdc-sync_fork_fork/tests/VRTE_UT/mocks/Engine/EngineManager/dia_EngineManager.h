//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef __INCLUDED_DIA_ENGINE_MANAGER__
#define __INCLUDED_DIA_ENGINE_MANAGER__

#include <dia_EngineDefs.h>
#include <dia_EngineServer.h>
#include <dia_EngineUds.h>

#include <gmock/gmock.h>

namespace dia {

namespace engine {

class EngineManager
{
public:
   static EngineManager* getInstance()
   {
      if( mpInstance == nullptr )
      {
         mpInstance = new EngineManager();
      }

      return mpInstance;
   }

   MOCK_METHOD( tDiaResult, queryEngineServer, ( UID uid, EngineServer * *engineServer ) );
   MOCK_METHOD( tDiaResult, queryEngineUdsServer, ( UID uid, EngineUds * *engineUds ) );

   virtual ~EngineManager()
   {
   }

   static EngineManager* mpInstance;
};

EngineManager* getInstanceOfEngineManager();

} // namespace engine

} // namespace dia
#endif // include protection
