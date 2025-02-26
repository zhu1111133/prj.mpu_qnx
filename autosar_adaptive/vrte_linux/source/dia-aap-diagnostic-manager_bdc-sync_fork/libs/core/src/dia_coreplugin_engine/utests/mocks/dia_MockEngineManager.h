/*!
 * \file
 *
 * \brief      Mock for Engine Manager Class
 *
 * \details    Mock for Engine Manager Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKENGINEMANAGER_H_
#define DIA_MOCKENGINEMANAGER_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_EngineManager.h>

namespace dia {

namespace engine {

class Engine;

class MockEngineManager
   : public EngineManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockEngineManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;

public:
   MockEngineManager( void )
   {
   }

   ~MockEngineManager() override
   {
   }

   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( shutdown, tDiaResult() );
   MOCK_METHOD2( addEngine, tDiaResult( UID id, Engine & engine ) );
   MOCK_METHOD2( queryEngine, tDiaResult( UID id, Engine * *engine ) );
   MOCK_METHOD2( queryEngineServer, tDiaResult( UID id, EngineServer * *engine ) );
   MOCK_METHOD2( queryEngineUdsServer, tDiaResult( UID id, EngineUds * *engine ) );
   MOCK_METHOD1( postEvent, tDiaResult( std::shared_ptr<ukernel::Event> ) );

   tDiaResult initiateThreadShutdown() override
   {
      DIA_TR_SCOPE();

      return EngineManager::initiateThreadShutdown();
   }

   tDiaResult mock_createMessageQueue()
   {
      if( nullptr == mpMsgQueue )
      {
         DIA_TR_INF( "CREATING MESSAGE QUEUE this=%p", this );
         mpMsgQueue = std::make_unique<ukernel::Queue<std::shared_ptr<ukernel::Event>>>( mQueueName, mQUEUE_SIZE );

         if( ( nullptr == mpMsgQueue ) || ( mpMsgQueue->open() != DIA_SUCCESS ) )
         {
            DIA_TR_WRN( "message queue could not be created or opened. Return DIA_FAILED" );

            return DIA_FAILED;
         }
      }
      else
      {
         DIA_TR_ERR( "MESSAGE QUEUE already exist. this=0x%p", this );
      }

      return DIA_SUCCESS;
   }

   //! only for test purposes to generate the illegal situation that a nullptr event is located in Queue
   void mock_postNullptrEvent()
   {
      std::shared_ptr<ukernel::Event> event { nullptr };

      mpMsgQueue->addElement( event );
   }

   uint32_t getMessageQueueMaxSize()
   {
      return mQUEUE_SIZE;
   }
};

EngineManager* UTgetInstanceOfEngineManager();
void UTreleaseInstanceOfEngineManager();

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKENGINEMANAGER_H_ */
