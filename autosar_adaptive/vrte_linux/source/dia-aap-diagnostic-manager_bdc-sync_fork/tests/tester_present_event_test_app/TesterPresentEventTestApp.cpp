/*!
 * \file
 *
 * \brief      TesterPresentEventApp BT app: Protocol handler
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    tester_present_event_test_app
 *
 * \copyright (c) 2023 ETAS GmbH. All rights reserved.
 */

#include "TesterPresentEventTestApp.h"
#include <ara/exec/execution_client.h>

#include <chrono>
#include <iostream>

namespace ara {

namespace diag {

namespace test {

TesterPresentEventApp::TesterPresentEventApp()
{
}

TesterPresentEventApp::~TesterPresentEventApp()
{
}
bool TesterPresentEventApp::checkSubscriptionTesterPresentEvent(void)
{
    bool returnval{false};
    if (ara::com::SubscriptionState::kSubscribed != m_TesterPresentEventProxy->TesterPresentEvent.GetSubscriptionState())
    {
        std::cout << "[TesterPresentEvent] checkSubscriptionTesterPresentEvent(): Subscribtion NOK status =  " <<static_cast<uint32_t>(m_TesterPresentEventProxy->TesterPresentEvent.GetSubscriptionState())<<std::endl;
    }
    else
    {
        std::cout << "[TesterPresentEvent] checkSubscriptionTesterPresentEvent(): Service okay" <<std::endl;
        returnval = true;
    }
    return returnval;
}
void TesterPresentEventApp::RegisterToTesterPresentEvent()
{
   auto findServiceResult = ara::diag::internal::proxy::TesterPresentEventInterfaceProxy::FindService( ara::com::InstanceIdentifier( "dia_daemon_TesterPresentEvent" ) );

   if( findServiceResult.HasValue() )
   {
      auto serviceHandles = findServiceResult.Value();

      if( !serviceHandles.empty() )
      {
         auto handle = serviceHandles.begin();
         auto iid    = ( *handle ).GetInstanceId().ToString();
         auto id     = ara::core::String( iid.data(), iid.size() );
         std::cout << "TesterPresentEventApp::RegisterToTesterPresentEvent : Service instance found, id is " << id << std::endl;
         m_TesterPresentEventProxy = std::make_unique<ara::diag::internal::proxy::TesterPresentEventInterfaceProxy>( *handle );
         m_TesterPresentEventProxy->TesterPresentEvent.Subscribe(1U);
         m_TesterPresentEventProxy->TesterPresentEvent.SetReceiveHandler( static_cast<ara::com::EventReceiveHandler>(std::bind(&TesterPresentEventApp::ReceiveTesterPresentEvent, this)));
         checkSubscriptionTesterPresentEvent();
      }
      else
      {
         std::cout << "TesterPresentEventApp::RegisterToTesterPresentEvent : handle is empty " << std::endl;
      }
   }
   else
   {
      std::cout << "TesterPresentEventApp::RegisterToTesterPresentEvent : Service instance not found" << std::endl;
   }
}
void TesterPresentEventApp::ReceiveTesterPresentEvent()
{
    std::cout << "TesterPresentEventApp::TESTER PRESENT EVENT RECEIVED " << std::endl;
}
} // namespace test

} // namespace diag

} // namespace ara
