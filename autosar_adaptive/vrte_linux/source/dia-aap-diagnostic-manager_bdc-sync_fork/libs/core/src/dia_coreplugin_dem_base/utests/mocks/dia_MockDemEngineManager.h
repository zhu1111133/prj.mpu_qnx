/*!
 * \file
 *
 * \brief      Mock for DemEngine Manager Class
 *
 * \details    Mock for DemEngine Manager Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKDEMENGINEMANAGER_H_
#define DIA_MOCKDEMENGINEMANAGER_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_DemEngineManager.h>

namespace dia {

namespace dem {

class DemEngine;

class MockDemEngineManager
   : public DemEngineManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockDemEngineManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;

public:
   MockDemEngineManager()
   {
   }

   ~MockDemEngineManager() override
   {
   }

   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( shutdown, tDiaResult() );
   MOCK_METHOD0( stopControl, tDiaResult() );
   MOCK_METHOD2( addDemEngine, tDiaResult( UID id, DemEngine & f_demEngine ) );
   MOCK_METHOD2( queryDemEngine, tDiaResult( UID id, DemEngine * *f_demEngine_pp ) );
   MOCK_METHOD1( postEvent, tDiaResult( std::shared_ptr<ukernel::Event> ) );

   tDiaResult initiateThreadShutdown() override
   {
      DIA_TR_SCOPE();

      return DemEngineManager::initiateThreadShutdown();
   }

   tDiaResult mock_createMessageQueue()
   {
      if( nullptr == m_msgQueue_up )
      {
         DIA_TR_INF( "CREATING MESSAGE QUEUE this=%p", this );
         m_msgQueue_up = std::make_unique<ukernel::Queue<std::shared_ptr<ukernel::Event>>>( m_queueName, m_queueSize );

         if( ( nullptr == m_msgQueue_up ) || ( m_msgQueue_up->open() != DIA_SUCCESS ) )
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
      std::shared_ptr<ukernel::Event> event_sp { nullptr };

      m_msgQueue_up->addElement( event_sp );
   }

   uint32_t getMessageQueueMaxSize()
   {
      return m_queueSize;
   }
};

DemEngineManager* UTgetInstanceOfDemEngineManager();
void UTreleaseInstanceOfDemEngineManager();

} // namespace dem

} // namespace dia
#endif /* DIA_MOCKDEMENGINEMANAGER_H_ */
