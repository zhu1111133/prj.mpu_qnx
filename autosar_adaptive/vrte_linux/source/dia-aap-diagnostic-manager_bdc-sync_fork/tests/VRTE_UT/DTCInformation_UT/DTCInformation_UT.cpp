/**
 * \file       DTCInformation_UT.cpp
 *
 * \brief      Contains unit tests for class ara::diag::DTCInformation
 *
 * \details    Component Testing for ara::diag::DTCInformation Functionality
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#define private     public
#define protected   public

using ::testing::_;
using ::testing::Return;
using ::testing::ByMove;
using ::testing::DoAll;

#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation_proxy.h>
#include <ara/diag/internal/DTCInformationImpl.h>
#include <ara/diag/dtc_information.h>

#include <ara/com/com_error_domain.h>
#include <ara/diag/diag_error_domain.h>

#include "libaradiag_flatcfg_generated.h"
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h>

using DTCInformationProxy    = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::proxy::CRbDiagDTCInformationProxy;
using DTCStatusChangedType   = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCStatusChangedType;
using Common                 = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common;
using OutputGetCurrentStatus = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::OutputGetCurrentStatus;
using OutputClear            = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::OutputClear;
using UdsDtcStatusBitType    = ara::diag::UdsDtcStatusBitType;
using UdsDtcStatusByteType   = ara::diag::DTCInformation::UdsDtcStatusByteType;
using _FlatCfgFactoryMock    = bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock;


bool glb_Called_DTCInformation_UT         = false;            // flag for checking if notifier called
bool glb_EmptyProcessId_DTCInformation_UT = false;            // switch if process identifier valid or not
bool glb_Called                           = false;            // flag for checking if notifier called

// Callback function for implSetDTCStatusChangedNotifier
void OnDTCStatusChange( std::uint32_t dtc, ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteOld,
                        ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteNew )
{
   glb_Called = true;
   EXPECT_EQ( dtc, 0x01 );
   EXPECT_EQ( udsStatusByteOld.udsDtcStatus, 0x02 );
   EXPECT_EQ( udsStatusByteNew.udsDtcStatus, 0x03 );
}

// Test Class
class DTCInformation_UT
   : public ::testing::Test
{
public:
   virtual ~DTCInformation_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      LIBARADIAGFlatBuffer::DtcInformation               di;
      std::vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

      LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
      diVec.push_back( &di );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DtcInformationVec_ptr = &diVec;
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &dtcInformationInstanceSpecifier ) );
      LIBARADIAGFlatBuffer::flatbuffer::String memoryId( "PrimaryMemory" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, memoryId() ).Times( 2 ).WillRepeatedly( Return( &memoryId ) );

      DTCInformationProxy::HandleType                     handle( ara::com::InstanceIdentifier( "17" ) );
      ara::core::Promise<DTCInformationProxy::HandleType> handlePromise;

      handlePromise.set_value( handle );

      EXPECT_CALL( m_proxyFactoryMock, getProxyHandleAsync( _ ) ).WillOnce( Return( ::testing::ByMove( std::move( handlePromise.get_future() ) ) ) );

      // Create DTCInformation instance
      m_DtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( dtcInformationInstanceSpecifier.str() ) );
   }

   virtual void TearDown()
   {
      glb_Called = false;
      LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
   }

   // Valid callback instance for implSetDTCStatusChangedNotifier
   const std::function<void ( std::uint32_t dtc, ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteOld,
                              ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteNew )>
                                                                               notifier = OnDTCStatusChange;
   std::unique_ptr<ara::diag::DTCInformation>                                  m_DtcInfo;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactoryMock m_proxyFactoryMock;
   _FlatCfgFactoryMock                                                         m_flatCfgFactoryMock;
};

// skip because these functions are not supported yet
#if 0
void OnSnapshotRecordUpdated( ara::diag::DTCInformation::SnapshotRecordUpdatedType /*record*/ )
{
}

void OnNumberOfStoredEntries( std::uint32_t /*number*/ )
{
}

void OnControlDtcStatus( ara::diag::ControlDtcStatusType /*status*/ )
{
}

#endif

void checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType bit )
{
   UdsDtcStatusByteType type { bit };
   auto                 bSet = type.IsSet( bit );

   EXPECT_EQ( true, bSet );
}

void checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType bit )
{
   UdsDtcStatusByteType type { bit };
   auto                 bNotSet = type.IsNotSet( bit );

   EXPECT_NE( true, bNotSet );
}

// Mock instance Definition.
std::shared_ptr<LIBARADIAGFlatBuffer::DtcInformationMock> LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = nullptr;

TEST( DTCInformation_UT_initDTCInformationProxy, failure_getDTCInformationPtrFromFlatbuffer_flatBufferPtrIsNullptr )
{
   auto dtcInfoImpl = std::make_unique<ara::diag::internal::DTCInformationImpl>( ara::core::InstanceSpecifier( "dtcInformationMockInstance" ), nullptr );

   EXPECT_EQ( dtcInfoImpl->m_proxy, nullptr );
}

TEST( DTCInformation_UT_initDTCInformationProxy, failure_initDTCInformationProxy_dtcInformationsIsNullptr )
{
   _FlatCfgFactoryMock                                flatCfgFactoryMock;
   LIBARADIAGFlatBuffer::DtcInformation               di;
   std::vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
   diVec.push_back( &di );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DtcInformationVec_ptr = nullptr;
   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );
   LIBARADIAGFlatBuffer::flatbuffer::String memoryId( "PrimaryMemory" );

   auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( dtcInformationInstanceSpecifier.str() ) );

   EXPECT_EQ( dtcInfo->impl->m_proxy, nullptr );

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
}

TEST( DTCInformation_UT_initDTCInformationProxy, failure_initDTCInformationProxy_dtcInformationInstanceSpecifierIsNullptr )
{
   _FlatCfgFactoryMock                                flatCfgFactoryMock;
   LIBARADIAGFlatBuffer::DtcInformation               di;
   std::vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
   diVec.push_back( &di );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DtcInformationVec_ptr = &diVec;
   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).WillOnce( Return( nullptr ) );

   auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( dtcInformationInstanceSpecifier.str() ) );

   EXPECT_EQ( dtcInfo->impl->m_proxy, nullptr );

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
}

TEST( DTCInformation_UT_initDTCInformationProxy, failure_initDTCInformationProxy_memoryIdIsNullptr )
{
   _FlatCfgFactoryMock                                flatCfgFactoryMock;
   LIBARADIAGFlatBuffer::DtcInformation               di;
   std::vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
   diVec.push_back( &di );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DtcInformationVec_ptr = &diVec;
   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &dtcInformationInstanceSpecifier ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, memoryId() ).WillOnce( Return( nullptr ) );

   auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( dtcInformationInstanceSpecifier.str() ) );

   EXPECT_EQ( dtcInfo->impl->m_proxy, nullptr );

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
}

TEST( DTCInformation_UT_initDTCInformationProxy, failure_initDTCInformationProxy_configMismatch )
{
   _FlatCfgFactoryMock                                flatCfgFactoryMock;
   LIBARADIAGFlatBuffer::DtcInformation               di;
   std::vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
   diVec.push_back( &di );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DtcInformationVec_ptr = &diVec;
   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &dtcInformationInstanceSpecifier ) );

   auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( "dtcInformationMockInstance_1" ) );

   EXPECT_EQ( dtcInfo->impl->m_proxy, nullptr );

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
}

TEST( DTCInformation_UT_initDTCInformationProxy, failure_initDTCInformationProxy_proxyNotInitialized )
{
   _FlatCfgFactoryMock                                                         flatCfgFactoryMock;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactoryMock m_proxyFactoryMock;

   LIBARADIAGFlatBuffer::DtcInformation               di;
   std::vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
   diVec.push_back( &di );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DtcInformationVec_ptr = &diVec;
   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &dtcInformationInstanceSpecifier ) );
   LIBARADIAGFlatBuffer::flatbuffer::String memoryId( "PrimaryMemory" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, memoryId() ).Times( 2 ).WillRepeatedly( Return( &memoryId ) );

   ara::core::Promise<DTCInformationProxy::HandleType> handlePromise;

   EXPECT_CALL( m_proxyFactoryMock, getProxyHandleAsync( _ ) ).WillOnce( Return( ::testing::ByMove( std::move( handlePromise.get_future() ) ) ) ); /// This future is never ready

   auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( dtcInformationInstanceSpecifier.str() ) );

   EXPECT_EQ( dtcInfo->impl->m_proxy, nullptr );

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
}

TEST_F( DTCInformation_UT, success_GetCurrentStatus )
{
   // prepare valid future
   OutputGetCurrentStatus                     output { .f_udsDTCStatusByte = 0x02U, .f_applicationErrorSet = static_cast<Common>( 0 ) };
   ara::core::Promise<OutputGetCurrentStatus> promise;

   promise.set_value( output );
   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   // check test Result value.
   EXPECT_EQ( result.Value().udsDtcStatus, 0x02U );
}

TEST_F( DTCInformation_UT, failure_GetCurrentStatus_FutureWaitForTimeout )
{
   // prepare future with timeout
   ara::core::Promise<OutputGetCurrentStatus> promise;
   ara::core::Future<OutputGetCurrentStatus>  future { promise.get_future() };

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   // test
   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kBusy );
}

TEST_F( DTCInformation_UT, failure_GetCurrentStatus_InvalidProxy )
{
   // prepare
   m_DtcInfo->impl->m_proxy = nullptr;

   // test
   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

TEST_F( DTCInformation_UT, failure_GetCurrentStatus_ResultValueGenericError )
{
   // prepare future with GenericError value
   OutputGetCurrentStatus output {};

   output.f_applicationErrorSet = Common::kGenericError;
   ara::core::Promise<OutputGetCurrentStatus> promise;
   ara::core::Future<OutputGetCurrentStatus>  future { promise.get_future() };

   promise.set_value( output );

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   // test
   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

TEST_F( DTCInformation_UT, failure_GetCurrentStatus_ResultValueNoSuchDTC )
{
   // prepare future with NoSuchDTC value
   OutputGetCurrentStatus output {};

   output.f_applicationErrorSet = Common::kNoSuchDTC;
   ara::core::Promise<OutputGetCurrentStatus> promise;
   ara::core::Future<OutputGetCurrentStatus>  future { promise.get_future() };

   promise.set_value( output );

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   // test
   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kNoSuchDTC );
}

TEST_F( DTCInformation_UT, failure_GetCurrentStatus_ResultError )
{
   // prepare future with error
   ara::core::Promise<OutputGetCurrentStatus> promise;

   ara::core::Future<OutputGetCurrentStatus> future { promise.get_future() };

   promise.SetError( ara::core::future_errc::broken_promise );

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   // test
   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

TEST_F( DTCInformation_UT, failure_subscribeAtProxyForDtcStatusChanges_SetReceiveHandler )
{
   // prepare
   m_DtcInfo->impl->m_notifier = notifier;
   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( Return( result ) );

   // test
   m_DtcInfo->impl->subscribeAtProxyForDtcStatusChanges();
}

TEST_F( DTCInformation_UT, failure_subscribeAtProxyForDtcStatusChanges_Subscribe )
{
   // prepare
   m_DtcInfo->impl->m_notifier = notifier;
   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 ).WillOnce( Return( result ) );

   // test
   m_DtcInfo->impl->subscribeAtProxyForDtcStatusChanges();
}

TEST_F( DTCInformation_UT, success_SetDTCStatusChangeNotifier )
{
   // prepare
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 );

   // test
   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   EXPECT_TRUE( result.HasValue() );
}

TEST_F( DTCInformation_UT, success_SetDTCStatusChangeNotifier_InvalidProxy )
{
   // prepare
   m_DtcInfo->impl->m_proxy = nullptr;

   // test
   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   EXPECT_TRUE( result.HasValue() );
}

TEST_F( DTCInformation_UT, success_SetDTCStatusChangeNotifier_NotifierIsNull )
{
   // prepare
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, Unsubscribe() ).Times( 1 );

   // test
   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( nullptr );

   EXPECT_TRUE( result.HasValue() );
}

TEST_F( DTCInformation_UT, success_DtcStatusChangedNotifierCallback )
{
   std::function<void (void)> notifierCallback = nullptr;

   // prepare notifier
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( [&notifierCallback] (auto arg)
   {
      notifierCallback = arg;

      return ara::core::Result<void>();
   } );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 );

   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   ASSERT_TRUE( result.HasValue() );

   // test callback
   std::function<void ( ara::com::SamplePtr<DTCStatusChangedType> )> lambda;
   auto                                                              result2 = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );

   ASSERT_NE( notifierCallback, nullptr );
   notifierCallback();

   auto sample = std::make_unique<const DTCStatusChangedType>( DTCStatusChangedType{ 0x01, 0x02, 0x03 } );    // type of SamplePtr is shared_ptr

   lambda( move( sample ) );
   EXPECT_TRUE( glb_Called );
}

TEST_F( DTCInformation_UT, failure_DtcStatusChangedNotifierCallback_InvalidProxy )
{
   // prepare notifier
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 );

   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   ASSERT_TRUE( result.HasValue() );

   m_DtcInfo->impl->m_proxy = nullptr;

   // test callback
   m_DtcInfo->impl->DtcStatusChangedNotifierCallback();
   EXPECT_FALSE( glb_Called );
}

TEST_F( DTCInformation_UT, failure_DtcStatusChangedNotifierCallback_GetNewSamplesFail )
{
   // prepare notifier
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 );

   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   ASSERT_TRUE( result.HasValue() );

   // test callback
   std::function<void ( ara::com::SamplePtr<DTCStatusChangedType> )> lambda;
   auto                                                              result2 = ara::core::Result<size_t>::FromError( ara::com::ComErrc::kMaxSamplesExceeded );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );
   m_DtcInfo->impl->DtcStatusChangedNotifierCallback();
   auto sample = std::make_unique<const DTCStatusChangedType>( DTCStatusChangedType{ 0x01, 0x02, 0x03 } );    // type of SamplePtr is shared_ptr

   lambda( move( sample ) );
   EXPECT_TRUE( glb_Called );
}

TEST_F( DTCInformation_UT, failure_DtcStatusChangedNotifierCallback_InvalidSamplePtr )
{
   // prepare notifier
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 );

   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   ASSERT_TRUE( result.HasValue() );

   // test callback
   std::function<void ( ara::com::SamplePtr<DTCStatusChangedType> )> lambda;
   auto                                                              result2 = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );
   m_DtcInfo->impl->DtcStatusChangedNotifierCallback();
   std::unique_ptr<const DTCStatusChangedType> sample;    // empty sample

   // call lambda with empty sample
   lambda( move( sample ) );
   EXPECT_FALSE( glb_Called );
}

TEST_F( DTCInformation_UT, failure_DtcStatusChangedNotifierCallback_InvalidNotifier )
{
   // call DtcStatusChangedNotifierCallback without call of implSetDTCStatusChangedNotifier
   std::function<void ( ara::com::SamplePtr<DTCStatusChangedType> )> lambda;
   auto                                                              result2 = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_DtcInfo->impl->m_proxy->m_dtcStatusChanged, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );
   m_DtcInfo->impl->DtcStatusChangedNotifierCallback();
   auto sample = std::make_unique<const DTCStatusChangedType>( DTCStatusChangedType{ 0x01, 0x02, 0x03 } );    // type of SamplePtr is shared_ptr

   lambda( move( sample ) );
   EXPECT_FALSE( glb_Called );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_alreadyInProgress_kBusy
///    :id: TS_UT_DTCInformation_UT_test_Clear_alreadyInProgress_kBusy
///    :status: accepted
///    :tests: SWS_DM_00657, SWS_DM_00671
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kBusy error is returned when a Clear is already in progress.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while a Clear is already in progress.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that kBusy error is returned.
///
///    Test Steps
///    ----------
///
///    1. Set the DTCInformationImpl::m_isClearInProgress flag to true, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        kBusy error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_alreadyInProgress_kBusy )
{
   // prepare  with a clear already in progress
   m_DtcInfo->impl->m_isClearInProgress = true;
   ASSERT_TRUE( m_DtcInfo->impl->m_isClearInProgress );

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), Clear( _ ) ).Times( 0U );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kBusy, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_invalidProxy_kFailed
///    :id: TS_UT_DTCInformation_UT_test_Clear_invalidProxy_kFailed
///    :status: accepted
///    :tests: SWS_DM_00657, SWS_DM_00671
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kFailed is returned when there is no valid DTCInformationProxy set.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while there is no valid DTCInformationProxy set.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that kFailed error is returned.
///
///    Test Steps
///    ----------
///
///    1. Set the DTCInformationImpl::m_proxy pointer as nullptr, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        kFailed error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_invalidProxy_kFailed )
{
   // prepare with invalidProxy
   m_DtcInfo->impl->m_proxy = nullptr;
   ASSERT_EQ( nullptr, m_DtcInfo->impl->m_proxy );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kFailed, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_futureTimeout_kBusy
///    :id: TS_UT_DTCInformation_UT_test_Clear_futureTimeout_kBusy
///    :status: accepted
///    :tests: SWS_DM_00657, SWS_DM_00671
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kBusy is returned when there's a timeOut waiting for the result of DTCInformationProxy Clear call.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting that the DTCInformationProxy Clear call will timeOut.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that kBusy error is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to timeout, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        kBusy error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_futureTimeout_kBusy )
{
   // prepare future with timeout
   ara::core::Promise<OutputClear> promise;

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( std::move( promise.get_future() ) ) ) );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kBusy, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_invalidResult_kFailed
///    :id: TS_UT_DTCInformation_UT_test_Clear_invalidResult_kFailed
///    :status: accepted
///    :tests: SWS_DM_00657, SWS_DM_00671
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kFailed is returned when the DTCInformationProxy Clear call returns an invalid result.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting the DTCInformationProxy Clear call to return an invalid result.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that kFailed is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return invalid result, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        kFailed error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_invalidResult_kFailed )
{
   // prepare future with error
   ara::core::Promise<OutputClear> promise;

   promise.SetError( ara::core::future_errc::broken_promise );

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( std::move( promise.get_future() ) ) ) );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kFailed, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_kMemoryError
///    :id: TS_UT_DTCInformation_UT_test_Clear_kMemoryError
///    :status: accepted
///    :tests: SWS_DM_00657, SWS_DM_00671
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kMemoryError is returned when DTCInformationProxy Clear call returns kMemoryError.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting the DTCInformationProxy Clear call to return kMemoryError.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that kMemoryError is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return kMemoryError, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        kMemoryError error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_kMemoryError )
{
   // prepare future with kMemoryError
   OutputClear                     output { .f_applicationErrorSet = Common::kMemoryError };
   ara::core::Promise<OutputClear> promise;

   promise.set_value( output );

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kMemoryError, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_kWrongDtc
///    :id: TS_UT_DTCInformation_UT_test_Clear_kWrongDtc
///    :status: accepted
///    :tests: SWS_DM_00657, SWS_DM_00671
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kWrongDTC is returned is returned when DTCInformationProxy Clear call returns kWrongDtc.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting the DTCInformationProxy Clear call to return kWrongDtc.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that kWrongDtc is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return kWrongDtc, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        kWrongDtc error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_kWrongDtc )
{
   // prepare future with kWrongDtc error
   OutputClear                     output { .f_applicationErrorSet = Common::kWrongDtc };
   ara::core::Promise<OutputClear> promise;

   promise.set_value( output );

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( std::move( promise.get_future() ) ) ) );

   auto result = m_DtcInfo->Clear( 0xffffff33 );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kWrongDtc, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_Success
///    :id: TS_UT_DTCInformation_UT_test_Clear_Success
///    :status: accepted
///    :tests: SWS_DM_00657, SWS_DM_00671
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that no error is returned when the Clear call is accepted and the result has a value.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that no error is returned, result hasValue.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return kNoError, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        no error is returned, result hasValue.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_Success )
{
   // prepare valid future
   OutputClear                     output { .f_applicationErrorSet = Common::kNoError };
   ara::core::Promise<OutputClear> promise;

   promise.set_value( output );

   EXPECT_CALL( *( m_DtcInfo->impl->m_proxy ), Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_TRUE( result.HasValue() );
}

// ToDo : Target of Following test cases depend on rb-dm functions which are not implemented.
// So Traget functions are commented out and these test cases are commented out too;
// TEST_F( DTCInformation_UT, SetSnapshotRecordUpdatedNotifier )
// {
//     // TODO : Since it is a provisional code, it needs to be corrected after official support.
//     // callback method
//     std::function<void( ara::diag::DTCInformation::SnapshotRecordUpdatedType record )> notifier = OnSnapshotRecordUpdated;
//     auto result = m_DtcInfo->SetSnapshotRecordUpdatedNotifier( notifier );
//     // check for HasValue because empty implementation.
//     EXPECT_EQ( true, result.HasValue( ) );
// }

// TEST_F( DTCInformation_UT, GetNumberOfStoredEntries )
// {
//     // TODO : Since it is a provisional code, it needs to be corrected after official support.
//     auto get_result = m_DtcInfo->GetNumberOfStoredEntries( );
//     // check for HasValue because empty implementation.
//     EXPECT_EQ( true, get_result.HasValue( ) );
// }

// TEST_F( DTCInformation_UT, SetNumberOfStoredEntriesNotifier )
// {
//     // TODO : Since it is a provisional code, it needs to be corrected after official support.
//     // callback method
//     std::function<void( std::uint32_t number )> notifier = OnNumberOfStoredEntries;
//     auto result = m_DtcInfo->SetNumberOfStoredEntriesNotifier( notifier );
//     // check for HasValue because empty implementation.
//     EXPECT_EQ( true, result.HasValue( ) );
// }

// TEST_F( DTCInformation_UT, GetControlDTCStatus )
// {
//     // TODO : Since it is a provisional code, it needs to be corrected after official support.
//     auto get_result = m_DtcInfo->GetControlDTCStatus( );
//     // check for HasValue because empty implementation.
//     EXPECT_EQ( true, get_result.HasValue( ) );
// }

// TEST_F( DTCInformation_UT, SetControlDtcStatusNotifier )
// {
//     // TODO : Since it is a provisional code, it needs to be corrected after official support.
//     std::function<void( ara::diag::ControlDtcStatusType status )> notifier = OnControlDtcStatus;
//     // Method call for coverage.
//     auto result = m_DtcInfo->SetControlDtcStatusNotifier( notifier );
//     // check the success of the function call.
//     EXPECT_EQ( true, result.HasValue( ) );
// }

// TEST_F( DTCInformation_UT, EnableControlDtc )
// {
//     // TODO : Since it is a provisional code, it needs to be corrected after official support.
//     // Method call for coverage.
//     auto result = m_DtcInfo->EnableControlDtc( );
//     // check the success of the function call.
//     EXPECT_EQ( true, result.HasValue( ) );
// }

TEST( DTCInformation_UT_init, UdsDtcStatusByteType_Constructor )
{
   // constructor test.
   // default value.
   UdsDtcStatusByteType type1;

   EXPECT_EQ( 0x00, type1.udsDtcStatus );

   // uint8_t value.
   UdsDtcStatusByteType type2 { 0x01U };

   EXPECT_EQ( 0x01, type2.udsDtcStatus );

   // uint16_t value.
   UdsDtcStatusByteType type3 { 0x0001U };

   EXPECT_EQ( 0x01, type3.udsDtcStatus );

   // value other than 0,1.
   UdsDtcStatusByteType type4 { 0x02 };

   EXPECT_EQ( 0x02, type4.udsDtcStatus );

   // multiple parameters value.
   UdsDtcStatusByteType type5 { UdsDtcStatusBitType::kTestFailed,
                                UdsDtcStatusBitType::kTestFailedThisOperationCycle };
   auto bit =
      (uint8_t) UdsDtcStatusBitType::kTestFailed | (uint8_t) UdsDtcStatusBitType::kTestFailedThisOperationCycle;

   EXPECT_EQ( bit, type5.udsDtcStatus );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_CopyConstructor )
{
   UdsDtcStatusByteType tmpType { 0x02 };
   UdsDtcStatusByteType type( tmpType );

   EXPECT_EQ( 0x02, type.udsDtcStatus );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_AssignmentOperator )
{
   UdsDtcStatusByteType tmpType { 0x02 };
   UdsDtcStatusByteType type;

   type = tmpType;
   EXPECT_EQ( 0x02, type.udsDtcStatus );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_MoveConstructor )
{
   UdsDtcStatusByteType tmpType { 0x02 };
   UdsDtcStatusByteType type( std::move( tmpType ) );

   EXPECT_EQ( 0x02, type.udsDtcStatus );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_MoveAssignmentOperator )
{
   UdsDtcStatusByteType tmpType { 0x02 };
   UdsDtcStatusByteType type;

   type = std::move( tmpType );
   EXPECT_EQ( 0x02, type.udsDtcStatus );
}

// UdsDtcStatusByteType::IsSet Test Start.
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestFailed_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestFailed );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestFailedThisOperationCycle_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestFailedThisOperationCycle );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kPendingDTC_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kPendingDTC );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kConfirmedDTC_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kConfirmedDTC );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestNotCompletedSinceLastClear_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestNotCompletedSinceLastClear );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestFailedSinceLastClear_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestFailedSinceLastClear );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestNotCompletedThisOperationCycle_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestNotCompletedThisOperationCycle );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kWarningIndicatorRequested_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kWarningIndicatorRequested );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_multiple_parameters_true )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailed,
                               UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( true,
              type.IsSet( UdsDtcStatusBitType::kTestFailed, UdsDtcStatusBitType::kTestFailedThisOperationCycle ) );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestFailed_false )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( false, type.IsSet( UdsDtcStatusBitType::kTestFailed ) );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_multiple_parameters_false )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailed,
                               UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( false,
              type.IsSet( UdsDtcStatusBitType::kTestFailed, UdsDtcStatusBitType::kWarningIndicatorRequested ) );
}
// UdsDtcStatusByteType::IsSet Test End.

// UdsDtcStatusByteType::IsNotSet Test Start.
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestFailed_true )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( true, type.IsNotSet( UdsDtcStatusBitType::kTestFailed ) );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_multiple_parameters_true )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailed,
                               UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( true, type.IsNotSet( UdsDtcStatusBitType::kPendingDTC, UdsDtcStatusBitType::kConfirmedDTC,
                                   UdsDtcStatusBitType::kTestNotCompletedSinceLastClear,
                                   UdsDtcStatusBitType::kTestFailedSinceLastClear,
                                   UdsDtcStatusBitType::kTestNotCompletedThisOperationCycle,
                                   UdsDtcStatusBitType::kWarningIndicatorRequested ) );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestFailed_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestFailed );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestFailedThisOperationCycle_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestFailedThisOperationCycle );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kPendingDTC_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kPendingDTC );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kConfirmedDTC_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kConfirmedDTC );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestNotCompletedSinceLastClear_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestNotCompletedSinceLastClear );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestFailedSinceLastClear_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestFailedSinceLastClear );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestNotCompletedThisOperationCycle_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestNotCompletedThisOperationCycle );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kWarningIndicatorRequested_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kWarningIndicatorRequested );
}

TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_multiple_parameters_false )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailed,
                               UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( false,
              type.IsNotSet( UdsDtcStatusBitType::kTestFailed, UdsDtcStatusBitType::kWarningIndicatorRequested ) );
}

// UdsDtcStatusByteType::IsNotSet Test End.
