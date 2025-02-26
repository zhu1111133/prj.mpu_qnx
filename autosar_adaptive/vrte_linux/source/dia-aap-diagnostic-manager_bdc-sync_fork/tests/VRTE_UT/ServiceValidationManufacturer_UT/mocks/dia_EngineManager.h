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

#ifndef __INCLUDED_DIA_ENGINE_MANAGER__
#define __INCLUDED_DIA_ENGINE_MANAGER__

#include <dia_EngineServer.h>
#include <dia_EngineDefs.h>
#include <gmock/gmock.h>

namespace dia {

namespace engine {

class EngineUds;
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

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_ENGINE_MANAGER__ */
