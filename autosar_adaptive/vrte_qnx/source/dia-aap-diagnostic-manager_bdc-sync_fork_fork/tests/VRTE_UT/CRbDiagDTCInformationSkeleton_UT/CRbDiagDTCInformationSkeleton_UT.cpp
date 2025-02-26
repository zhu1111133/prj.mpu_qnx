//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::Test;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::Invoke;
using ::testing::Mock;

#include <dia_InterfaceManager.h>
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagDTCInformationSkeleton.h>
#undef private

bool glb_SetInterfaceResultFail { false };
bool glb_SetInterfaceListenerFail { false };

namespace dia {

DemInterfaceMock* DemInterfaceMock::instance = nullptr;

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common;

class CRbDiagDTCInformationSkeleton_UT
   : public Test
{
public:
   virtual ~CRbDiagDTCInformationSkeleton_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      std::string           memName { "memory" };
      uint16_t              memID { 0x0001U };
      std::vector<uint32_t> DTCs { 0x123456U, 0xabcdefU };

      m_dtcInfoSkeleton = new CRbDiagDTCInformationSkeleton( memName, memID, DTCs );
      ASSERT_NE( nullptr, m_dtcInfoSkeleton );

      ukernel::queryInterface<IDem>( &m_Dem_p );
      ASSERT_NE( nullptr, m_Dem_p );
   }

   virtual void TearDown()
   {
      DemInterfaceMock::deleteInstanceDemInterface();
      delete m_dtcInfoSkeleton;
   }

   CRbDiagDTCInformationSkeleton* m_dtcInfoSkeleton;
   IDem*                          m_Dem_p { nullptr };
};

/// Description:
///    Call constructor on this Plugin.
///
/// Expected result:
///    CRbDiagDTCInformationSkeleton class members are properly initialized.
TEST_F( CRbDiagDTCInformationSkeleton_UT, constructor )
{
   // constructor is called
   ASSERT_EQ( 0x0001U, m_dtcInfoSkeleton->m_memID );
   ASSERT_EQ( 2U, m_dtcInfoSkeleton->m_DTCs.size() );
}

/// Description:
///    Call updateDTCStatus on this Plugin.
///
/// Expected result:
///    postGetStatusByDtc() is called once foreach DTC.
///    m_DTCs have DTCStatus that value is set by vOnGetStatusByDTCResult().
TEST_F( CRbDiagDTCInformationSkeleton_UT, updateDTCStatus )
{
   auto iter1 { m_dtcInfoSkeleton->m_DTCs.find( 0x123456U ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter1 );
   ASSERT_EQ( 0x50U, iter1->second );

   auto iter2 { m_dtcInfoSkeleton->m_DTCs.find( 0xabcdefU ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter2 );
   ASSERT_EQ( 0x50U, iter2->second );

   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0x123456U ) ).Times( 1 )
   .WillOnce( DoAll( Invoke( [this]()
               {
                  m_dtcInfoSkeleton->vOnGetStatusByDTCResult( 0x0001U, 0x123456U, 0x34U );
               } ), Return( DIA_SUCCESS ) ) );
   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0xabcdefU ) ).Times( 1 )
   .WillOnce( DoAll( Invoke( [this]()
               {
                  m_dtcInfoSkeleton->vOnGetStatusByDTCResult( 0x0001U, 0xabcdefU, 0x56U );
               } ), Return( DIA_SUCCESS ) ) );

   // call updateDTCStatus
   m_dtcInfoSkeleton->updateDTCStatus();

   auto iter3 { m_dtcInfoSkeleton->m_DTCs.find( 0x123456U ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter3 );
   ASSERT_EQ( 0x34U, iter3->second );

   auto iter4 { m_dtcInfoSkeleton->m_DTCs.find( 0xabcdefU ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter4 );
   ASSERT_EQ( 0x56U, iter4->second );
}

/// Description:
///    Call Clear on this Plugin with fail on queryInterface.
///
/// Expected result:
///    clearDTC() is not called.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kFailed).
TEST_F( CRbDiagDTCInformationSkeleton_UT, Clear_queryInterface_failed )
{
   // queryInterface returns nullptr
   glb_SetInterfaceResultFail = true;

   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up.get() );

   std::vector<uint16_t> memId { 0x0001U };

   EXPECT_CALL( *( m_Dem_p ), clearDTC( memId, 0xabcdefU ) ).Times( 0U );

   // call Clear
   auto future = m_dtcInfoSkeleton->Clear( 0xabcdefU );
   auto result = future.GetResult();

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kFailed, result.Value().f_applicationErrorSet );

   glb_SetInterfaceResultFail = false;
}

/// Description:
///    Call Clear on this Plugin with fail on setInterfaceListener.
///
/// Expected result:
///    clearDTC() is not called.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kFailed).
TEST_F( CRbDiagDTCInformationSkeleton_UT, Clear_setInterfaceListener_failed )
{
   // setInterfaceListener returns nullptr
   glb_SetInterfaceListenerFail = true;

   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up.get() );

   std::vector<uint16_t> memId { 0x0001U };

   EXPECT_CALL( *( m_Dem_p ), clearDTC( memId, 0xabcdefU ) ).Times( 0U );

   // call Clear
   auto future = m_dtcInfoSkeleton->Clear( 0xabcdefU );
   auto result = future.GetResult();

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kFailed, result.Value().f_applicationErrorSet );

   glb_SetInterfaceListenerFail = false;
}

/// Description:
///    Call Clear on this Plugin with failed on clearDTC.
///
/// Expected result:
///    clearDTC() is called.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kFailed).
TEST_F( CRbDiagDTCInformationSkeleton_UT, Clear_clearDTC_failed )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up.get() );

   std::vector<uint16_t> memId { 0x0001U };

   EXPECT_CALL( *( m_Dem_p ), clearDTC( memId, 0xabcdefU ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   // call Clear
   auto future = m_dtcInfoSkeleton->Clear( 0xabcdefU );
   auto result = future.GetResult();

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kFailed, result.Value().f_applicationErrorSet );
}

/// Description:
///    Call Clear on this Plugin with failed on clearDTC.
///
/// Expected result:
///    clearDTC() is called.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kNoError).
TEST_F( CRbDiagDTCInformationSkeleton_UT, Clear_clearDTC_success )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up.get() );

   std::vector<uint16_t> memId { 0x0001U };

   EXPECT_CALL( *( m_Dem_p ), clearDTC( memId, 0xabcdefU ) ).Times( 1U )
   .WillOnce( DoAll( Invoke( [this]()
               {
                  m_dtcInfoSkeleton->vOnClearResult();
               } ), Return( DIA_SUCCESS ) ) );

   // call Clear
   auto future = m_dtcInfoSkeleton->Clear( 0xabcdefU );
   auto result = future.GetResult();

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kNoError, result.Value().f_applicationErrorSet );
}

/// Description:
///    Call vOnClearError on this Plugin
///
/// Expected result:
///    vOnClearError( DIA_E_OUT_OF_RANGE ) is called.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kWrongDtc).
TEST_F( CRbDiagDTCInformationSkeleton_UT, vOnClearError_out_of_range )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up.get() );

   m_dtcInfoSkeleton->m_promiseClear_up = std::make_unique<ara::core::Promise<OutputClear>>();
   ASSERT_NE( nullptr, m_dtcInfoSkeleton->m_promiseClear_up );

   // call vOnClearError
   ( void ) m_dtcInfoSkeleton->vOnClearError( DIA_E_OUT_OF_RANGE );

   auto future = m_dtcInfoSkeleton->m_promiseClear_up->get_future();
   auto result = future.GetResult();

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kWrongDtc, result.Value().f_applicationErrorSet );

   m_dtcInfoSkeleton->m_promiseClear_up.reset();
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up );
}

/// Description:
///    Call vOnClearError on this Plugin
///
/// Expected result:
///    vOnClearError( DIA_FAILED ) is called.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kMemoryError).
TEST_F( CRbDiagDTCInformationSkeleton_UT, vOnClearError_failed )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up.get() );

   m_dtcInfoSkeleton->m_promiseClear_up = std::make_unique<ara::core::Promise<OutputClear>>();
   ASSERT_NE( nullptr, m_dtcInfoSkeleton->m_promiseClear_up );

   // call vOnClearError
   ( void ) m_dtcInfoSkeleton->vOnClearError( DIA_FAILED );

   auto future = m_dtcInfoSkeleton->m_promiseClear_up->get_future();
   auto result = future.GetResult();

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kMemoryError, result.Value().f_applicationErrorSet );

   m_dtcInfoSkeleton->m_promiseClear_up.reset();
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up );
}

/// Description:
///    Call vOnClearError on this Plugin
///
/// Expected result:
///    vOnClearError( DIA_FAILED ) is called.
///    result ( void ) m_promiseClear_up is null
TEST_F( CRbDiagDTCInformationSkeleton_UT, vOnClearError_nullptr )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up.get() );

   // call vOnClearError
   ( void ) m_dtcInfoSkeleton->vOnClearError( DIA_FAILED );
}

/// Description:
///    Call vOnClearResult on this Plugin
///
/// Expected result:
///    vOnClearResult() is called.
///    result ( void ) m_promiseClear_up is null
TEST_F( CRbDiagDTCInformationSkeleton_UT, vOnClearResult_nullptr )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up.get() );

   // call vOnClearResult
   ( void ) m_dtcInfoSkeleton->vOnClearResult();
}

/// Description:
///    Call vOnClearResult on this Plugin
///
/// Expected result:
///    vOnClearResult() is called.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kNoError).
TEST_F( CRbDiagDTCInformationSkeleton_UT, vOnClearResult_success )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up.get() );

   m_dtcInfoSkeleton->m_promiseClear_up = std::make_unique<ara::core::Promise<OutputClear>>();
   ASSERT_NE( nullptr, m_dtcInfoSkeleton->m_promiseClear_up );

   // call vOnClearResult
   ( void ) m_dtcInfoSkeleton->vOnClearResult();

   auto future = m_dtcInfoSkeleton->m_promiseClear_up->get_future();
   auto result = future.GetResult();

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kNoError, result.Value().f_applicationErrorSet );

   m_dtcInfoSkeleton->m_promiseClear_up.reset();
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promiseClear_up );
}

/// Description:
///    Call getInstanceId on this Plugin.
///
/// Expected result:
///    return m_instanceId.
TEST_F( CRbDiagDTCInformationSkeleton_UT, getInstanceId )
{
   ASSERT_STREQ( "memory", m_dtcInfoSkeleton->getInstanceId().c_str() );
}

/// Description:
///    Call updateDTCStatus on this Plugin with failedGetCurrentStatus.
///
/// Expected result:
///    postGetStatusByDtc() is called once foreach DTC.
///    m_DTCs have DTCStatus that value is set by vOnGetStatusByDTCResult().
TEST_F( CRbDiagDTCInformationSkeleton_UT, updateDTCStatus_failedGetCurrentStatus )
{
   auto iter1 { m_dtcInfoSkeleton->m_DTCs.find( 0x123456U ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter1 );
   ASSERT_EQ( 0x50U, iter1->second );

   auto iter2 { m_dtcInfoSkeleton->m_DTCs.find( 0xabcdefU ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter2 );
   ASSERT_EQ( 0x50U, iter2->second );

   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0x123456U ) ).Times( 1 )
   .WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0xabcdefU ) ).Times( 1 )
   .WillOnce( DoAll( Invoke( [this]()
               {
                  m_dtcInfoSkeleton->vOnGetStatusByDTCResult( 0x0001U, 0xabcdefU, 0x56U );
               } ), Return( DIA_SUCCESS ) ) );

   // call updateDTCStatus
   m_dtcInfoSkeleton->updateDTCStatus();

   // check DTC status
   auto iter3 { m_dtcInfoSkeleton->m_DTCs.find( 0x123456U ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter3 );
   ASSERT_EQ( 0x50U, iter3->second ); // not changed

   auto iter4 { m_dtcInfoSkeleton->m_DTCs.find( 0xabcdefU ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter4 );
   ASSERT_EQ( 0x56U, iter4->second ); // changed
}

/// Description:
///    Call GetCurrentStatus on this Plugin.
///
/// Expected result:
///    postGetStatusByDtc() is called once.
///    Test functions result(future) HasValue is true.
///    result(future) Value is DTCStatus that value is set by vOnGetStatusByDTCResult().
TEST_F( CRbDiagDTCInformationSkeleton_UT, GetCurrentStatus_success )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0xabcdefU ) ).Times( 1 )
   .WillOnce( DoAll( Invoke( [this]()
               {
                  m_dtcInfoSkeleton->vOnGetStatusByDTCResult( 0x0001U, 0xabcdefU, 0x5BU );
               } ), Return( DIA_SUCCESS ) ) );

   // call GetCurrentStatus
   auto future { m_dtcInfoSkeleton->GetCurrentStatus( 0xabcdefU ) };
   auto result { future.GetResult() };

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( 0x5BU, result.Value().f_udsDTCStatusByte );
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );
}

/// Description:
///    Call GetCurrentStatus on this Plugin with failedQueryInterface.
///
/// Expected result:
///    postGetStatusByDtc() is not called.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kGenericError).
TEST_F( CRbDiagDTCInformationSkeleton_UT, GetCurrentStatus_failedQueryInterface )
{
   // queryInterface returns nullptr
   glb_SetInterfaceResultFail = true;

   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0xabcdefU ) ).Times( 0 );

   // call GetCurrentStatus
   auto future { m_dtcInfoSkeleton->GetCurrentStatus( 0xabcdefU ) };
   auto result { future.GetResult() };

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kGenericError, result.Value().f_applicationErrorSet );
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   glb_SetInterfaceResultFail = false;
}

/// Description:
///    Call GetCurrentStatus on this Plugin with failedQueryInterface.
///
/// Expected result:
///    postGetStatusByDtc() is not called.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kGenericError).
TEST_F( CRbDiagDTCInformationSkeleton_UT, GetCurrentStatus_failedsetInterfaceListener )
{
   // setInterfaceListener returns nullptr
   glb_SetInterfaceListenerFail = true;

   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0xabcdefU ) ).Times( 0 );

   // call GetCurrentStatus
   auto future { m_dtcInfoSkeleton->GetCurrentStatus( 0xabcdefU ) };
   auto result { future.GetResult() };

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kGenericError, result.Value().f_applicationErrorSet );
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   glb_SetInterfaceListenerFail = false;
}

/// Description:
///    Call GetCurrentStatus on this Plugin with failedGetStatusByDTC.
///
/// Expected result:
///    postGetStatusByDtc() is called once.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kNoSuchDTC).
TEST_F( CRbDiagDTCInformationSkeleton_UT, GetCurrentStatus_failedGetStatusByDTC )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   // return DIA_FAILED
   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0xabcdefU ) ).Times( 1 )
   .WillOnce( Return( DIA_FAILED ) );

   // call GetCurrentStatus
   auto future { m_dtcInfoSkeleton->GetCurrentStatus( 0xabcdefU ) };
   auto result { future.GetResult() };

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kNoSuchDTC, result.Value().f_applicationErrorSet );
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );
}

/// Description:
///    Call GetCurrentStatus on this Plugin with timeoutGetStatusByDTC
///
/// Expected result:
///    postGetStatusByDtc() is called once.
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kNoSuchDTC).
TEST_F( CRbDiagDTCInformationSkeleton_UT, GetCurrentStatus_timeoutGetStatusByDTC )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   // no call vOnGetStatusByDTCResult
   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0xabcdefU ) ).Times( 1 )
   .WillOnce( Return( DIA_SUCCESS ) );

   // call GetCurrentStatus
   auto future { m_dtcInfoSkeleton->GetCurrentStatus( 0xabcdefU ) };
   auto result { future.GetResult() };

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kNoSuchDTC, result.Value().f_applicationErrorSet );
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );
}

/// Description:
///    Call vOnGetStatusByDTCResult on this Plugin with invalid memID condition.
///
/// Expected result:
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kNoSuchDTC).
TEST_F( CRbDiagDTCInformationSkeleton_UT, vOnGetStatusByDTCResult_invalidMemID )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0xabcdefU ) ).Times( 1 )
   .WillOnce( DoAll( Invoke( [this]()
               {
                  m_dtcInfoSkeleton->vOnGetStatusByDTCResult( 0x0005U, 0xabcdefU, 0x5BU );   // wrong memID
               } ), Return( DIA_SUCCESS ) ) );

   // call vOnGetStatusByDTCResult (using GetCurrentStatus)
   auto future { m_dtcInfoSkeleton->GetCurrentStatus( 0xabcdefU ) };
   auto result { future.GetResult() };

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kNoSuchDTC, result.Value().f_applicationErrorSet );
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );
}

/// Description:
///    Call vOnGetStatusByDTCResult on this Plugin with invalid DTC condition.
///
/// Expected result:
///    Test functions result(future) HasValue is true.
///    result(future) Value is applicationErrorSet(Common::kNoSuchDTC).
TEST_F( CRbDiagDTCInformationSkeleton_UT, vOnGetStatusByDTCResult_invalidDTC )
{
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   EXPECT_CALL( *( m_Dem_p ), postGetStatusByDtc( 0x0001U, 0xabcdefU ) ).Times( 1 )
   .WillOnce( DoAll( Invoke( [this]()
               {
                  m_dtcInfoSkeleton->vOnGetStatusByDTCResult( 0x0001U, 0x123456U, 0x5BU );   // wrong DTC
               } ), Return( DIA_SUCCESS ) ) );

   // call vOnGetStatusByDTCResult (using GetCurrentStatus)
   auto future { m_dtcInfoSkeleton->GetCurrentStatus( 0xabcdefU ) };
   auto result { future.GetResult() };

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( Common::kNoSuchDTC, result.Value().f_applicationErrorSet );
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );
}

/// Description:
///    Call vOnGetStatusByDTCResult on this Plugin with invalid m_PromisePtr condition.
///
/// Expected result:
///    m_PromisePtr is still nullptr
TEST_F( CRbDiagDTCInformationSkeleton_UT, vOnGetStatusByDTCResult_invalidPromisePtr )
{
   ASSERT_EQ( 0x0001U, m_dtcInfoSkeleton->m_memID );
   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );   // mPromisePtr is null
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );

   // call vOnGetStatusByDTCResult
   m_dtcInfoSkeleton->vOnGetStatusByDTCResult( 0x0001U, 0x00000000U, 0x5BU );

   ASSERT_EQ( nullptr, m_dtcInfoSkeleton->m_promisePtr.lock() );
   ASSERT_EQ( 0U, m_dtcInfoSkeleton->m_queryDTC );
}

/// Description:
///    Call onDTCStatusChanged on this Plugin.
///
/// Expected result:
///    getDTC() is called once.
///    getStatus() is called once.
///    Allocate() is called once.
///    Send() is called once.
///    Stored DTC status(m_DTCs) are update
TEST_F( CRbDiagDTCInformationSkeleton_UT, onDTCStatusChanged )
{
   dia::dem::UDSStatus dtcStatus;

   dtcStatus.statusBits = 0x2f;
   std::shared_ptr<dia::dem::EventRecord>              record1 { std::make_shared<dia::dem::EventRecord>() };
   std::vector<std::shared_ptr<dia::dem::EventRecord>> changedRecords;

   changedRecords.push_back( record1 );

   auto iter1 { m_dtcInfoSkeleton->m_DTCs.find( 0x123456U ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter1 );
   ASSERT_EQ( 0x50U, iter1->second );

   auto iter2 { m_dtcInfoSkeleton->m_DTCs.find( 0xabcdefU ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter2 );
   ASSERT_EQ( 0x50U, iter2->second );

   EXPECT_CALL( *( record1 ), getDTC() ).Times( 1 ).WillOnce( Return( 0x123456U ) );
   EXPECT_CALL( *( record1 ), getStatus() ).Times( 1 ).WillOnce( Return( dtcStatus ) );
   auto pDTCStatus { m_dtcInfoSkeleton->m_dtcStatusChanged.utility() };

   EXPECT_CALL( m_dtcInfoSkeleton->m_dtcStatusChanged, Allocate() ).Times( 1 ).WillOnce( Return( pDTCStatus ) );
   std::shared_ptr<DTCStatusChangedType> pFuncArg;

   EXPECT_CALL( m_dtcInfoSkeleton->m_dtcStatusChanged, Send( _ ) ).Times( 1 ).WillOnce( ::testing::SaveArg<0>( &pFuncArg ) );

   // call onDTCStatusChanged
   m_dtcInfoSkeleton->onDTCStatusChanged( changedRecords );

   ASSERT_EQ( pFuncArg->m_dtc, 0x123456U );
   ASSERT_EQ( pFuncArg->m_udsDTCStatusByteOld, 0x50U );
   ASSERT_EQ( pFuncArg->m_udsDTCStatusByteNew, 0x2fU );

   auto iter3 { m_dtcInfoSkeleton->m_DTCs.find( 0x123456U ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter3 );
   ASSERT_EQ( 0x2fU, iter3->second ); // change

   auto iter4 { m_dtcInfoSkeleton->m_DTCs.find( 0xabcdefU ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter4 );
   ASSERT_EQ( 0x50U, iter4->second ); // no change
}

/// Description:
///    Call onDTCStatusChanged on this Plugin with invalidDTC.
///
/// Expected result:
///    getDTC() is called once.
///    getStatus() is called once.
///    Allocate() is not called.
///    Send() is not called.
///    Stored DTC status(m_DTCs) are not update.
TEST_F( CRbDiagDTCInformationSkeleton_UT, onDTCStatusChanged_invalidDTC )
{
   dia::dem::UDSStatus dtcStatus;

   dtcStatus.statusBits = 0x2f;
   std::shared_ptr<dia::dem::EventRecord>              record1 { std::make_shared<dia::dem::EventRecord>() };
   std::vector<std::shared_ptr<dia::dem::EventRecord>> changedRecords;

   changedRecords.push_back( record1 );

   auto iter1 { m_dtcInfoSkeleton->m_DTCs.find( 0x123456U ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter1 );
   ASSERT_EQ( 0x50U, iter1->second );

   auto iter2 { m_dtcInfoSkeleton->m_DTCs.find( 0xabcdefU ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter2 );
   ASSERT_EQ( 0x50U, iter2->second );

   EXPECT_CALL( *( record1 ), getDTC() ).Times( 1 ).WillOnce( Return( 0xbcdefaU ) );  // set invalid DTC
   EXPECT_CALL( *( record1 ), getStatus() ).Times( 1 ).WillOnce( Return( dtcStatus ) );

   EXPECT_CALL( m_dtcInfoSkeleton->m_dtcStatusChanged, Allocate() ).Times( 0 );
   EXPECT_CALL( m_dtcInfoSkeleton->m_dtcStatusChanged, Send( _ ) ).Times( 0 );

   // call onDTCStatusChanged
   m_dtcInfoSkeleton->onDTCStatusChanged( changedRecords );

   auto iter3 { m_dtcInfoSkeleton->m_DTCs.find( 0x123456U ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter3 );
   ASSERT_EQ( 0x50U, iter3->second ); // no change

   auto iter4 { m_dtcInfoSkeleton->m_DTCs.find( 0xabcdefU ) };

   ASSERT_NE( m_dtcInfoSkeleton->m_DTCs.end(), iter4 );
   ASSERT_EQ( 0x50U, iter4->second ); // no change
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
