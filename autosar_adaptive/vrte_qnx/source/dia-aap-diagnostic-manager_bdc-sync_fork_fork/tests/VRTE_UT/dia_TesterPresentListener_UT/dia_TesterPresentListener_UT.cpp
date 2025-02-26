//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <memory>

#include <src/dia_TesterPresentListener.h>

using ::testing::Return;
using ::testing::_;

namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

/*
 * *************************************************************************************************************************
 *                               VRTE TesterPresentListener
 * *************************************************************************************************************************
 */

// Test Method
// test_interface
/// Test initializeAndRegisterInterface, check expect calls for OfferService and setInterface
TEST( dia_TesterPresentListener_UT, initializeAndRegisterInterface )
{
   TesterPresentListener listenerObj;
   ara::diag::internal::skeleton::TesterPresentEventInterfaceSkeletonMock mockObj;
   dia::ukernel::TesterInterfaceManagerMock interfaceManager;

   EXPECT_CALL(mockObj, OfferService()).Times(1);
   EXPECT_CALL(interfaceManager, setInterface()).Times(1);

   listenerObj.initializeAndRegisterInterface();
}

// Test Method
// test_interface
/// Test deInitializeAndDeRegisterInterface without initialising, check expect calls for StopOfferService and unsetInterfaceListener
TEST( dia_TesterPresentListener_UT, deInitializeAndDeRegisterInterface_withoutIntialising )
{
   TesterPresentListener listenerObj;
   ara::diag::internal::skeleton::TesterPresentEventInterfaceSkeletonMock mockObj;
   dia::ukernel::TesterInterfaceManagerMock interfaceManager;
   
   EXPECT_CALL(mockObj, StopOfferService()).Times(0);
   EXPECT_CALL(interfaceManager, unsetInterfaceListener()).Times(1);

   listenerObj.deInitializeAndDeRegisterInterface();
}

// Test Method
// test_interface
/// Test deInitializeAndDeRegisterInterface with initialising, check expect calls for setInterface, OfferService, StopOfferService and unsetInterfaceListener
TEST( dia_TesterPresentListener_UT, deInitializeAndDeRegisterInterface )
{
   TesterPresentListener listenerObj;
   ara::diag::internal::skeleton::TesterPresentEventInterfaceSkeletonMock mockObj;
   dia::ukernel::TesterInterfaceManagerMock interfaceManager;
   
   EXPECT_CALL(interfaceManager, setInterface()).Times(1);
   EXPECT_CALL(mockObj, OfferService()).Times(1);
   EXPECT_CALL(mockObj, StopOfferService()).Times(1);
   EXPECT_CALL(interfaceManager, unsetInterfaceListener()).Times(1);
   
   listenerObj.initializeAndRegisterInterface();
   listenerObj.deInitializeAndDeRegisterInterface();
}

// Test Method
// test_interface
/// Test onTesterPresent without initialising, check expect calls for Send is not called
TEST( dia_TesterPresentListener_UT, onTesterPresent_withoutIntialising )
{
   TesterPresentListener listenerObj;
   ara::diag::internal::skeleton::TesterPresentEventInterfaceSkeletonMock mockObj;
    
   EXPECT_CALL(mockObj, Send(_)).Times(0);
   listenerObj.onTesterPresent();
}

// Test Method
// test_interface
/// Test onTesterPresent with initialising, check expect calls for setInterface, OfferService, Send
TEST( dia_TesterPresentListener_UT, onTesterPresent )
{
   TesterPresentListener listenerObj;
   ara::diag::internal::skeleton::TesterPresentEventInterfaceSkeletonMock mockObj;
   dia::ukernel::TesterInterfaceManagerMock interfaceManager;
   
   EXPECT_CALL(interfaceManager, setInterface()).Times(1);
   EXPECT_CALL(mockObj, OfferService()).Times(1);
   EXPECT_CALL(mockObj, Send(_)).Times(1);
   
   listenerObj.initializeAndRegisterInterface();
   listenerObj.onTesterPresent();
}

DIA_IMPL_TRACE_CONTEXT( "udsservices" );

} // namespace udsservices

DIA_IMPL_TRACE_CONTEXT( "extended" );

} // namespace extended

DIA_IMPL_TRACE_CONTEXT( "vrteplugin" );

} // namespace vrteplugin

} // dia

