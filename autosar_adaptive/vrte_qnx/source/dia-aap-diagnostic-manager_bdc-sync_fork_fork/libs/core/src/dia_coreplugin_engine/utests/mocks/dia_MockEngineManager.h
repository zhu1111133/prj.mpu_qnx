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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_MOCKENGINEMANAGER_H_
#define DIA_MOCKENGINEMANAGER_H_

#include "gmock/gmock.h"                    // Brings in Google Mock.
#include <dia_EngineManager.h>
#include <utests/mocks/dia_SingletonMock.h> // from ukernel

namespace dia {

namespace engine {

class Engine;

class MockEngineManager
   : public EngineManager,
     public ukernel::SingletonMockUTGetter<EngineManager, MockEngineManager>
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockEngineManager );

public:
   MockEngineManager( void )
   {
   }

   ~MockEngineManager() override
   {
   }

   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( shutdown, tDiaResult() );
   MOCK_METHOD2( queryEngine, tDiaResult( UID id, Engine * *engine ) );
   MOCK_METHOD2( queryEngineServer, tDiaResult( UID id, EngineServer * *engine ) );
   MOCK_METHOD2( queryEngineUdsServer, tDiaResult( UID id, EngineUds * *engine ) );
   MOCK_METHOD1( postEvent, tDiaResult( std::shared_ptr<ukernel::Event> ) );
   MOCK_METHOD2( postEvent, tDiaResult( uint16_t, std::shared_ptr<ukernel::Event> ) );

   tDiaResult initiateThreadShutdown() override
   {
      DIA_TR_SCOPE();

      return EngineManager::initiateThreadShutdown();
   }

   tDiaResult mock_createMessageQueue()
   {
      if( nullptr == m_msgQueue_up )
      {
         DIA_TR_INF( "CREATING MESSAGE QUEUE this=%p", this );
         m_msgQueue_up = std::make_unique<ukernel::Queue<std::pair<uint16_t, std::shared_ptr<ukernel::Event>>>>( mQueueName, mQUEUE_SIZE );

         if( m_msgQueue_up->open() != DIA_SUCCESS )
         {
            DIA_TR_WRN( "message queue could not be opened. Return DIA_FAILED" );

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
      auto                            element = std::make_pair( static_cast<uint16_t>( 0U ), event );

      m_msgQueue_up->addElement( element );
   }

   uint32_t getMessageQueueMaxSize()
   {
      return mQUEUE_SIZE;
   }
};

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKENGINEMANAGER_H_ */
