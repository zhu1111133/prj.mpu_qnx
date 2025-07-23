/*!
 * \file
 *
 * \brief      Unittest for IDriver of coreplugin_udd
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

#include <udd_IDriver.h>
#include <dia_MockCommData.h>


namespace dia {

namespace udd {

class TestClass
   : public udd_IDriverImpl
{
public:
   TestClass()
   {
   }

   ~TestClass()
   {
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

class UTIDriver
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<TestClass> m_TestObj { nullptr };
};

class udd_CommParams
{
   // udd_CommParams not yet defined so we do it here (Class is only needed as
   // parameter for a function which is not implemented yet).
   // Can be deleted as soon as real implementation is available
};

class udd_CommParam
{
   // udd_CommParam not yet defined so we do it here (Class is only needed as
   // parameter for a function which is not implemented yet).
   // Can be deleted as soon as real implementation is available
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDriver::SetUp()
{
   m_TestObj = std::make_shared<TestClass>();
   ASSERT_NE( nullptr, m_TestObj );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDriver::TearDown()
{
   m_TestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIDriver, connect )
{
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->connect( 0U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of not implemented function connect
///
/// Expected result:
///    Return DIA_E_NOT_IMPLEMENTED
TEST_F( UTIDriver, connect_v2 )
{
   auto cbFuncStartOfReception = [this]( std::shared_ptr<ukernel::Message> f_msgRx_sp, size_t f_length ) -> tDiaResult
                                 {
                                    (void) f_msgRx_sp;
                                    (void) f_length;

                                    return DIA_SUCCESS;
                                 };

   // register reception callback
   std::function<tDiaResult ( std::shared_ptr<ukernel::Message> msg )> rxCBFunction =
      []( std::shared_ptr<ukernel::Message> msg )
      {
         (void) ( msg );

         return DIA_SUCCESS;
      };

   ASSERT_NE( nullptr, rxCBFunction );

   // register reception callback
   std::function<tDiaResult ( const udd::udd_IDriver::eNotification info, uint16_t testerAddress, std::shared_ptr<ukernel::Message> msg )> CbFuncNotification =
      []( const udd::udd_IDriver::eNotification info, uint16_t testerAddress, std::shared_ptr<ukernel::Message> msg )
      {
         (void) ( info );
         (void) ( testerAddress );
         (void) ( msg );

         return DIA_SUCCESS;
      };

   ASSERT_NE( nullptr, CbFuncNotification );

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->connect( 0U, rxCBFunction, CbFuncNotification ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->connect( 0U, cbFuncStartOfReception, rxCBFunction, CbFuncNotification ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIDriver, disconnect )
{
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->disconnect( 0U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIDriver, lock )
{
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->lock( 0U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIDriver, unlock )
{
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->unlock( 0U ) );
}


// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of not implemented function setCommParams
///
/// Expected result:
///    Return DIA_E_NOT_IMPLEMENTED
TEST_F( UTIDriver, setCommParams )
{
   udd_CommParams* myCommParams = new udd_CommParams();

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->setCommParams( 0U, *myCommParams ) );
   delete myCommParams;
   myCommParams = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of not implemented function getCommParams
///
/// Expected result:
///    Return DIA_E_NOT_IMPLEMENTED
TEST_F( UTIDriver, getCommParams )
{
   udd_CommParams* myCommParams = new udd_CommParams();

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->getCommParams( 0U, *myCommParams ) );
   delete myCommParams;
   myCommParams = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of not implemented function setCommParam
///
/// Expected result:
///    Return DIA_E_NOT_IMPLEMENTED
TEST_F( UTIDriver, setCommParam )
{
   udd_CommParam* myCommParam = new udd_CommParam();

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->setCommParam( 0U, *myCommParam ) );
   delete myCommParam;
   myCommParam = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of not implemented function getCommParam
///
/// Expected result:
///    Return DIA_E_NOT_IMPLEMENTED
TEST_F( UTIDriver, getCommParam )
{
   udd_CommParam* myCommParam = new udd_CommParam();

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->getCommParam( 0U, 0U, *myCommParam ) );
   delete myCommParam;
   myCommParam = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIDriver, send )
{
   uint16_t             len { 10U };
   std::vector<uint8_t> testArray;

   testArray.reserve( len );

   MockCommData* pTestData { new MockCommData( testArray.data(), len ) };

   ASSERT_NE( nullptr, pTestData );

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->send( 0U, *pTestData, *pTestData ) );

   delete pTestData;
   pTestData = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIDriver, sendAsync )
{
   uint16_t             len { 10U };
   std::vector<uint8_t> testArray;

   testArray.reserve( len );

   MockCommData* pTestData { new MockCommData( testArray.data(), len ) };

   ASSERT_NE( nullptr, pTestData );

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->sendAsync( 0U, *pTestData ) );

   delete pTestData;
   pTestData = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIDriver, sendAsync_v2 )
{
   uint16_t             len { 10U };
   std::vector<uint8_t> testArray;

   testArray.reserve( len );

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->sendAsync( 0U, testArray.data(), len ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of not implemented function sendAsync
///
/// Expected result:
///    Return DIA_E_NOT_IMPLEMENTED
TEST_F( UTIDriver, sendAsync_v3 )
{
   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   ASSERT_NE( nullptr, msg );

   // register reception callback
   std::function<tDiaResult ( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )> msgAck =
      []( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )
      {
         (void) ( msgAck );
         (void) ( ack );
         (void) ( testerAddress );

         return DIA_SUCCESS;
      };

   ASSERT_NE( nullptr, msgAck );

   // async send with messages
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->sendAsync( 0U, msg, msgAck ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of not implemented function registerCallbackNotification
///
/// Expected result:
///    Return DIA_E_NOT_IMPLEMENTED
TEST_F( UTIDriver, registerCallbackNotification )
{
   // register reception callback
   std::function<tDiaResult ( const udd::udd_IDriver::eNotification info, uint16_t testerAddress, std::shared_ptr<ukernel::Message> msg )> CbFuncNotification =
      []( const udd::udd_IDriver::eNotification info, uint16_t testerAddress, std::shared_ptr<ukernel::Message> msg )
      {
         (void) ( info );
         (void) ( testerAddress );
         (void) ( msg );

         return DIA_SUCCESS;
      };

   ASSERT_NE( nullptr, CbFuncNotification );

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->registerCallbackNotification( 0U, CbFuncNotification ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of not implemented function registerCallbackRxIndication
///
/// Expected result:
///    Return DIA_E_NOT_IMPLEMENTED
TEST_F( UTIDriver, registerCallbackRxIndication )
{
   // register reception callback
   std::function<tDiaResult ( std::shared_ptr<ukernel::Message> msg )> rxCBFunction =
      []( std::shared_ptr<ukernel::Message> msg )
      {
         (void) ( msg );

         return DIA_SUCCESS;
      };

   ASSERT_NE( nullptr, rxCBFunction );

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, m_TestObj->registerCallbackRxIndication( 0U, rxCBFunction ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace udd

} // namespace dia
