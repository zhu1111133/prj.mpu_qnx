/*!
 * \file
 *
 * \brief      Unittest for CommChannelListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <dia_core.h>
#include "gtest/gtest.h"

#include <udd_CommData.h>
#include <udd_CommChannelListener.h>


namespace dia {

namespace udd {

class UTCommChannelListener
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   ICommChannelListenerImpl* m_CommChannelListener { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTCommChannelListener::SetUp()
{
   m_CommChannelListener = new ICommChannelListenerImpl();
   ASSERT_NE( nullptr, m_CommChannelListener );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTCommChannelListener::TearDown()
{
   // delete m_CommChannelListener;
   m_CommChannelListener = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTCommChannelListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   uint16_t             length { 1U };
   std::vector<uint8_t> dummyData { 0xFFU };
   udd_CommData*        myCommData { new udd_CommData( dummyData.data(), length ) };

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_CommChannelListener->onDiagRequest( 0U, dummyData.data(), 0U ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_CommChannelListener->onDiagRequestACK( 0U, false ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_CommChannelListener->onDiagRequestACK( 0U, *myCommData, false ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_CommChannelListener->onDiagResponse( 0U, dummyData.data(), 0U ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_CommChannelListener->onDiagResponse( 0U, *myCommData ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_CommChannelListener->onDiagResponseACK( 0U, false ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace udd

} // namespace dia
