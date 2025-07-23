/*!
 * \file       dia_ROEChangeOfDataIdentifierEvent_UT.cpp
 *
 * \brief      ROEChangeOfDataIdentifierEvent UTs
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
#include <dia_ROEChangeOfDataIdentifierEvent.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <memory>

using namespace testing;

namespace dia {

namespace roe {

class dia_UTROEChangeOfDataIdentifierEvent
   : public ::testing::Test
{
protected:
   void SetUp() override {}
   void TearDown() override {}
};

//-----------------------------------------------------------------------------

// tests for coverage ChangeOfDataIdentifierEvent copy constructor
TEST_F( dia_UTROEChangeOfDataIdentifierEvent, ChangeOfDataIdentifierEvent_CopyConstructor )
{
   std::vector<uint8_t>              bytes{ 0x01U, 0x02U };
   ChangeOfDataIdentifierEvent const object1{ 0x0005U, 0x24U, std::move( bytes ) };
   ChangeOfDataIdentifierEvent const object2{ object1 };

   ASSERT_EQ( 0x0005U, object2.getDID() );
   ASSERT_EQ( 0x24U, object2.getSTRT().getSID() );
   ASSERT_EQ( 2U, object2.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, object2.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, object2.getSTRT().getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

// tests for coverage ChangeOfDataIdentifierEvent move constructor
TEST_F( dia_UTROEChangeOfDataIdentifierEvent, ChangeOfDataIdentifierEvent_MoveConstructor )
{
   std::vector<uint8_t>              bytes{ 0x01U, 0x02U };
   ChangeOfDataIdentifierEvent       object1{ 0x0005U, 0x24U, std::move( bytes ) };
   ChangeOfDataIdentifierEvent const object2{ std::move( object1 ) };

   ASSERT_EQ( 0U, object1.getSTRT().getParametersCount() );

   ASSERT_EQ( 0x0005U, object2.getDID() );
   ASSERT_EQ( 0x24U, object2.getSTRT().getSID() );
   ASSERT_EQ( 2U, object2.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, object2.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, object2.getSTRT().getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

// tests for coverage ChangeOfDataIdentifierEvent move assignment operator
TEST_F( dia_UTROEChangeOfDataIdentifierEvent, ChangeOfDataIdentifierEvent_MoveAssignmentOperator )
{
   std::vector<uint8_t>        bytes{ 0x01U, 0x02U };
   ChangeOfDataIdentifierEvent object1{ 0x0005U, 0x24U, std::move( bytes ) };
   ChangeOfDataIdentifierEvent object2{};

   ASSERT_EQ( 0x0005U, object1.getDID() );
   ASSERT_EQ( 0x24U, object1.getSTRT().getSID() );
   ASSERT_EQ( 2U, object1.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, object1.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, object1.getSTRT().getParameter( 1U ) );

   object2 = std::move( object1 ); 

   ASSERT_EQ( 0U, object1.getSTRT().getParametersCount() );

   ASSERT_EQ( 0x0005U, object2.getDID() );
   ASSERT_EQ( 0x24U, object2.getSTRT().getSID() );
   ASSERT_EQ( 2U, object2.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, object2.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, object2.getSTRT().getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

// tests for coverage ChangeOfDataIdentifierEvent move assignment operator
TEST_F( dia_UTROEChangeOfDataIdentifierEvent, ChangeOfDataIdentifierEvent_MoveAssignmentOperator_SelfAssign )
{
   std::vector<uint8_t>        bytes{ 0x01U, 0x02U };
   ChangeOfDataIdentifierEvent object1{ 0x0005U, 0x24U, std::move( bytes ) };

   ASSERT_EQ( 0x0005U, object1.getDID() );
   ASSERT_EQ( 0x24U, object1.getSTRT().getSID() );
   ASSERT_EQ( 2U, object1.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, object1.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, object1.getSTRT().getParameter( 1U ) );

   // this call msut not change the object at all
   object1 = std::move( object1 ); 
   
   ASSERT_EQ( 0x0005U, object1.getDID() );
   ASSERT_EQ( 0x24U, object1.getSTRT().getSID() );
   ASSERT_EQ( 2U, object1.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, object1.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, object1.getSTRT().getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

// tests for coverage PostponedOnChangeDIDEven default constructor
TEST_F( dia_UTROEChangeOfDataIdentifierEvent, PostponedOnChangeDIDEvent_DefaultConstructor )
{
   std::vector<uint8_t>            bytes{ 0x01U, 0x02U };
   PostponedOnChangeDIDEvent const event1{ 0x0005U, { 0x24U, std::move( bytes ) } };
   
   ASSERT_EQ( 0x0005U, event1.getDID() );
   ASSERT_EQ( 0x24U, event1.getSTRT().getSID() );
   ASSERT_EQ( 2U, event1.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, event1.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, event1.getSTRT().getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

// tests for coverage PostponedOnChangeDIDEven move assignment operator
TEST_F( dia_UTROEChangeOfDataIdentifierEvent, PostponedOnChangeDIDEvent_MoveAssignmentOperator )
{
   std::vector<uint8_t>      bytes{ 0x01U, 0x02U };
   PostponedOnChangeDIDEvent event1{ 0x0005U, { 0x24U, std::move( bytes ) } };
   PostponedOnChangeDIDEvent event2{};

   ASSERT_EQ( 2U, event1.getSTRT().getParametersCount() );

   event2 = std::move( event1 );
   
   ASSERT_EQ( 0U, event1.getSTRT().getParametersCount() );

   ASSERT_EQ( 0x0005U, event2.getDID() );
   ASSERT_EQ( 0x24U, event2.getSTRT().getSID() );
   ASSERT_EQ( 2U, event2.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, event2.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, event2.getSTRT().getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

// tests for coverage PostponedOnChangeDIDEven move assignment operator
TEST_F( dia_UTROEChangeOfDataIdentifierEvent, PostponedOnChangeDIDEvent_MoveAssignmentOperator_SelfAssign )
{
   std::vector<uint8_t>      bytes{ 0x01U, 0x02U };
   PostponedOnChangeDIDEvent event1{ 0x0005U, { 0x24U, std::move( bytes ) } };

   ASSERT_EQ( 0x0005U, event1.getDID() );
   ASSERT_EQ( 0x24U, event1.getSTRT().getSID() );
   ASSERT_EQ( 2U, event1.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, event1.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, event1.getSTRT().getParameter( 1U ) );

   event1 = std::move( event1 );
   
   ASSERT_EQ( 0x0005U, event1.getDID() );
   ASSERT_EQ( 0x24U, event1.getSTRT().getSID() );
   ASSERT_EQ( 2U, event1.getSTRT().getParametersCount() );
   ASSERT_EQ( 0x01U, event1.getSTRT().getParameter( 0U ) );
   ASSERT_EQ( 0x02U, event1.getSTRT().getParameter( 1U ) );
}

//-----------------------------------------------------------------------------

} // namespace roe

} // namespace dia
