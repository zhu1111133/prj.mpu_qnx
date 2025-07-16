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
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_DIA_MULTIPLE_READ_DATA_BY_ID_HANDLER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_MULTIPLE_READ_DATA_BY_ID_HANDLER_H_INCLUDED

#include <dia_core.h>
#include <dia_MicroCore.h>
#include <dia_Factory.h>
#include <dia_Message.h>
#include <dia_MessageHandler.h>
#include <dia_MultipleReadFSM.h>
#include <dia_ITimerListener.h>

#include "gmock/gmock.h"


namespace dia {

namespace engine {

class MultipleReadDataByIDHandler
{
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( MultipleReadDataByIDHandler );

public:
   struct DIDWorkItem
   {
      DIDWorkItem( uint16_t f_Did, bool f_IsInternal = true, bool f_IsValidationSuppressed = true );

      uint16_t             m_DID;
      std::vector<uint8_t> m_Response;
      bool                 m_isInternal { false };
      bool                 m_isValidationSuppressed { false };
   };

public:
   //! class constructor
   MultipleReadDataByIDHandler()
   {
   }

   MultipleReadDataByIDHandler( uint32_t /*f_Timer*/ )
   {
   }

   //! class constructor with next hanndler passed
   MultipleReadDataByIDHandler( std::shared_ptr<ukernel::MessageHandler> /*f_NextHandler*/ )
   {
   }

   //! class destructor
   virtual ~MultipleReadDataByIDHandler()
   {
   }

   MOCK_METHOD0( getWorkItems, const std::list<DIDWorkItem*>& ( ) );
   MOCK_CONST_METHOD0( getProcessedWorkItems, const std::list<DIDWorkItem*>& ( ) );

   MOCK_METHOD1( handleMessage, tDiaResult( std::shared_ptr<ukernel::Message> ) );
   MOCK_METHOD1( handleSingleDIDMessage, tDiaResult( std::shared_ptr<ukernel::Message> ) );
   MOCK_METHOD1( vOnTimerElapsed, void ( ukernel::TimerID ) );
   MOCK_METHOD1( setCustomResponseMethod, tDiaResult( std::string ) );
   // MOCK_METHOD1( onDIDResponse, void( engine::MessageBuffer const* const ) );


protected:
   void clearWorkItems()
   {
   };
   void clearProcessedWorkItems()
   {
   };
};

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DIA_MULTIPLE_READ_DATA_BY_ID_HANDLER_H_INCLUDED
