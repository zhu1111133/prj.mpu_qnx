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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_RoutineCtrlGenericCalculateConfigFingerprint.h>
#include <dia_routines.h>
#include <string>
#include <dia_MockPropertyManager.h>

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

tDiaResult fakePropertyGenericCalculateConfigFingerprint( uint32_t /*propID*/, std::vector<uint8_t>& propValue )
{
   propValue.push_back( 1u );

   return DIA_SUCCESS;
}

/// Description:
///    Test for constructor 1
///
/// Expected result:
///    compilable, no crash
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_constructor_1_ok )
{
   uint16_t const                               udsId { 1234u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId );
}

/// Description:
///    Test for constructor 2
///
/// Expected result:
///    compilable, no crash
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_constructor_2_ok )
{
   uint16_t const                               udsId { 1234u };
   props::dia_FingerprintInfo const             l_FingerprintInfo { 12u, 34u };
   props::dia_FingerprintInfo const             fingerprintData[] { l_FingerprintInfo };
   uint16_t const                               numOfInfo { 1u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId, fingerprintData, numOfInfo );
}

/// Description:
///    Test for constructor 2 with empty fingerprint data
///
/// Expected result:
///    compilable, no crash, coverage of else-case
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_constructor_2_failed_numOfInfoIsZero )
{
   uint16_t const                               udsId { 1234u };
   props::dia_FingerprintInfo const             fingerprintData[] {};
   uint16_t const                               numOfInfo { 0u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId, fingerprintData, numOfInfo );
}

/// Description:
///    Test for start() with empty Fingerprint-Repo
///
/// Expected result:
///    call of start() returns DIA_FAILED
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_start_emptyFingerprintRepo_failed )
{
   uint16_t const                               udsId { 1234u };
   props::dia_FingerprintInfo const             fingerprintData[] {};
   uint16_t const                               numOfInfo { 0u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId, fingerprintData, numOfInfo );

   props::MockPropertyManager* pMockPropertyManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();

   ASSERT_NE( nullptr, pMockPropertyManager );

   std::vector<uint8_t> l_DummyParams;            // not used in start()
   uint8_t              l_DummyTimerValue { 0U }; // not used in start()

   EXPECT_EQ( DIA_FAILED, l_TestObject.start( l_DummyParams, l_DummyTimerValue ) );

   props::releaseInstanceOfPropertyManager();
}

/// Description:
///    Test for start() returns failed because of start Reading configuration item has failed
///
/// Expected result:
///    call of start() returns DIA_FAILED
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_start_FingerprintRepoOneElement_StartReadingHashHasFailed_failed )
{
   uint16_t const                               udsId { 1234u };
   props::dia_FingerprintInfo const             l_FingerprintInfo { 12u, 34u };
   props::dia_FingerprintInfo const             fingerprintData[] { l_FingerprintInfo };
   uint16_t const                               numOfInfo { 1u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId, fingerprintData, numOfInfo );

   props::MockPropertyManager* l_MockPropertyManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();

   EXPECT_CALL( *l_MockPropertyManager, getProperty( An<uint32_t>(), An<std::vector<uint8_t>&>() ) ).WillOnce( Return( DIA_FAILED ) );

   std::vector<uint8_t> l_DummyParams;            // not used in start()
   uint8_t              l_DummyTimerValue { 0U }; // not used in start()

   EXPECT_EQ( DIA_FAILED, l_TestObject.start( l_DummyParams, l_DummyTimerValue ) );

   props::releaseInstanceOfPropertyManager();
}

/// Description:
///    Test for start() successfully
///
/// Expected result:
///    call of start() returns DIA_SUCCESS
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_start_FingerprintRepoOneElement_ok )
{
   uint16_t const                               udsId { 1234u };
   props::dia_FingerprintInfo const             l_FingerprintInfo { 12u, 0u };
   props::dia_FingerprintInfo const             fingerprintData[] { l_FingerprintInfo };
   uint16_t const                               numOfInfo { 1u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId, fingerprintData, numOfInfo );

   props::MockPropertyManager* l_MockPropertyManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();

   EXPECT_CALL( *l_MockPropertyManager, getProperty( An<uint32_t>(), An<std::vector<uint8_t>&>() ) ).WillOnce( Invoke( fakePropertyGenericCalculateConfigFingerprint ) );

   std::vector<uint8_t> l_DummyParams;            // not used in start()
   uint8_t              l_DummyTimerValue { 0U }; // not used in start()

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.start( l_DummyParams, l_DummyTimerValue ) );

   props::releaseInstanceOfPropertyManager();
}

/// Description:
///    Test for requestResult()
///
/// Expected result:
///    returns DIA_SUCCESS
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_requestResult_ok )
{
   uint16_t const                               udsId { 1234u };
   props::dia_FingerprintInfo const             l_FingerprintInfo { 12u, 0u };
   props::dia_FingerprintInfo const             fingerprintData[] { l_FingerprintInfo };
   uint16_t const                               numOfInfo { 1u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId, fingerprintData, numOfInfo );

   std::vector<uint8_t> l_Results;

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.requestResult( l_Results ) );
   ASSERT_EQ( 1, l_Results.size() );
   EXPECT_EQ( 0xFFu, l_Results[0] );
}

/// Description:
///    Test for vOnServiceTimeout()
///
/// Expected result:
///    compilable, no crash, coverage
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_vOnServiceTimeout_ok )
{
   uint16_t const                               udsId { 1234u };
   props::dia_FingerprintInfo const             l_FingerprintInfo { 12u, 0u };
   props::dia_FingerprintInfo const             fingerprintData[] { l_FingerprintInfo };
   uint16_t const                               numOfInfo { 1u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId, fingerprintData, numOfInfo );

   l_TestObject.vOnServiceTimeout();
}

/// Description:
///    Test for loadFingerprintInfo()
///
/// Expected result:
///    returns DIA_SUCCESS
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_loadFingerprintInfo_ok )
{
   uint16_t const                               udsId { 1234u };
   props::dia_FingerprintInfo const             l_FingerprintInfo { 12u, 0u };
   props::dia_FingerprintInfo const             fingerprintData[] { l_FingerprintInfo };
   uint16_t const                               numOfInfo { 1u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId, fingerprintData, numOfInfo );

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.loadFingerprintInfo( fingerprintData, numOfInfo ) );
}

/// Description:
///    Test for loadFingerprintInfo() (failed)
///
/// Expected result:
///    returns DIA_FAILED
TEST_F( UTRoutineCtrlGenericCalculateConfigFingerprint, test_loadFingerprintInfo_failed )
{
   uint16_t const                               udsId { 1234u };
   props::dia_FingerprintInfo const             l_FingerprintInfo { 12u, 0u };
   props::dia_FingerprintInfo const             fingerprintData[] { l_FingerprintInfo };
   uint16_t const                               numOfInfo { 1u };
   RoutineCtrlGenericCalculateConfigFingerprint l_TestObject( "testobject", udsId, fingerprintData, numOfInfo );

   props::dia_FingerprintInfo const fingerprintData_empty[] {};
   uint16_t const                   numOfInfo_empty { 0u };

   EXPECT_EQ( DIA_FAILED, l_TestObject.loadFingerprintInfo( fingerprintData_empty, numOfInfo_empty ) );
}

} //namespace routines

} //namespace dia
