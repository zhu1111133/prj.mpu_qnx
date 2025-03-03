/*!
 * \file
 *
 * \brief      Unittest for CommChannel of coreplugin_udd
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>
#include "gtest/gtest.h"

#include "udd_CommChannel.h"
#include <dia_MockCommChannel.h>
#include <dia_MockICommChannelListener.h>

namespace dia {

namespace udd {

class UTCommChannel
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   MockCommChannel* m_TestObj { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTCommChannel::SetUp()
{
   m_TestObj = new MockCommChannel();
   ASSERT_NE( nullptr, m_TestObj );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTCommChannel::TearDown()
{
   delete m_TestObj;
   m_TestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

// call constructor for coverage
TEST_F( UTCommChannel, constructor )
{
   std::string const name { "test" };
   std::list<UID>    uidList;

   MockCommChannel channel( name, uidList );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCommChannel, getController_NOK )
{
   ASSERT_EQ( nullptr, m_TestObj->getController( 0U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCommChannel, addController_OK )
{
   auto          l_CommChannelListener = std::make_shared<TestClassCommChannelListener>();
   uint8_t const l_UID { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addController( l_UID, l_CommChannelListener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCommChannel, addController_addTwice )
{
   auto          l_CommChannelListener = std::make_shared<TestClassCommChannelListener>();
   uint8_t const l_UID { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addController( l_UID, l_CommChannelListener ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->addController( l_UID, l_CommChannelListener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCommChannel, addController_AddAndGet_OK )
{
   auto          l_CommChannelListener = std::make_shared<TestClassCommChannelListener>();
   uint8_t const l_UID { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addController( l_UID, l_CommChannelListener ) );
   ASSERT_NE( nullptr, m_TestObj->getController( l_UID ) );
}

/// Description:
///    Test getChannelUID().
///
/// Expected result:
///    In default case the return value is UDD_CHANNEL_UID_UDS_DOIP.
TEST_F( UTCommChannel, getChannelUID )
{
   EXPECT_EQ( UDD_CHANNEL_UID_UDS_DOIP, m_TestObj->getChannelUID() );
}

/// Description:
///    Test getObservedUids().
///
/// Expected result:
///    In default case the list is empty.
TEST_F( UTCommChannel, getObservedUids )
{
   EXPECT_TRUE( m_TestObj->getObservedUids().empty() );
}

} // namespace udd

} // namespace dia
