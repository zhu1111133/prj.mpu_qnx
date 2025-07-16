/*!
 * \file
 *
 * \brief      Unit test for EcuResetHandler
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_core.h>
#include <dia_EcuResetHandler.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_MessageBufferUDS.h>
#include <dia_MockPropertyManager.h>

using namespace ::testing;

namespace dia {

namespace engine {

class EcuResetHandlerAdapter
   : public EcuResetHandler
{
public:
   EcuResetHandlerAdapter()
   {
   }

   EcuResetHandlerAdapter( std::shared_ptr<MessageHandler> nextHandler )
      : EcuResetHandler( nextHandler )
   {
   };

   bool bufferedMessageIsSet() const
   {
      return m_pBufferedMsg != nullptr;
   }
};


class UTEcuResetHandler
   : public ::testing::Test
{
public:
   static bool m_EcuResetIsActive;
protected:
   void SetUp() override;
   void TearDown() override;

   static tDiaResult fakeSetProperty( uint32_t propID, bool const& propValue );
   static tDiaResult fakeGetProperty( uint32_t /*propID*/, bool& propValue );

protected:
   EcuResetHandlerAdapter*     mpTestObj { nullptr };
   props::MockPropertyManager* m_pPropertyManager { nullptr };
};

bool UTEcuResetHandler::m_EcuResetIsActive { false };

// ----------------------------------------------------------------------------------------------------------------- //

void UTEcuResetHandler::SetUp()
{
   DIA_TR_SCOPE();
   mpTestObj          = new EcuResetHandlerAdapter();
   m_pPropertyManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
   ASSERT_NE( nullptr, mpTestObj );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTEcuResetHandler::TearDown( void )
{
   DIA_TR_SCOPE();
   props::releaseInstanceOfPropertyManager();
   m_pPropertyManager = nullptr;
   delete mpTestObj;
   mpTestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult UTEcuResetHandler::fakeSetProperty( uint32_t /*propID*/, const bool& propValue )
{
   DIA_TR_SCOPE();
   m_EcuResetIsActive = propValue;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult UTEcuResetHandler::fakeGetProperty( uint32_t /*propID*/, bool& propValue )
{
   DIA_TR_SCOPE();
   propValue = m_EcuResetIsActive;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for inactive EcuReset
///
/// Expected result:
///    handleMessage returns DIA_E_NOT_AVAILABLE (handleMessage does not process the message)
TEST_F( UTEcuResetHandler, testEcuResetIsNotActive )
{
   bool activeEcuResetVal { false };

   EXPECT_CALL( *m_pPropertyManager, setProperty( An<uint32_t>(), An<bool const&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeSetProperty ) );
   props::setProperty( props::DIA_PROP_ECU_RESET_ACTIVE, activeEcuResetVal );
   EXPECT_CALL( *m_pPropertyManager, getProperty( An<uint32_t>(), An<bool&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeGetProperty ) );

   std::vector<uint8_t> buffer { 0x10u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setProtocol( "UDS" );
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, mpTestObj->handleMessage( msg ) );
}

/// Description:
///    Test for active EcuReset
///
/// Expected result:
///    handleMessage returns DIA_SUCCESS (handleMessage 'eats' the message)
TEST_F( UTEcuResetHandler, testEcuResetIsActive )
{
   bool activeEcuResetVal { true };

   EXPECT_CALL( *m_pPropertyManager, setProperty( An<uint32_t>(), An<bool const&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeSetProperty ) );
   props::setProperty( props::DIA_PROP_ECU_RESET_ACTIVE, activeEcuResetVal );
   EXPECT_CALL( *m_pPropertyManager, getProperty( An<uint32_t>(), An<bool&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeGetProperty ) );

   std::vector<uint8_t> buffer { 0x10u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setProtocol( "UDS" );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->handleMessage( msg ) );
}

/// Description:
///    Test for non UDS message
///
/// Expected result:
///    handleMessage returns DIA_E_NOT_AVAILABLE (handleMessage does not process the message, independent from status of EcuReset)
TEST_F( UTEcuResetHandler, testNonUdsMessage )
{
   bool activeEcuResetVal { true };

   EXPECT_CALL( *m_pPropertyManager, setProperty( An<uint32_t>(), An<bool const&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeSetProperty ) );
   props::setProperty( props::DIA_PROP_ECU_RESET_ACTIVE, activeEcuResetVal );

   std::vector<uint8_t> buffer { 0x10u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setProtocol( "FAKE" );
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, mpTestObj->handleMessage( msg ) );
}

/// Description:
///    Test for storage of the first received message in case of active EcuReset.
///
/// Expected result:
///    The first message will be stored. After deactivation of EcuReset the message will be deleted.
TEST_F( UTEcuResetHandler, testStorageOfMessage )
{
   // activate EcuReset
   bool activeEcuResetVal { true };
   bool inactiveEcuResetVal { false };

   EXPECT_CALL( *m_pPropertyManager, setProperty( An<uint32_t>(), An<bool const&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeSetProperty ) );
   props::setProperty( props::DIA_PROP_ECU_RESET_ACTIVE, activeEcuResetVal );

   // define the message
   std::vector<uint8_t> buffer { 0x10u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setProtocol( "UDS" );

   // check if buffered message is empty
   EXPECT_FALSE( mpTestObj->bufferedMessageIsSet() );

   // first received message
   EXPECT_CALL( *m_pPropertyManager, getProperty( An<uint32_t>(), An<bool&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeGetProperty ) );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->handleMessage( msg ) );

   // check if buffered message is set
   EXPECT_TRUE( mpTestObj->bufferedMessageIsSet() );

   // 2nd received message (only for coverage of an else case)
   EXPECT_CALL( *m_pPropertyManager, getProperty( An<uint32_t>(), An<bool&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeGetProperty ) );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->handleMessage( msg ) );

   // deactivate EcuReset
   EXPECT_CALL( *m_pPropertyManager, setProperty( An<uint32_t>(), An<bool const&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeSetProperty ) );
   props::setProperty( props::DIA_PROP_ECU_RESET_ACTIVE, inactiveEcuResetVal );

   // next received message after deactivation of EcuReset
   EXPECT_CALL( *m_pPropertyManager, getProperty( An<uint32_t>(), An<bool&>() ) ).WillOnce( Invoke( UTEcuResetHandler::fakeGetProperty ) );
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, mpTestObj->handleMessage( msg ) );
   EXPECT_FALSE( mpTestObj->bufferedMessageIsSet() );
}

} // namespace engine

} // namespace dia
