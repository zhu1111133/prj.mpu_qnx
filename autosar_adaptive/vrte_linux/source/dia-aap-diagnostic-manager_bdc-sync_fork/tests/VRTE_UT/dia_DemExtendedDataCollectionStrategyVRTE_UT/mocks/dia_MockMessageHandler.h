/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_MESSAGE_HANDLER_H_
#define TESTS_VRTE_UT_MOCKS_MESSAGE_HANDLER_H_

#include "gmock/gmock.h"
#include <dia_MessageHandler.h>

using namespace dia::ukernel;
using namespace dia;

class MockMessageHandler 
{
public:
   //mock methods
   MOCK_METHOD1( addHandlerBack, void( std::shared_ptr<MessageHandler> ));
   MOCK_METHOD1( handleMessage, tDiaResult( std::shared_ptr<Message> ));
   MOCK_METHOD1( forwardMessage, tDiaResult( std::shared_ptr<Message> ));
   MOCK_METHOD0( cancelMessage, tDiaResult( ));
   MOCK_METHOD0( forwardCancellation, tDiaResult( ));

};

MockMessageHandler* mockMessageHandlerptr { nullptr };

namespace dia 
{
namespace ukernel 
{

void MessageHandler::addHandlerBack( std::shared_ptr<MessageHandler> f_NextHandler )
{
   if (!mockMessageHandlerptr)
   {
      std::cerr << "Initialize mockMessageHandlerptr!" << std::endl;
      return;
   }
   mockMessageHandlerptr->addHandlerBack( f_NextHandler );
}

tDiaResult MessageHandler::handleMessage( std::shared_ptr<Message> msg )
{
   if (!mockMessageHandlerptr)
   {
      std::cerr << "Initialize mockMessageHandlerptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageHandlerptr->handleMessage( msg );
}

tDiaResult MessageHandler::forwardMessage( std::shared_ptr<Message> msg )
{
   if (!mockMessageHandlerptr)
   {
      std::cerr << "Initialize mockMessageHandlerptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageHandlerptr->forwardMessage( msg );
}

tDiaResult MessageHandler::cancelMessage( )
{
   if (!mockMessageHandlerptr)
   {
      std::cerr << "Initialize mockMessageHandlerptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageHandlerptr->cancelMessage( );
}

tDiaResult MessageHandler::forwardCancellation( )
{
   if (!mockMessageHandlerptr)
   {
      std::cerr << "Initialize mockMessageHandlerptr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageHandlerptr->forwardCancellation( );
}

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_MESSAGE_HANDLER_H_
