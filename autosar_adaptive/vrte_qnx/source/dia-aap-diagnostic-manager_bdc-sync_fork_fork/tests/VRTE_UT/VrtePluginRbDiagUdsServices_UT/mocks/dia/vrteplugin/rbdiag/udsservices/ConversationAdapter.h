//! @copyright 2019-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_VRTEPLUGINRBDIAGUDSSERVICES_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_CONVERSATIONADAPTER_H_INCLUDED
#define TESTS_VRTE_UT_VRTEPLUGINRBDIAGUDSSERVICES_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_CONVERSATIONADAPTER_H_INCLUDED

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "ara/com/types.h"
#include <dia_IConversationListener.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class ConversationAdapter
   : public engine::IConversationListenerImpl,
     public ukernel::ObjectWithUID
{
public:
   ConversationAdapter( std::string const& f_instanceId )
      : ObjectWithUID{ f_instanceId }
   {
   }

   ~ConversationAdapter()
   {
   }

   tDiaResult initializeAndRegisterHandlers( ara::com::InstanceIdentifier )
   {
      return DIA_SUCCESS;
   }

   uint8_t getActiveSessionId()
   {
      return 0x01;
   }
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // TESTS_VRTE_UT_VRTEPLUGINRBDIAGUDSSERVICES_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_CONVERSATIONADAPTER_H_INCLUDED
