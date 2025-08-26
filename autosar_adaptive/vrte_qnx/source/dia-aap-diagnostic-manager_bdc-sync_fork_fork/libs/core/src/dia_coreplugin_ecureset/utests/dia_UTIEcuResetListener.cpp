/**
 * \file
 *
 * \brief      Contains unit tests for class dia::dia_IEcuResetListener.h
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "interfaces/dia_IMockEcuResetListener.h"
#include "dia_MockEcuResetStrategy.h"
#include <dia_InterfaceManager.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>


using namespace ::testing;

namespace dia {

namespace ecureset {

/*!
 * \class   UTIEcuResetListener
 *
 * \brief   base class for unittest related to dia_EcuResetManager
 *
 * \see     ::testing::Test
 *
 * \ingroup dia_coreplugin_ecureset_UT
 *
 */
class UTIEcuResetListener
   : public ::testing::Test
{
public:
   UTIEcuResetListener()
      : ::testing::Test()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   IMockEcuResetListener* m_pListener { nullptr };
};

/*!
 *
 * set up unit test
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
void UTIEcuResetListener::SetUp()
{
   m_pListener = new IMockEcuResetListener();
   ASSERT_NE( nullptr, m_pListener );
}

//-----------------------------------------------------------------------------

/*!
 *
 * tear down unit test
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
void UTIEcuResetListener::TearDown()
{
   delete m_pListener;
}

// ----------------------------------------------------------------------------------------------------------------- //

class TestEcuResetNotifier
   : public IEcuResetListener,
     public ukernel::Notifier<IEcuResetListener>
{
public:
   TestEcuResetNotifier()
   {
   }

   ~TestEcuResetNotifier()
   {
   }

   // mock methods
   //! method is called when there is a positive update of the given ecu reset routine
   MOCK_METHOD2( vOnEcuResetPositiveUpdate, void ( uint8_t, uint8_t ) );

   //! method is called when there is a negative update of the given ecu reset routine
   MOCK_METHOD1( vOnEcuResetNegativeUpdate, void ( tDiaResult ) );

   //! method is called when there is an update of the given ecu reset routine
   MOCK_METHOD2( vOnEcuResetUpdate, void ( EcuResetStrategy*, tDiaResult ) );
};

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTIEcuResetListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   //TODO: Listener file UTs need to be discussed to increase Coverage
   uint8_t    resetType { 0x01U };
   uint8_t    powerDownTime { 10U };
   tDiaResult nrc { 0x10U };
   auto       pEcuResetStrategy { std::make_unique<MockEcuResetStrategy>( "DIA_C_U8_UDS_RESET_HARD", 0x01 ) };
   tDiaResult result { 0x00U };

   m_pListener->IEcuResetListenerImpl::vOnEcuResetPositiveUpdate( resetType, powerDownTime );
   m_pListener->IEcuResetListenerImpl::vOnEcuResetNegativeUpdate( nrc );
   m_pListener->IEcuResetListenerImpl::vOnEcuResetUpdate( pEcuResetStrategy.get(), result );

   auto iEcuResetNotifier_up { std::make_unique<IEcuResetNotifier>() };
   auto testEcuResetNotifier_up { std::make_unique<TestEcuResetNotifier>() };

   iEcuResetNotifier_up->attachListener( testEcuResetNotifier_up.get() );
   iEcuResetNotifier_up->vOnEcuResetPositiveUpdate( resetType, powerDownTime );
   iEcuResetNotifier_up->vOnEcuResetNegativeUpdate( nrc );
   iEcuResetNotifier_up->vOnEcuResetUpdate( pEcuResetStrategy.get(), result );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call notifyEcuResetResult() with resultcode as DIA_SUCCESS
///
/// Expected result:
///    mocked vOnEcuResetPositiveUpdate is called
TEST_F( UTIEcuResetListener, notifyEcuResetResult_resultCode_DIA_SUCCESS )
{
   uint8_t resetType { 0x01U };
   uint8_t powerDownTime { 10U };
   auto    ecuResetStrategy_up { std::make_unique<MockEcuResetStrategy>( "DIA_C_U8_UDS_RESET_HARD", 0x01 ) };

   auto testEcuResetNotifier_up { std::make_unique<TestEcuResetNotifier>() };

   ASSERT_EQ( DIA_SUCCESS, ( dia::ukernel::getInstanceOfInterfaceManager()->setInterfaceNotifier<IEcuResetListener, TestEcuResetNotifier>( testEcuResetNotifier_up.get() ) ) );

   EXPECT_CALL( *testEcuResetNotifier_up, vOnEcuResetPositiveUpdate( resetType, powerDownTime ) ).Times( 1 );

   ecuResetStrategy_up->notifyEcuResetResult( DIA_SUCCESS, resetType, powerDownTime );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, ( dia::ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IEcuResetListener, TestEcuResetNotifier>( testEcuResetNotifier_up.get() ) ) );
   dia::ukernel::releaseInstanceOfInterfaceManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call notifyEcuResetResult() with resultcode as DIA_FAILED
///
/// Expected result:
///    mocked vOnEcuResetNegativeUpdate is called
TEST_F( UTIEcuResetListener, notifyEcuResetResult_resultCode_not_DIA_SUCCESS )
{
   uint8_t resetType { 0x01U };
   uint8_t powerDownTime { 10U };
   auto    ecuResetStrategy_up { std::make_unique<MockEcuResetStrategy>( "DIA_C_U8_UDS_RESET_HARD", 0x01 ) };

   auto testEcuResetNotifier_up { std::make_unique<TestEcuResetNotifier>() };

   ASSERT_EQ( DIA_SUCCESS, ( dia::ukernel::getInstanceOfInterfaceManager()->setInterfaceNotifier<IEcuResetListener, TestEcuResetNotifier>( testEcuResetNotifier_up.get() ) ) );

   EXPECT_CALL( *testEcuResetNotifier_up, vOnEcuResetNegativeUpdate( DIA_FAILED ) ).Times( 1 );

   ecuResetStrategy_up->notifyEcuResetResult( DIA_FAILED, resetType, powerDownTime );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, ( dia::ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IEcuResetListener, TestEcuResetNotifier>( testEcuResetNotifier_up.get() ) ) );
   dia::ukernel::releaseInstanceOfInterfaceManager();
}

} // namespace ecureset

} // namespace dia
