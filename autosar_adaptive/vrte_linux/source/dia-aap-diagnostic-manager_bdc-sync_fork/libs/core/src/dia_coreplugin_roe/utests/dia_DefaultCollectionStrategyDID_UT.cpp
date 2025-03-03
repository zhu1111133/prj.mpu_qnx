/*!
 * \file
 *
 * \brief      DefaultCollectionStrategyDID UTs
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#define DefaultCollection   UTForDefaultCollectionStrategyDID
#define private             public
#include "dia_DefaultCollectionStrategyDID.h"
#undef private
#undef DefaultCollection

#include <dia_MockMicroCoreRealMock.h>
#include <dia_MockFactoryRealMock.h>

#include <dia_MockEngineManager.h>
#include "mocks/dia_MockMessage.h"

#include <dia_defsUds.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define protected   public
#define private     public
#include <dia_MultipleReadDataByIDHandler.h>
#undef private
#undef protected

#include <memory>

using namespace testing;
using ::testing::Return;
using ::testing::ReturnRef;

namespace dia {

namespace roe {

class MockMultipleReadDataByIDHandler
   : public engine::MultipleReadDataByIDHandler
{
public:
   MockMultipleReadDataByIDHandler()
   {
   }

   void addProcessedWorkItem( uint16_t f_Did )
   {
      m_ProcessedWorkItems.push_back( new DIDWorkItem( f_Did ) );
   }

   void addProcessedWorkItem( uint16_t f_Did, std::vector<uint8_t>& f_rResponse )
   {
      DIDWorkItem* workItem { new DIDWorkItem( f_Did ) };

      workItem->m_Response = f_rResponse;

      m_ProcessedWorkItems.push_back( workItem );
   }
};

class UTDefaultCollectionStrategyDID
   : public ::testing::Test
{
public:
   UTDefaultCollectionStrategyDID()
      : ::testing::Test()
   {
      mockMicroCore_p = nullptr;
   }

protected:
   std::shared_ptr<DefaultCollectionStrategyDID> m_DefaultCollectionStrategyDID { nullptr };

protected:
   void SetUp() override;
   void TearDown() override;
};

void UTDefaultCollectionStrategyDID::SetUp()
{
   m_DefaultCollectionStrategyDID = std::make_shared<DefaultCollectionStrategyDID>();
   ASSERT_NE( nullptr, m_DefaultCollectionStrategyDID );

   mockMicroCore_p = new MockMicroCore;
   ASSERT_NE( nullptr, mockMicroCore_p );

   mockFactory_p = new MockFactory;
   ASSERT_NE( nullptr, mockFactory_p );
}

void UTDefaultCollectionStrategyDID::TearDown()
{
   m_DefaultCollectionStrategyDID = nullptr;

   Mock::VerifyAndClearExpectations( mockMicroCore_p );
   Mock::VerifyAndClearExpectations( mockFactory_p );

   delete mockMicroCore_p;
   mockMicroCore_p = nullptr;
   delete mockFactory_p;
   mockFactory_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID setup fail, getInstanceOfMicroCore returns nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTDefaultCollectionStrategyDID, setup_getInstanceOfMicroCore_nullptr )
{
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_EQ( DIA_FAILED, m_DefaultCollectionStrategyDID->setup() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID setup fail,  microCore_p->getFactory() returns nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTDefaultCollectionStrategyDID, setup_getFactory_nullptr )
{
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( mockMicroCore_p ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_EQ( DIA_FAILED, m_DefaultCollectionStrategyDID->setup() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID setup fail,  factory_p->setCustomResponseMethod returns DIA_FAILED
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTDefaultCollectionStrategyDID, setup_setCustomResponsemethod_fail )
{
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 2 ).WillOnce( Return( mockMicroCore_p ) ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 1 ).WillOnce( Return( mockFactory_p ) );
   EXPECT_EQ( DIA_FAILED, m_DefaultCollectionStrategyDID->setup() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID setup success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, setup_success )
{
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 2 ).WillRepeatedly( Return( mockMicroCore_p ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 2 ).WillRepeatedly( Return( mockFactory_p ) );
   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->setup() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID tearDown fail, ukernel::getInstanceOfMicroCore() returns nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTDefaultCollectionStrategyDID, tearDown_instanceOfMicroCore_nullptr )
{
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_EQ( DIA_FAILED, m_DefaultCollectionStrategyDID->tearDown() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID tearDown fail, microCore_p->getFactory() returns nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTDefaultCollectionStrategyDID, tearDown_getFactory_nullptr )
{
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( mockMicroCore_p ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_EQ( DIA_FAILED, m_DefaultCollectionStrategyDID->tearDown() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID tearDown failed, factory_p->deleteFactoryMethodGeneric returns false
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTDefaultCollectionStrategyDID, tearDown_deleteFactory_false )
{
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( mockMicroCore_p ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 1 ).WillOnce( Return( mockFactory_p ) );
   EXPECT_EQ( DIA_FAILED, m_DefaultCollectionStrategyDID->tearDown() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID tearDown success, factory_p->deleteFactoryMethodGeneric returns true
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, tearDown_success )
{
   //setup success
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 2 ).WillRepeatedly( Return( mockMicroCore_p ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 2 ).WillRepeatedly( Return( mockFactory_p ) );
   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->setup() );

   //tearDown success
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( mockMicroCore_p ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 1 ).WillOnce( Return( mockFactory_p ) );
   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->tearDown() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID collectDIDsAsync success, didsToQuery is empty
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, collectDIDsAsync_emptydids )
{
   std::vector<uint16_t> empty_didsToQuery {};

   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->collectDIDsAsync( std::move( empty_didsToQuery ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID collectDIDsAsync DIA_E_INVALID_POINTER
///
/// Expected result:
///    Return DIA_E_INVALID_POINTER

TEST_F( UTDefaultCollectionStrategyDID, collectDIDsAsync_invalid )
{
   std::vector<uint16_t> didsToQuery { 42 };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_DefaultCollectionStrategyDID->collectDIDsAsync( std::move( didsToQuery ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID collectDIDsAsync, handleSingleDIDMessage
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, collectDIDsAsync_handleSingleDID_success )
{
   std::vector<uint16_t> didsToQuery { 42 };

   m_DefaultCollectionStrategyDID->m_didReadHandler_up = std::make_unique<engine::MultipleReadDataByIDHandler>( std::numeric_limits<uint32_t>::max() );

   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->collectDIDsAsync( std::move( didsToQuery ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID collectDIDsAsync, handle multiple dids
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, collectDIDsAsync_handleMultipleDIDs_success )
{
   std::vector<uint16_t> didsToQuery { 42, 24 };

   m_DefaultCollectionStrategyDID->m_didReadHandler_up = std::make_unique<engine::MultipleReadDataByIDHandler>( std::numeric_limits<uint32_t>::max() );

   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->collectDIDsAsync( std::move( didsToQuery ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID onMultipleDidResponseMethod,  DIA_TR_ERR "failed to read DIDs!"
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, onMultipleDidResponseMethod_getData_fail )
{
   // message
   mockMessagePtr = std::make_shared<MockMessage>();
   ASSERT_NE( nullptr, mockMessagePtr );
   EXPECT_CALL( *mockMessagePtr, getDataU8( 0U ) ).Times( 1 ).WillOnce( Return( dia::engine::defsUds::DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE ) );

   const std::vector<uint8_t> someBytes { 12, 14 };
   auto                       data_up = std::make_shared<std::vector<uint8_t>>( someBytes );

   EXPECT_CALL( *mockMessagePtr, getData() ).Times( 1 ).WillOnce( Return( data_up ) );

   auto my_message = std::make_shared<ukernel::Message>();

   ASSERT_NE( nullptr, my_message );
   my_message = std::move( mockMessagePtr );

   // handler
   engine::MultipleReadDataByIDHandler handler;

   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->onMultipleDidResponseMethod( handler, my_message ) );
   mockMessagePtr.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID onMultipleDidResponseMethod, workItems is empty
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, onMultipleDidResponseMethod_workItems_empty )
{
   //message
   mockMessagePtr = std::make_shared<MockMessage>();
   ASSERT_NE( nullptr, mockMessagePtr );
   EXPECT_CALL( *mockMessagePtr, getDataU8( 0U ) ).Times( 1 ).WillOnce( Return( dia::engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER ) );

   const std::vector<uint8_t> someBytes { 12, 14, 15, 17 };
   auto                       data_up = std::make_shared<std::vector<uint8_t>>( someBytes );

   EXPECT_CALL( *mockMessagePtr, getData() ).Times( 2 ).WillRepeatedly( Return( data_up ) );

   auto my_message = std::make_shared<ukernel::Message>();

   ASSERT_NE( nullptr, my_message );
   my_message = std::move( mockMessagePtr );

   // handler
   engine::MultipleReadDataByIDHandler handler;

   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->onMultipleDidResponseMethod( handler, my_message ) );
   mockMessagePtr.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID onMultipleDidResponseMethod, workItems is not empty, DIA_C_UDS_RDID_HEADER_SIZE < item->m_Response.size() -> false
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, onMultipleDidResponseMethod_workItems_notEmpty_1 )
{
   // message
   mockMessagePtr = std::make_shared<MockMessage>();
   ASSERT_NE( nullptr, mockMessagePtr );
   EXPECT_CALL( *mockMessagePtr, getDataU8( 0U ) ).Times( 1 ).WillOnce( Return( 0x22U ) );

   const std::vector<uint8_t> someBytes { 12, 14, 15, 17 };
   auto                       data_up = std::make_shared<std::vector<uint8_t>>( someBytes );

   EXPECT_CALL( *mockMessagePtr, getData() ).Times( 2 ).WillRepeatedly( Return( data_up ) );

   auto my_message = std::make_shared<ukernel::Message>();

   ASSERT_NE( nullptr, my_message );
   my_message = std::move( mockMessagePtr );

   // handler
   MockMultipleReadDataByIDHandler mock_handler;

   mock_handler.addProcessedWorkItem( 0x03 );
   mock_handler.addProcessedWorkItem( 0x04 );

   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->onMultipleDidResponseMethod( mock_handler, my_message ) );
   mockMessagePtr.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID onMultipleDidResponseMethod, workItems is not empty, DIA_C_UDS_RDID_HEADER_SIZE < item->m_Response.size() -> true
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, onMultipleDidResponseMethod_workItems_notEmpty_2 )
{
   // message
   mockMessagePtr = std::make_shared<MockMessage>();
   ASSERT_NE( nullptr, mockMessagePtr );
   EXPECT_CALL( *mockMessagePtr, getDataU8( 0U ) ).Times( 1 ).WillOnce( Return( 0x22U ) );

   const std::vector<uint8_t> someBytes { 12, 14, 15, 17 };
   auto                       data_up = std::make_shared<std::vector<uint8_t>>( someBytes );

   EXPECT_CALL( *mockMessagePtr, getData() ).Times( 2 ).WillRepeatedly( Return( data_up ) );

   auto my_message = std::make_shared<ukernel::Message>();

   ASSERT_NE( nullptr, my_message );
   my_message = std::move( mockMessagePtr );

   // handler
   MockMultipleReadDataByIDHandler mock_handler;
   std::vector<uint8_t>            response1 { 0x02, 0x04, 0x01, 0x05 };
   std::vector<uint8_t>            response2 { 0x02, 0x04 };

   mock_handler.addProcessedWorkItem( 0x31, response1 );
   mock_handler.addProcessedWorkItem( 0x24, response2 );

   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->onMultipleDidResponseMethod( mock_handler, my_message ) );
   mockMessagePtr.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID onMultipleDidResponseMethod, with CookieSet
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, onMultipleDidResponseMethod_cookieSet_success )
{
   // message
   std::vector<uint8_t> data = { 0x01U, 0x02U, 0x03U };
   ukernel::Message     msg1( std::make_shared<ByteBuffer>( data ) );

   msg1.setCookie( 25 );
   msg1.setPropertyBool( "flag", true );
   msg1.setProtocol( "UDS" );

   auto msg_sp = std::make_shared<ukernel::Message>( msg1 );

   // handler
   engine::MultipleReadDataByIDHandler handler;

   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->onMultipleDidResponseMethod( handler, msg_sp ) );

   dia::engine::MockEngineManager* mock_engineManager = static_cast<engine::MockEngineManager*>( dia::engine::getInstanceOfEngineManager() );

   ASSERT_NE( nullptr, mock_engineManager );

   EXPECT_CALL( *mock_engineManager, postEvent( _ ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );

   //postEvent returns failed
   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->onMultipleDidResponseMethod( handler, msg_sp ) );

   mock_engineManager = nullptr;
   dia::engine::releaseInstanceOfEngineManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID onMultipleDidResponseMethod, engine::getInstanceOfEngineManager() return nullptr
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTDefaultCollectionStrategyDID, onMultipleDidResponseMethod_getInstaceOfEngineManager_nullptr )
{
   auto msg_sp = std::make_shared<ukernel::Message>();

   engine::MultipleReadDataByIDHandler handler;

   bool useMockSingleton_orig         = engine::MockEngineManager::useMockSingleton;
   bool preventSingletonCreation_orig = engine::MockEngineManager::preventSingletonCreation;

   engine::MockEngineManager::useMockSingleton         = true;
   engine::MockEngineManager::preventSingletonCreation = true;

   EXPECT_EQ( DIA_SUCCESS, m_DefaultCollectionStrategyDID->onMultipleDidResponseMethod( handler, msg_sp ) );

   engine::MockEngineManager::preventSingletonCreation = preventSingletonCreation_orig;
   engine::MockEngineManager::useMockSingleton         = useMockSingleton_orig;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test DefaultCollectionStrategyDID onMultipleDidResponseMethodImpl
///
/// Expected result:
///

TEST_F( UTDefaultCollectionStrategyDID, onMultipleDidResponseMethodImpl )
{
   std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem> dids {};

   m_DefaultCollectionStrategyDID->onMultipleDidResponseMethodImpl( std::move( dids ) );
}

} // namespace roe

} // namespace dia
