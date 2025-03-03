//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINEMANAGER_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINEMANAGER_H_INCLUDED

#include <dia_Engine.h>
#include <dia_EngineServer.h>
#include <dia_EngineDefs.h>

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

   static void deleteInstance()
   {
      if( mpInstance != nullptr )
      {
         delete mpInstance;
         mpInstance = nullptr;
      }
   }

   virtual tDiaResult addEngine( Engine& )
   {
      return dia::DIA_SUCCESS;
   }

   virtual tDiaResult removeEngine( Engine& )
   {
      return dia::DIA_SUCCESS;
   }

   MOCK_METHOD( tDiaResult, queryEngineServer, ( UID uid, EngineServer * *engineServer ) );
   virtual ~EngineManager()
   {
   }

   static EngineManager* mpInstance;
   static bool           isReturnNullPtrForGetInstance;
};

EngineManager* getInstanceOfEngineManager();
void releaseInstanceOfEngineManager();

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINEMANAGER_H_INCLUDED
