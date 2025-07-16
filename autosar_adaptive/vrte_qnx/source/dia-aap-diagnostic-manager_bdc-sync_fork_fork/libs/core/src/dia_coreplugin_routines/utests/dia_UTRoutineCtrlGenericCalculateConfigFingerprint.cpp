/**
 * \file
 *
 * \brief     UT for RoutineCtrlGenericCalculateConfigFingerprint
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_RoutineCtrlGenericCalculateConfigFingerprint.h>
#include <dia_routines.h>
#include <dia_MockPropertyManager.h>
#include <dia_ByteBuffer.h>
#include <dia_Message.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <string>

using namespace ::testing;

namespace dia {

namespace routines {

class UTRoutineCtrlGenericCalculateConfigFingerprint
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

tDiaResult fakePropertyGenericCalculateConfigFingerprint( uint32_t /*propID*/, std::vector<uint8_t>& f_propValue )
{
   f_propValue.push_back( 1U );

   return DIA_SUCCESS;
}

/// Description:
///    Test for constructor 1
///
/// Expected result:
///    compilable, no crash
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_constructor_1_ok )
{
   uint16_t const                               udsId { 1234U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId );
}

/// Description:
///    Test for constructor 2
///
/// Expected result:
///    compilable, no crash
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_constructor_2_ok )
{
   uint16_t const                               udsId { 1234U };
   props::dia_FingerprintInfo const             fingerprintInfo { 12U, 34U };
   props::dia_FingerprintInfo const             fingerprintData[] { fingerprintInfo };
   uint16_t const                               numOfInfo { 1U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId, fingerprintData, numOfInfo );
}

/// Description:
///    Test for constructor 2 with empty fingerprint data
///
/// Expected result:
///    compilable, no crash, coverage of else-case
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_constructor_2_failed_numOfInfoIsZero )
{
   uint16_t const                               udsId { 1234U };
   props::dia_FingerprintInfo const             fingerprintData[1U] {};
   uint16_t const                               numOfInfo { 0U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId, fingerprintData, numOfInfo );
}

/// Description:
///    Test for start() with empty Fingerprint-Repo
///
/// Expected result:
///    call of start() returns DIA_FAILED
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_start_emptyFingerprintRepo_failed )
{
   uint16_t const                               udsId { 1234U };
   props::dia_FingerprintInfo const             fingerprintData[1U] {};
   uint16_t const                               numOfInfo { 0U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId, fingerprintData, numOfInfo );

   props::MockPropertyManager* mockPropertyManager_p { (props::MockPropertyManager*) props::getInstanceOfPropertyManager() };

   ASSERT_NE( nullptr, mockPropertyManager_p );

   std::vector<uint8_t> dummyParams;            // not used in start()
   uint8_t              dummyTimerValue { 0U }; // not used in start()

   EXPECT_EQ( DIA_FAILED, testObject.start( dummyParams, dummyTimerValue, nullptr ) );

   props::releaseInstanceOfPropertyManager();
}

/// Description:
///    Test for start() returns failed because of start Reading configuration item has failed
///
/// Expected result:
///    call of start() returns DIA_FAILED
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_start_FingerprintRepoOneElement_StartReadingHashHasFailed_failed )
{
   uint16_t const                               udsId { 1234U };
   props::dia_FingerprintInfo const             fingerprintInfo { 12U, 34U };
   props::dia_FingerprintInfo const             fingerprintData[] { fingerprintInfo };
   uint16_t const                               numOfInfo { 1U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId, fingerprintData, numOfInfo );

   props::MockPropertyManager* mockPropertyManager_p { (props::MockPropertyManager*) props::getInstanceOfPropertyManager() };

   EXPECT_CALL( *mockPropertyManager_p, getProperty( An<uint32_t>(), An<std::vector<uint8_t>&>() ) ).WillOnce( Return( DIA_FAILED ) );

   std::vector<uint8_t> dummyParams;            // not used in start()
   uint8_t              dummyTimerValue { 0U }; // not used in start()

   EXPECT_EQ( DIA_FAILED, testObject.start( dummyParams, dummyTimerValue, nullptr ) );

   props::releaseInstanceOfPropertyManager();
}


class RoutineCtrlGenericCalculateConfigFingerprintAdapter
   : public RoutineCtrlGenericCalculateConfigFingerprint
{
public:
   RoutineCtrlGenericCalculateConfigFingerprintAdapter( std::string const& name, uint16_t udsID, props::dia_FingerprintInfo const fingerprintData[], uint16_t const numOfInfo )
      : RoutineCtrlGenericCalculateConfigFingerprint( name, udsID, fingerprintData, numOfInfo )
   {
   }

   std::shared_ptr<ukernel::Message> getMessage()
   {
      return m_message_sp;
   }
};

/// Description:
///    Test for start() successfully
///
/// Expected result:
///    call of start() returns DIA_SUCCESS
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_start_FingerprintRepoOneElement_ok )
{
   uint16_t const                                      udsId { 1234U };
   props::dia_FingerprintInfo const                    fingerprintInfo { 12U, 0U };
   props::dia_FingerprintInfo const                    fingerprintData[] { fingerprintInfo };
   uint16_t const                                      numOfInfo { 1U };
   RoutineCtrlGenericCalculateConfigFingerprintAdapter testObject( "testobject", udsId, fingerprintData, numOfInfo );

   props::MockPropertyManager* mockPropertyManager_p { (props::MockPropertyManager*) props::getInstanceOfPropertyManager() };

   EXPECT_CALL( *mockPropertyManager_p, getProperty( An<uint32_t>(), An<std::vector<uint8_t>&>() ) ).WillOnce( Invoke( fakePropertyGenericCalculateConfigFingerprint ) );

   std::vector<uint8_t> dummyParams;            // not used in start()
   uint8_t              dummyTimerValue { 0U }; // not used in start()

   std::vector<uint8_t>                 vec { 0x01U, 0x02U, 0x03U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( vec ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   message_sp->setPropertyBool( "Test", true );

   EXPECT_EQ( DIA_SUCCESS, testObject.start( dummyParams, dummyTimerValue, message_sp ) );

   // check that message pointer was stored
   EXPECT_EQ( message_sp, testObject.getMessage() );

   props::releaseInstanceOfPropertyManager();
}

/// Description:
///    Test for requestResult()
///
/// Expected result:
///    returns DIA_SUCCESS
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_requestResult_ok )
{
   uint16_t const                               udsId { 1234U };
   props::dia_FingerprintInfo const             fingerprintInfo { 12U, 0U };
   props::dia_FingerprintInfo const             fingerprintData[] { fingerprintInfo };
   uint16_t const                               numOfInfo { 1U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId, fingerprintData, numOfInfo );

   std::vector<uint8_t> results;

   EXPECT_EQ( DIA_SUCCESS, testObject.requestResult( results ) );
   ASSERT_EQ( 1, results.size() );
   EXPECT_EQ( 0xFFu, results[0] );
}

/// Description:
///    Test for vOnServiceTimeout()
///
/// Expected result:
///    compilable, no crash, coverage
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_vOnServiceTimeout_ok )
{
   uint16_t const                               udsId { 1234U };
   props::dia_FingerprintInfo const             fingerprintInfo { 12U, 0U };
   props::dia_FingerprintInfo const             fingerprintData[] { fingerprintInfo };
   uint16_t const                               numOfInfo { 1U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId, fingerprintData, numOfInfo );

   testObject.vOnServiceTimeout();
}

/// Description:
///    Test for loadFingerprintInfo()
///
/// Expected result:
///    returns DIA_SUCCESS
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_loadFingerprintInfo_ok )
{
   uint16_t const                               udsId { 1234U };
   props::dia_FingerprintInfo const             fingerprintInfo { 12U, 0U };
   props::dia_FingerprintInfo const             fingerprintData[] { fingerprintInfo };
   uint16_t const                               numOfInfo { 1U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId, fingerprintData, numOfInfo );

   EXPECT_EQ( DIA_SUCCESS, testObject.loadFingerprintInfo( fingerprintData, numOfInfo ) );
}

/// Description:
///    Test for loadFingerprintInfo() (failed)
///
/// Expected result:
///    returns DIA_FAILED
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_loadFingerprintInfo_failed )
{
   uint16_t const                               udsId { 1234U };
   props::dia_FingerprintInfo const             fingerprintInfo { 12U, 0U };
   props::dia_FingerprintInfo const             fingerprintData[] { fingerprintInfo };
   uint16_t const                               numOfInfo { 1U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId, fingerprintData, numOfInfo );

   props::dia_FingerprintInfo const fingerprintData_empty[1U] {};
   uint16_t const                   numOfInfo_empty { 0U };

   EXPECT_EQ( DIA_FAILED, testObject.loadFingerprintInfo( fingerprintData_empty, numOfInfo_empty ) );
}

/// Description:
///    Test for getErrorCode()
///
/// Expected result:
///    returns DIA_SUCCESS
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_getErrorCode )
{
   uint16_t const                               udsId { 1234U };
   props::dia_FingerprintInfo const             fingerprintInfo { 12U, 0U };
   props::dia_FingerprintInfo const             fingerprintData[] { fingerprintInfo };
   uint16_t const                               numOfInfo { 1U };
   RoutineCtrlGenericCalculateConfigFingerprint testObject( "testobject", udsId, fingerprintData, numOfInfo );

   EXPECT_EQ( DIA_SUCCESS, testObject.getErrorCode() );
}

} //namespace routines

} //namespace dia
