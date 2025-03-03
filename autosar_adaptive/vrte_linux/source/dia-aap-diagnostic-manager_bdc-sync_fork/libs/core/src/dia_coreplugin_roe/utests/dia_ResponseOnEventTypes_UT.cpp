/*!
 * \file       dia_ResponseOnEventTypes_UT.cpp
 *
 * \brief      ResponseOnEventSchedulerTypes UTs
 *
 * \details    UTs for the types used in the ROE lib
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#include <dia_core.h>
#include <dia_ResponseOnEventTypes.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <memory>

using namespace testing;

namespace dia {

namespace roe {

class dia_UTResponseOnEventTypes
   : public ::testing::Test
{
protected:
   void SetUp() override {}
   void TearDown() override {}
};

//-----------------------------------------------------------------------------

// tests the ResponseOnEventTypeWrapper::getSuppressPosRspMsgIndicationBit method
TEST_F( dia_UTResponseOnEventTypes, ResponseOnEventTypeWrapper_getSuppressPosRspMsgIndicationBit )
{
   uint8_t const                    TypeValue { 0b10000000U }; // suppressPosRspMsgIndicationBit = 1
   ResponseOnEventTypeWrapper const TestObject { TypeValue };

   // call suppressPosRspMsgIndicationBit test method
   EXPECT_EQ( true, TestObject.getSuppressPosRspMsgIndicationBit() );
}

//-----------------------------------------------------------------------------

// tests the ResponseOnEventServiceToRespondToRecord::getParameter method (coverage)
TEST_F( dia_UTResponseOnEventTypes, ResponseOnEventServiceToRespondToRecord_getParameter )
{
   uint8_t const                                 SID { 0x00U };
   std::vector<uint8_t>                          Parameters { 0x00U, 0x01U };
   ResponseOnEventServiceToRespondToRecord const TestObject { SID, std::move( Parameters ) };

   // call getParameter test method
   EXPECT_EQ( 0x01U, TestObject.getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

// tests the ResponseOnEventEventRequest::getSuppressPosRspMsgIndicationBit method (coverage)
TEST_F( dia_UTResponseOnEventTypes, ResponseOnEventEventRequest_getSuppressPosRspMsgIndicationBit )
{
   uint8_t const               SubFunctionValue { 0b10000000U }; // suppressPosRspMsgIndicationBit = 1
   ResponseOnEventEventRequest TestObject {};

   TestObject.setSubfunctionID( SubFunctionValue );

   // call getParameter test method
   EXPECT_EQ( true, TestObject.getSuppressPosRspMsgIndicationBit() );
}

//-----------------------------------------------------------------------------

// tests the ResponseOnEventEventRequest::getEventTypeParameters method (coverage)
TEST_F( dia_UTResponseOnEventTypes, ResponseOnEventEventRequest_getEventTypeParameters )
{
   ResponseOnEventEventRequest TestObject {};

   TestObject.addNewEventParameter( 0x00U );
   TestObject.addNewEventParameter( 0x01U );

   // call getEventTypeParameters test method
   EXPECT_EQ( 2U, TestObject.getEventTypeParameters().size() );
   EXPECT_EQ( 0x01U, TestObject.getEventTypeParameters()[1U] );
}

//-----------------------------------------------------------------------------

// tests the ResponseOnEventEventRequest::getSTRT method (coverage)
TEST_F( dia_UTResponseOnEventTypes, ResponseOnEventEventRequest_getSTRT )
{
   uint8_t const                           SID { 0x05U };
   std::vector<uint8_t>                    Parameters { 0x00U, 0x01U };
   ResponseOnEventServiceToRespondToRecord STRT { SID, std::move( Parameters ) };
   ResponseOnEventEventRequest             TestObject {};

   TestObject.setSTRT( std::move( STRT ) );

   // call getSTRT test method
   TServiceToRespondToRecord& STRTResult{ TestObject.getSTRT() };

   EXPECT_EQ( 0x05U, STRTResult.getSID() );
   EXPECT_EQ( 2U, STRTResult.getParametersCount() );
   EXPECT_EQ( 0x01U, STRTResult.getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

// tests the ResponseOnEventEventRequest::getSTRT method (coverage)
TEST_F( dia_UTResponseOnEventTypes, ResponseOnEventEventRequest_getSTRT_const )
{
   uint8_t const                           SID { 0x05U };
   std::vector<uint8_t>                    Parameters { 0x00U, 0x01U };
   ResponseOnEventServiceToRespondToRecord STRT { SID, std::move( Parameters ) };
   ResponseOnEventEventRequest             TestObject {};

   TestObject.setSTRT( std::move( STRT ) );

   const ResponseOnEventEventRequest& ConstRef{ TestObject };

   // call getSTRT test method
   const TServiceToRespondToRecord& STRTResult{ ConstRef.getSTRT() };

   EXPECT_EQ( 0x05U, STRTResult.getSID() );
   EXPECT_EQ( 2U, STRTResult.getParametersCount() );
   EXPECT_EQ( 0x01U, STRTResult.getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

} // namespace roe

} // namespace dia
