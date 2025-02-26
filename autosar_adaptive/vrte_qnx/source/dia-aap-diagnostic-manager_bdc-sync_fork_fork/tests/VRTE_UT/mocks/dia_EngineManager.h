/// @file
/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef __INCLUDED_MOCK_DIA_ENGINE_MANAGER__
#define __INCLUDED_MOCK_DIA_ENGINE_MANAGER__

#include <dia_EngineServer.h>
#include <dia_EngineDefs.h>
#include <dia_core.h>
#include <dia_Event.h>
#include <udd_IDriver.h>

#include <gmock/gmock.h>

namespace dia {

namespace engine {

class EngineUds;
class EngineManager
{
public:
   static EngineManager* getInstance();
   static void deleteInstance();

   //ctor
   EngineManager()
   {
   }

   virtual ~EngineManager()
   {
   }

   MOCK_METHOD2( queryEngineServer, tDiaResult( UID uid, EngineServer** engineServer ) );
   MOCK_METHOD2( queryEngineUdsServer, tDiaResult( UID uid, EngineUds** engineUds ) );

   static EngineManager* mpInstance;
};

EngineManager* getInstanceOfEngineManager();
void releaseInstanceOfEngineManager();

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_MOCK_DIA_ENGINE_MANAGER__ */
