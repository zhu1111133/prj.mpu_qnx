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
 * \copyright (c) 2024 ETAS GmbH. All rights reserved.
 */

#ifndef TESTS_APPS_TESTER_PRESENT_EVENT_TEST_APP_TESTERPRESENTEVENTTESTAPP
#define TESTS_APPS_TESTER_PRESENT_EVENT_TEST_APP_TESTERPRESENTEVENTTESTAPP

#include <ara/diag/internal/testerpresenteventinterface_proxy.h>
#include <memory>

namespace ara {

namespace diag {

namespace test {

class TesterPresentEventApp
{
public:
   TesterPresentEventApp();

   ~TesterPresentEventApp();
   bool checkSubscriptionTesterPresentEvent(void);
   void RegisterToTesterPresentEvent();
   void ReceiveTesterPresentEvent();

   std::unique_ptr<ara::diag::internal::proxy::TesterPresentEventInterfaceProxy> m_TesterPresentEventProxy;
};

} // namespace test

} // namespace diag

} // namespace ara


#endif /* TESTS_APPS_TESTER_PRESENT_EVENT_TEST_APP_TESTERPRESENTEVENTTESTAPP */
