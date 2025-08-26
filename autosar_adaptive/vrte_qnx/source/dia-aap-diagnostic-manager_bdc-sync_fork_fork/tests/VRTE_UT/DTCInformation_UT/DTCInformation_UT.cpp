//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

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
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>

using DTCInformationProxy    = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::proxy::CRbDiagDTCInformationProxy;
using DTCStatusChangedType   = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCStatusChangedType;
using Common                 = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common;
using OutputGetCurrentStatus = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::OutputGetCurrentStatus;
using OutputClear            = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::OutputClear;
using UdsDtcStatusBitType    = ara::diag::UdsDtcStatusBitType;
using UdsDtcStatusByteType   = ara::diag::DTCInformation::UdsDtcStatusByteType;
using _FlatCfgFactoryMock    = bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT
///    :id: DTCInformation_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * DTCInformationImpl::DTCInformationImpl( const ara::core::InstanceSpecifier& f_instanceSpecifier )
///         *Test techniques rationale:*
///            * equivalence classes testing method was applied for the constructor but, to avoid redundancy, they were not specified since they are already
///              covered by the tests for DTCInformationImpl::getDTCInformationPtrFromFlatbuffer() and DTCInformationImpl::getDTCInformationProxyHandle().
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * DTCInformationImpl::~DTCInformationImpl()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any parameters or any resources to release.
///
///      * std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation> DTCInformationImpl::getDTCInformationPtrFromFlatbuffer( const ara::core::InstanceSpecifier& f_instanceSpecifier )
///         * Input: f_instanceSpecifier[ara::core::InstanceSpecifier&]
///            * Configured: init_success
///            * NotConfigured: failure_dtcInformationInstanceSpecifier_notConfigured
///         * Input: flatBuffer_sp[std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * Valid: init_success
///            * nullptr: failure_getDTCInformationPtrFromFlatbuffer_flatBufferPtrIsNullptr
///         * Input: flatBuffer_sp->dtcInformations[flatbuffer::Vector<LIBARADIAGFlatBuffer::DtcInformation*>*]
///            * Valid: init_success
///            * nullptr: failure_dtcInformationsIsNullptr
///         * Input: dtcInformation->dtcInformationInstanceSpecifier()[flatbuffer::String*]
///            * Valid: init_success
///            * nullptr: failure_dtcInformationInstanceSpecifierIsNullptr
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * DTCInformationProxy::HandleType DTCInformationImpl::getDTCInformationProxyHandle( const ara::core::InstanceSpecifier& f_aradiag_specifier )
///         * Input: f_aradiag_specifier
///            * Valid: init_success
///            * nullptr: failure_invalidInstanceSpecifier
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * void DTCInformationImpl::subscribeAtProxyForDtcStatusChanges()
///         * Input: m_notifier[std::function<void ( std::uint32_t dtc, UdsDtcStatusByteType udsStatusByteOld, UdsDtcStatusByteType udsStatusByteNew )>]
///            * Valid: success_SetDTCStatusChangeNotifier
///            * nullptr: failure_subscribeAtProxyForDtcStatusChanges_notifierNullptr
///         * Input: m_proxy.m_dtcStatusChanged.SetReceiveHandler.HasValue()[bool]
///            * true: failure_subscribeAtProxyForDtcStatusChanges_Subscribe
///            * false: failure_subscribeAtProxyForDtcStatusChanges_SetReceiveHandler
///         * Input: m_proxy.m_dtcStatusChanged.Subscribe().HasValue()[bool]
///            * true: success_SetDTCStatusChangeNotifier
///            * false: failure_subscribeAtProxyForDtcStatusChanges_Subscribe
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<void> DTCInformationImpl::implClear( std::uint32_t f_dtcGroup )
///         * Input: f_dtcGroup[uint32_t]
///            * Any: test_Clear_Success
///         * Input: m_isClearInProgress[bool]
///            * true: test_Clear_alreadyInProgress_kBusy
///            * false: test_Clear_Success
///         * Input: status[ara::core::future_status]
///            * kReady: test_Clear_Success
///            * kTimeout: test_Clear_futureTimeout_kBusy
///         * Input: result.HasValue()[bool]
///            * true: test_Clear_Success
///            * false: test_Clear_invalidResult_kFailed
///         * Input: result.Value().f_applicationErrorSet[uint8_t]
///            * 0: test_Clear_Success
///            * 109: test_Clear_kBusy
///            * 110: test_Clear_kFailed
///            * 111: test_Clear_kMemoryError
///            * 112: test_Clear_kWrongDtc
///            * [1..108, 113..UCHAR_MAX]:
///               * 113: test_Clear_invalid_output
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<UdsDtcStatusByteType> DTCInformationImpl::implGetCurrentStatus( std::uint32_t f_dtc )
///         * Input: f_dtc[uint32_t]
///            * Any: success_GetCurrentStatus
///         * Input: status[ara::core::future_status]
///            * kReady: success_GetCurrentStatus
///            * kTimeout: failure_GetCurrentStatus_FutureWaitForTimeout
///         * Input: result.HasValue()[bool]
///            * true: success_GetCurrentStatus
///            * false: failure_GetCurrentStatus_ResultError
///         * Input: result.Value().f_applicationErrorSet[uint8_t]
///            * 0: success_GetCurrentStatus
///            * [107, 109..112, 113..UCHAR_MAX]:
///               * 107: failure_GetCurrentStatus_ResultValueGenericError
///            * 108: failure_GetCurrentStatus_ResultValueNoSuchDTC
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void DTCInformationImpl::implSetDTCStatusChangedNotifier( DTCInformationImpl::notifierFuncType notifier )
///         * Input: notifier[std::function<void ( std::uint32_t dtc, UdsDtcStatusByteType udsStatusByteOld, UdsDtcStatusByteType udsStatusByteNew )>]
///            * Valid: success_SetDTCStatusChangeNotifier
///            * nullptr: success_SetDTCStatusChangeNotifier_NotifierIsNull
///
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * void DTCInformationImpl::DtcStatusChangedNotifierCallback()
///         * Input: result.HasValue()[bool]
///            * true: success_DtcStatusChangedNotifierCallback
///            * false: failure_DtcStatusChangedNotifierCallback_GetNewSamplesFail
///         * Input: samplePtr[ara::com::SamplePtr<DTCStatusChangedType>]
///            * Valid: success_DtcStatusChangedNotifierCallback
///            * nullptr: failure_DtcStatusChangedNotifierCallback_InvalidSamplePtr
///         * Input: tempNotifier[std::function<void ( std::uint32_t dtc, UdsDtcStatusByteType udsStatusByteOld, UdsDtcStatusByteType udsStatusByteNew )>]
///            * Valid: success_DtcStatusChangedNotifierCallback
///            * nullptr: failure_DtcStatusChangedNotifierCallback_InvalidNotifier
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * UdsDtcStatusByteType::UdsDtcStatusByteType( Args... bits )
///         * Input: bits[Any numbers that can be converted to uint8_t]
///            * Any: UdsDtcStatusByteType_Constructor
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * UdsDtcStatusByteType::UdsDtcStatusByteType(UdsDtcStatusByteType& udsStatusByte)
///         * Input: udsStatusByte[UdsDtcStatusByteType&]
///            * Any: UdsDtcStatusByteType_CopyConstructor
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * UdsDtcStatusByteType::UdsDtcStatusByteType(UdsDtcStatusByteType&& udsStatusByte)
///         * Input: udsStatusByte[UdsDtcStatusByteType&&]
///            * Any: UdsDtcStatusByteType_MoveConstructor
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * UdsDtcStatusByteType& UdsDtcStatusByteType::operator=(UdsDtcStatusByteType& udsStatusByte)
///         * Input: udsStatusByte[UdsDtcStatusByteType&]
///            * Any: UdsDtcStatusByteType_AssignmentOperator
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * UdsDtcStatusByteType& UdsDtcStatusByteType::operator=(UdsDtcStatusByteType&& udsStatusByte)
///         * Input: udsStatusByte[UdsDtcStatusByteType&&]
///            * Any: UdsDtcStatusByteType_MoveAssignmentOperator
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void UdsDtcStatusByteType::IsSet( Args... bits )
///         * Input: bits[Any numbers that can be converted to uint8_t]
///            * BitsAreSet: UdsDtcStatusByteType_IsSet_kTestFailed_true, UdsDtcStatusByteType_IsSet_kTestFailedThisOperationCycle_true, UdsDtcStatusByteType_IsSet_kPendingDTC_true,
///              UdsDtcStatusByteType_IsSet_kConfirmedDTC_true, UdsDtcStatusByteType_IsSet_kTestNotCompletedSinceLastClear_true, UdsDtcStatusByteType_IsSet_kTestFailedSinceLastClear_true,
///              UdsDtcStatusByteType_IsSet_kTestNotCompletedThisOperationCycle_true, UdsDtcStatusByteType_IsSet_kWarningIndicatorRequested_true, UdsDtcStatusByteType_IsSet_multiple_parameters_true
///            * BitsAreNotSet: UdsDtcStatusByteType_IsSet_kTestFailed_false, UdsDtcStatusByteType_IsSet_multiple_parameters_false
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void UdsDtcStatusByteType::IsNotSet( Args... bits )
///         * Input: bits[Any numbers that can be converted to uint8_t]
///            * BitsAreSet: UdsDtcStatusByteType_IsNotSet_kTestFailed_false, UdsDtcStatusByteType_IsNotSet_kTestFailedThisOperationCycle_false, UdsDtcStatusByteType_IsNotSet_kPendingDTC_false,
///              UdsDtcStatusByteType_IsNotSet_kConfirmedDTC_false, UdsDtcStatusByteType_IsNotSet_kTestNotCompletedSinceLastClear_false, UdsDtcStatusByteType_IsNotSet_kTestFailedSinceLastClear_false,
///              UdsDtcStatusByteType_IsNotSet_kTestNotCompletedThisOperationCycle_false, UdsDtcStatusByteType_IsNotSet_kWarningIndicatorRequested_false, UdsDtcStatusByteType_IsNotSet_multiple_parameters_false
///            * BitsAreNotSet: UdsDtcStatusByteType_IsNotSet_kTestFailed_true, UdsDtcStatusByteType_IsNotSet_multiple_parameters_true,
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim

// Test Class
class DTCInformation_UT
   : public ::testing::Test
{
public:
   // Callback function for implSetDTCStatusChangedNotifier
   static void OnDTCStatusChange( std::uint32_t f_dtc, ara::diag::DTCInformation::UdsDtcStatusByteType f_udsStatusByteOld,
                                  ara::diag::DTCInformation::UdsDtcStatusByteType f_udsStatusByteNew )
   {
      glb_Called = true;
      EXPECT_EQ( f_dtc, 0x01U );
      EXPECT_EQ( f_udsStatusByteOld.udsDtcStatus, 0x02U );
      EXPECT_EQ( f_udsStatusByteNew.udsDtcStatus, 0x03U );
   }

   static bool glb_Called;                                // flag for checking if notifier called

protected:
   virtual void SetUp()
   {
      LIBARADIAGFlatBuffer::DtcInformation                                            di;
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

      LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
      diVec.push_back( &di );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DtcInformationVec_ptr = &diVec;
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &dtcInformationInstanceSpecifier ) );

      EXPECT_CALL( m_proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( DTCInformationProxy::HandleType( ara::com::InstanceIdentifier( "1" ) ) ) );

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
   std::unique_ptr<ara::diag::DTCInformation>                         m_DtcInfo;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock m_proxyFactoryMock;
   _FlatCfgFactoryMock                                                m_flatCfgFactoryMock;
};

bool DTCInformation_UT::glb_Called = false;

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

/// Verify that signal abort is raised when the obtained flatBufferPtr is nullptr.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_initialization, failure_getDTCInformationPtrFromFlatbuffer_flatBufferPtrIsNullptr )
{
   EXPECT_DEATH(
   {
      bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock flatCfgFactoryMock;

      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( nullptr ) );

      auto dtcInfoImpl = std::make_unique<ara::diag::internal::DTCInformationImpl>( ara::core::InstanceSpecifier( "dtcInformationMockInstance" ) );
   }, "Configuration error!" );
}

/// Verify that signal abort is raised when there is a configuration mismatch(i.e. no dtcInformations are configured).
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_initialization, failure_dtcInformationsIsNullptr )
{
   EXPECT_DEATH(
   {
      _FlatCfgFactoryMock flatCfgFactoryMock;
      LIBARADIAGFlatBuffer::DtcInformation di;
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

      LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
      diVec.push_back( &di );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DtcInformationVec_ptr = nullptr;
      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );
      LIBARADIAGFlatBuffer::flatbuffer::String memoryId( "PrimaryMemory" );

      auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( dtcInformationInstanceSpecifier.str() ) );

      EXPECT_EQ( dtcInfo->impl->m_dtcInformationCfg_sp, nullptr );

      LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
   }, "Configuration error!" );
}

/// Verify that signal abort is raised when there is a configuration mismatch(i.e. dtcInformationInstanceSpecifier is nullptr).
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_initialization, failure_dtcInformationInstanceSpecifierIsNullptr )
{
   EXPECT_DEATH(
   {
      _FlatCfgFactoryMock flatCfgFactoryMock;
      LIBARADIAGFlatBuffer::DtcInformation di;
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

      LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
      diVec.push_back( &di );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DtcInformationVec_ptr = &diVec;
      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).WillOnce( Return( nullptr ) );

      auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( dtcInformationInstanceSpecifier.str() ) );

      EXPECT_EQ( dtcInfo->impl->m_dtcInformationCfg_sp, nullptr );

      LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
   }, "Could not find the required configuration" );
}

/// Verify that signal abort is raised when there is a configuration mismatch(i.e. dtcInformationInstanceSpecifier could not be found).
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_initialization, failure_dtcInformationInstanceSpecifier_notConfigured )
{
   EXPECT_DEATH(
   {
      _FlatCfgFactoryMock flatCfgFactoryMock {};
      LIBARADIAGFlatBuffer::DtcInformation di {};
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec {};

      LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
      diVec.push_back( &di );
      auto flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();

      flatBufferPtr->DtcInformationVec_ptr = &diVec;
      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier{ "dtcInformationMockInstance" };

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).WillRepeatedly( Return( &dtcInformationInstanceSpecifier ) );

      auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( "dtcInformationMockInstance1" ) );

      EXPECT_EQ( dtcInfo->impl->m_dtcInformationCfg_sp, nullptr );

      LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
   }, "Could not find the required configuration" );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT_initialization::init_success
///    :id: TS_UT_DTCInformation_UT_initialization_init_success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00664, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of DTCInformation class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of DTCInformation class by passing an instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that DTCInformation instance is created and the instance specifier is initalized.
///
///    Test Steps
///    ----------
///
///    1. Verify that the created instance is initialized with argument passed as instance specifier.
///    2. Verify that an instance of its impl class is also created and can be used.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST( DTCInformation_UT_initialization, init_success )
{
   _FlatCfgFactoryMock                                                flatCfgFactoryMock;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock m_proxyFactoryMock;

   LIBARADIAGFlatBuffer::DtcInformation                                            di;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec;

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
   diVec.push_back( &di );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DtcInformationVec_ptr = &diVec;
   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier( "dtcInformationMockInstance" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &dtcInformationInstanceSpecifier ) );
   LIBARADIAGFlatBuffer::flatbuffer::String memoryId( "PrimaryMemory" );

   ara::core::Promise<DTCInformationProxy::HandleType> handlePromise;

   EXPECT_CALL( m_proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( DTCInformationProxy::HandleType( ara::com::InstanceIdentifier( "1" ) ) ) );

   auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( dtcInformationInstanceSpecifier.str() ) );

   EXPECT_NE( dtcInfo->impl->m_dtcInformationCfg_sp, nullptr );

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_destructor
///    :id: TS_UT_DTCInformation_UT_test_destructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00657, SWS_DM_00665, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of DTCInformation class can be deleted and recreated properly.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of DTCInformation class by passing an instance specifier.
///    Delete the object to test destructor and recreate to check if object is recreated properly.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that DTCInformation instance is deleted and holds the address of recreated instance with different instance specifiers.
///
///    Test Steps
///    ----------
///
///    1. Create instance of DTCInformation with specific instance identifier
///        **Expected Result:**
///        Success.
///    2. Verify that the created instance is initialized with argument passed as instance specifier.
///        **Expected Result:**
///        Success.
///    3. Verify that an instance of its impl class is also created and can be used.
///        **Expected Result:**
///        Success.
///    4. Delete the existing instance which will invoke the destructor.
///        **Expected Result:**
///        Instance deleted successfully.
///    5. Recreate new instance of DTCInformation with different identifier.
///        **Expected Result:**
///        DTCInformation creation successful.
///    6. Verify that the recreated instance is initialized with argument passed as instance specifier.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST_F( DTCInformation_UT, test_destructor )
{
   m_DtcInfo.reset();
   EXPECT_EQ( nullptr, m_DtcInfo );

   _FlatCfgFactoryMock                                                flatCfgFactoryMock {};
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock m_proxyFactoryMock {};

   LIBARADIAGFlatBuffer::DtcInformation                                            di {};
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DtcInformation*> diVec {};

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock = std::make_shared<LIBARADIAGFlatBuffer::DtcInformationMock>();
   diVec.push_back( &di );
   auto flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();

   flatBufferPtr->DtcInformationVec_ptr = &diVec;
   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   LIBARADIAGFlatBuffer::flatbuffer::String dtcInformationInstanceSpecifier { "dtcInformationMockInstance" };

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock, dtcInformationInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &dtcInformationInstanceSpecifier ) );
   LIBARADIAGFlatBuffer::flatbuffer::String memoryId { "PrimaryMemory" };

   ara::core::Promise<DTCInformationProxy::HandleType> handlePromise {};

   EXPECT_CALL( m_proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( DTCInformationProxy::HandleType( ara::com::InstanceIdentifier( "1" ) ) ) );

   auto dtcInfo = std::make_unique<ara::diag::DTCInformation>( ara::core::InstanceSpecifier( dtcInformationInstanceSpecifier.str() ) );

   EXPECT_NE( dtcInfo->impl->m_dtcInformationCfg_sp, nullptr );

   LIBARADIAGFlatBuffer::DtcInformation::m_DtcInformationMock.reset();
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::success_GetCurrentStatus
///    :id: TS_UT_DTCInformation_UT_success_GetCurrentStatus
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00666, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that no error is returned when the GetCurrentStatus call is accepted and the result has a value.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetCurrentStatus.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that no error is returned, result hasValue.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::GetCurrentStatus call to return kNoError, then call the DTCInformation::GetCurrentStatus method.
///        **Expected Result:**
///        no error is returned, result hasValue.
///@endverbatim
TEST_F( DTCInformation_UT, success_GetCurrentStatus )
{
   // prepare valid future
   OutputGetCurrentStatus                     output { 0x02U, static_cast<Common>( 0U ) };
   ara::core::Promise<OutputGetCurrentStatus> promise;

   promise.set_value( output );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy, GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   // check test Result value.
   EXPECT_EQ( result.Value().udsDtcStatus, 0x02U );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::failure_GetCurrentStatus_FutureWaitForTimeout
///    :id: TS_UT_DTCInformation_UT_failure_GetCurrentStatus_FutureWaitForTimeout
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00666, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kBusy is returned when there's a timeout waiting for the result of DTCInformationProxy GetCurrentStatus call.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetCurrentStatus.
///
///    Verification
///    ~~~~~~~~~~~~
///
///     Check that kBusy error is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to timeout, then call the DTCInformation::GetCurrentStatus method.
///        **Expected Result:**
///         kBusy error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, failure_GetCurrentStatus_FutureWaitForTimeout )
{
   // prepare future with timeout
   ara::core::Promise<OutputGetCurrentStatus> promise;
   ara::core::Future<OutputGetCurrentStatus>  future { promise.get_future() };

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   // test
   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kBusy );
}

/// Verify that the exception occurs when there is invalid instance specifier.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST_F( DTCInformation_UT, failure_invalidInstanceSpecifier )
{
   EXPECT_THROW(
   {
      try{
         m_DtcInfo->impl->getDTCInformationProxyHandle( ara::core::InstanceSpecifier( "123/invalid/port" ) );
      }
      catch( const ara::core::Exception& e )
      {
         EXPECT_EQ( e.Error(), ara::core::CoreErrc::kInvalidMetaModelShortname );
         throw;
      }
   }, ara::core::Exception );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::failure_GetCurrentStatus_ResultValueGenericError
///    :id: TS_UT_DTCInformation_UT_failure_GetCurrentStatus_ResultValueGenericError
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00666, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kGenericError is returned when DTCInformationProxy GetCurrentStatus call returns kGenericError.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting the DTCInformationProxy GetCurrentStatus call to return kGenericError.
///
///    Verification
///    ~~~~~~~~~~~~
///
///     Check that kGenericError error is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return kGenericError, then call the DTCInformation::GetCurrentStatus method.
///        **Expected Result:**
///         kGenericError error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, failure_GetCurrentStatus_ResultValueGenericError )
{
   // prepare future with GenericError value
   OutputGetCurrentStatus output {};

   output.f_applicationErrorSet = Common::kGenericError;
   ara::core::Promise<OutputGetCurrentStatus> promise;
   ara::core::Future<OutputGetCurrentStatus>  future { promise.get_future() };

   promise.set_value( output );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   // test
   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::failure_GetCurrentStatus_ResultValueNoSuchDTC
///    :id: TS_UT_DTCInformation_UT_failure_GetCurrentStatus_ResultValueNoSuchDTC
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00666, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kNoSuchDTC is returned when DTCInformationProxy GetCurrentStatus call returns kNoSuchDTC.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting the DTCInformationProxy GetCurrentStatus call to return kNoSuchDTC.
///
///    Verification
///    ~~~~~~~~~~~~
///
///     Check that kNoSuchDTC error is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return kNoSuchDTC, then call the DTCInformation::GetCurrentStatus method.
///        **Expected Result:**
///         kNoSuchDTC error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, failure_GetCurrentStatus_ResultValueNoSuchDTC )
{
   // prepare future with NoSuchDTC value
   OutputGetCurrentStatus output {};

   output.f_applicationErrorSet = Common::kNoSuchDTC;
   ara::core::Promise<OutputGetCurrentStatus> promise;
   ara::core::Future<OutputGetCurrentStatus>  future { promise.get_future() };

   promise.set_value( output );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   // test
   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kNoSuchDTC );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::failure_GetCurrentStatus_ResultError
///    :id: TS_UT_DTCInformation_UT_failure_GetCurrentStatus_ResultError
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00666, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kGenericError is returned when DTCInformationProxy GetCurrentStatus call returns an invalid result.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting the DTCInformationProxy GetCurrentStatus call to return an invalid result.
///
///    Verification
///    ~~~~~~~~~~~~
///
///     Check that kGenericError error is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return an invalid result, then call the DTCInformation::GetCurrentStatus method.
///        **Expected Result:**
///         kGenericError error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, failure_GetCurrentStatus_ResultError )
{
   // prepare future with error
   ara::core::Promise<OutputGetCurrentStatus> promise;

   ara::core::Future<OutputGetCurrentStatus> future { promise.get_future() };

   promise.SetError( ara::core::future_errc::broken_promise );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, GetCurrentStatus( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   // test
   auto result = m_DtcInfo->GetCurrentStatus( 0x00abcdef );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

/// Verify the functionality of subscribeAtProxyForDtcStatusChanges() where there is a failure while registering a receive handler.
///
/// Test Methods:
/// test_equi_class
TEST_F( DTCInformation_UT, failure_subscribeAtProxyForDtcStatusChanges_SetReceiveHandler )
{
   // prepare
   m_DtcInfo->impl->m_notifier = notifier;
   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( Return( result ) );

   // test
   m_DtcInfo->impl->subscribeAtProxyForDtcStatusChanges();
}

/// Verify the functionality of subscribeAtProxyForDtcStatusChanges() where there is a failure while subscribing to dtcStatus changes.
///
/// Test Methods:
/// test_equi_class
TEST_F( DTCInformation_UT, failure_subscribeAtProxyForDtcStatusChanges_Subscribe )
{
   // prepare
   m_DtcInfo->impl->m_notifier = notifier;
   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 ).WillOnce( Return( result ) );

   // test
   m_DtcInfo->impl->subscribeAtProxyForDtcStatusChanges();
}

/// Verify the functionality of subscribeAtProxyForDtcStatusChanges() where the notifier callback is nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( DTCInformation_UT, failure_subscribeAtProxyForDtcStatusChanges_notifierNullptr )
{
   // prepare
   m_DtcInfo->impl->m_notifier = nullptr;

   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 0 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, Subscribe( _ ) ).Times( 0 );

   // test
   m_DtcInfo->impl->subscribeAtProxyForDtcStatusChanges();
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::success_SetDTCStatusChangeNotifier
///    :id: TS_UT_DTCInformation_UT_success_SetDTCStatusChangeNotifier
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00667, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the functionality of SetDTCStatusChangedNotifier with valid function pointer.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call SetDTCStatusChangedNotifier with valid function pointer.
///
///    Verification
///    ~~~~~~~~~~~~
///
///     Check that Subscribe and SetReceiveHandler is getting invoked to set the notifier.
///
///    Test Steps
///    ----------
///
///    1. Invoke SetDTCStatusChangedNotifier with valid function pointer to set notifier.
///        **Expected Result:**
///         API shall return success and the notifier is registered.
///@endverbatim
TEST_F( DTCInformation_UT, success_SetDTCStatusChangeNotifier )
{
   // prepare
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 );

   // test
   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   EXPECT_TRUE( result.HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::success_SetDTCStatusChangeNotifier_NotifierIsNull
///    :id: TS_UT_DTCInformation_UT_success_SetDTCStatusChangeNotifier_NotifierIsNull
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00667, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the functionality of SetDTCStatusChangedNotifier with null function pointer.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call SetDTCStatusChangedNotifier with null function pointer.
///
///    Verification
///    ~~~~~~~~~~~~
///
///     Verify that API return success.
///     Note: This API return success even if pointer is set to null with consideration that application does not want to set a notifier for DTCStatusChange.
///
///    Test Steps
///    ----------
///
///    1. Invoke SetDTCStatusChangedNotifier with nullptr to set notifier pointer to null.
///        **Expected Result:**
///         API shall return success.
///@endverbatim
TEST_F( DTCInformation_UT, success_SetDTCStatusChangeNotifier_NotifierIsNull )
{
   // prepare
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, Unsubscribe() ).Times( 1 );

   // test
   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( nullptr );

   EXPECT_TRUE( result.HasValue() );
}

/// Verify that the registered notifier is called when there is a dtc status change.
///
/// Test Methods:
/// test_equi_class
TEST_F( DTCInformation_UT, success_DtcStatusChangedNotifierCallback )
{
   std::function<void (void)> notifierCallback = nullptr;

   // prepare notifier
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( [&notifierCallback] (auto arg)
   {
      notifierCallback = arg;

      return ara::core::Result<void>();
   } );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 );

   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   ASSERT_TRUE( result.HasValue() );

   // test callback
   std::function<void ( ara::com::SamplePtr<DTCStatusChangedType> )> lambda;
   auto                                                              result2 = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );

   ASSERT_NE( notifierCallback, nullptr );
   notifierCallback();

   auto sample = std::make_unique<const DTCStatusChangedType>( DTCStatusChangedType{ 0x01, 0x02, 0x03 } );    // type of SamplePtr is shared_ptr

   lambda( move( sample ) );
   EXPECT_TRUE( glb_Called );
}

/// Verify the functionality of DtcStatusChangedNotifierCallback when GetNewSamples fails.
///
/// Test Methods:
/// test_equi_class
TEST_F( DTCInformation_UT, failure_DtcStatusChangedNotifierCallback_GetNewSamplesFail )
{
   // prepare notifier
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 );

   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   ASSERT_TRUE( result.HasValue() );

   // test callback
   std::function<void ( ara::com::SamplePtr<DTCStatusChangedType> )> lambda;
   auto                                                              result2 = ara::core::Result<size_t>::FromError( ara::com::ComErrc::kMaxSamplesExceeded );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );
   m_DtcInfo->impl->DtcStatusChangedNotifierCallback();
   auto sample = std::make_unique<const DTCStatusChangedType>( DTCStatusChangedType{ 0x01, 0x02, 0x03 } );    // type of SamplePtr is shared_ptr

   lambda( move( sample ) );
   EXPECT_TRUE( glb_Called );
}

/// Verify that the registered notifier is not called when the SamplePtr got from ara_com is invalid.
///
/// Test Methods:
/// test_equi_class
TEST_F( DTCInformation_UT, failure_DtcStatusChangedNotifierCallback_InvalidSamplePtr )
{
   // prepare notifier
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, Subscribe( _ ) ).Times( 1 );

   ara::core::Result<void> result = m_DtcInfo->SetDTCStatusChangedNotifier( notifier );

   ASSERT_TRUE( result.HasValue() );

   // test callback
   std::function<void ( ara::com::SamplePtr<DTCStatusChangedType> )> lambda;
   auto                                                              result2 = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );
   m_DtcInfo->impl->DtcStatusChangedNotifierCallback();
   std::unique_ptr<const DTCStatusChangedType> sample;    // empty sample

   // call lambda with empty sample
   lambda( move( sample ) );
   EXPECT_FALSE( glb_Called );
}

/// Verify that the registered notifier is not called when it is nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( DTCInformation_UT, failure_DtcStatusChangedNotifierCallback_InvalidNotifier )
{
   // call DtcStatusChangedNotifierCallback without call of implSetDTCStatusChangedNotifier
   std::function<void ( ara::com::SamplePtr<DTCStatusChangedType> )> lambda;
   auto                                                              result2 = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_DtcInfo->impl->m_proxy.m_dtcStatusChanged, GetNewSamplesMock( _, _ ) )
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
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00671, [[tr_link_pubif_testspec()]]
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

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, Clear( _ ) ).Times( 0U );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kBusy, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_futureTimeout_kBusy
///    :id: TS_UT_DTCInformation_UT_test_Clear_futureTimeout_kBusy
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00671, [[tr_link_pubif_testspec()]]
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

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( std::move( promise.get_future() ) ) ) );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kBusy, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_invalidResult_kFailed
///    :id: TS_UT_DTCInformation_UT_test_Clear_invalidResult_kFailed
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00671, [[tr_link_pubif_testspec()]]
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

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( std::move( promise.get_future() ) ) ) );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kFailed, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_kBusy
///    :id: TS_UT_DTCInformation_UT_test_Clear_kBusy
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00671, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kBusy is returned when DTCInformationProxy Clear call returns kBusy.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting the DTCInformationProxy Clear call to return kBusy.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that kBusy is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return kBusy, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        kBusy error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_kBusy )
{
   // prepare future with kBusy
   OutputClear                     output { Common::kBusy };
   ara::core::Promise<OutputClear> promise;

   promise.set_value( output );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result = m_DtcInfo->Clear( 0xFFFFFFFFU );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kBusy, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_kMemoryError
///    :id: TS_UT_DTCInformation_UT_test_Clear_kMemoryError
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00671, [[tr_link_pubif_testspec()]]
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
   OutputClear                     output { Common::kMemoryError };
   ara::core::Promise<OutputClear> promise;

   promise.set_value( output );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result = m_DtcInfo->Clear( 0xffffffff );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kMemoryError, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_kWrongDtc
///    :id: TS_UT_DTCInformation_UT_test_Clear_kWrongDtc
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00671, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kWrongDTC is returned when DTCInformationProxy Clear call returns kWrongDtc.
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
   OutputClear                     output { Common::kWrongDtc };
   ara::core::Promise<OutputClear> promise;

   promise.set_value( output );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( std::move( promise.get_future() ) ) ) );

   auto result = m_DtcInfo->Clear( 0xffffff33 );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kWrongDtc, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_kFailed
///    :id: TS_UT_DTCInformation_UT_test_Clear_kFailed
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00671, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kFailed is returned when DTCInformationProxy Clear call returns kFailed.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting the DTCInformationProxy Clear call to return kFailed.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that kFailed is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return kFailed, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        kFailed error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_kFailed )
{
   // prepare future with kFailed error
   OutputClear                     output { Common::kFailed };
   ara::core::Promise<OutputClear> promise;

   promise.set_value( output );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( std::move( promise.get_future() ) ) ) );

   auto result = m_DtcInfo->Clear( 0xFFFFFFFFU );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kFailed, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_invalid_output
///    :id: TS_UT_DTCInformation_UT_test_Clear_invalid_output
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00671, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that kFailed is returned when DTCInformationProxy Clear call returns an invalid output.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Clear while expecting the DTCInformationProxy Clear call to return an invalid output.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that kFailed is returned.
///
///    Test Steps
///    ----------
///
///    1. Prepare the DTCInformationProxy::Clear call to return an invalid output, then call the DTCInformation::Clear method.
///        **Expected Result:**
///        kFailed error is returned.
///@endverbatim
TEST_F( DTCInformation_UT, test_Clear_invalid_output )
{
   // prepare future with an invalid output
   OutputClear                     output { static_cast<Common>( 113U ) };
   ara::core::Promise<OutputClear> promise;

   promise.set_value( output );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( std::move( promise.get_future() ) ) ) );

   auto result = m_DtcInfo->Clear( 0xFFFFFFFFU );

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( ara::diag::DiagErrc::kFailed, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DTCInformation_UT::test_Clear_Success
///    :id: TS_UT_DTCInformation_UT_test_Clear_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00657, SWS_DM_00671, [[tr_link_pubif_testspec()]]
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
   OutputClear                     output { Common::kNoError };
   ara::core::Promise<OutputClear> promise;

   promise.set_value( output );

   EXPECT_CALL( m_DtcInfo->impl->m_proxy, Clear( _ ) ).Times( 1U ).WillOnce( Return( ByMove( promise.get_future() ) ) );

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

/// Verify that a UdsDtcStatusByteType instance can be successfully created with different values.
///
/// Test Methods:
/// test_equi_class, test_interface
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

/// Verify that the copy constructor for UdsDtcStatusByteType is working as expected.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_CopyConstructor )
{
   UdsDtcStatusByteType tmpType { 0x02 };
   UdsDtcStatusByteType type( tmpType );

   EXPECT_EQ( 0x02, type.udsDtcStatus );
}

/// Verify that the copy assignment for UdsDtcStatusByteType is working as expected.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_AssignmentOperator )
{
   UdsDtcStatusByteType tmpType { 0x02 };
   UdsDtcStatusByteType type;

   type = tmpType;
   EXPECT_EQ( 0x02, type.udsDtcStatus );
}

/// Verify that the move constructor for UdsDtcStatusByteType is working as expected.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_MoveConstructor )
{
   UdsDtcStatusByteType tmpType { 0x02 };
   UdsDtcStatusByteType type( std::move( tmpType ) );

   EXPECT_EQ( 0x02, type.udsDtcStatus );
}

/// Verify that the move assignment for UdsDtcStatusByteType is working as expected.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_MoveAssignmentOperator )
{
   UdsDtcStatusByteType tmpType { 0x02 };
   UdsDtcStatusByteType type;

   type = std::move( tmpType );
   EXPECT_EQ( 0x02, type.udsDtcStatus );
}

/// Verify that UdsDtcStatusBitType::isSet() returns true when kTestFailed byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestFailed_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestFailed );
}

/// Verify that UdsDtcStatusBitType::isSet() returns true when kTestFailedThisOperationCycle byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestFailedThisOperationCycle_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestFailedThisOperationCycle );
}

/// Verify that UdsDtcStatusBitType::isSet() returns true when kPendingDTC byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kPendingDTC_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kPendingDTC );
}

/// Verify that UdsDtcStatusBitType::isSet() returns true when kConfirmedDTC byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kConfirmedDTC_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kConfirmedDTC );
}

/// Verify that UdsDtcStatusBitType::isSet() returns true when kTestNotCompletedSinceLastClear byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestNotCompletedSinceLastClear_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestNotCompletedSinceLastClear );
}

/// Verify that UdsDtcStatusBitType::isSet() returns true when kTestFailedSinceLastClear byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestFailedSinceLastClear_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestFailedSinceLastClear );
}

/// Verify that UdsDtcStatusBitType::isSet() returns true when kTestNotCompletedThisOperationCycle byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestNotCompletedThisOperationCycle_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kTestNotCompletedThisOperationCycle );
}

/// Verify that UdsDtcStatusBitType::isSet() returns true when kWarningIndicatorRequested byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kWarningIndicatorRequested_true )
{
   checkUdsDtcStatusByteTypeIsSet( UdsDtcStatusBitType::kWarningIndicatorRequested );
}

/// Verify that UdsDtcStatusBitType::isSet() returns true when several input bytes are set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_multiple_parameters_true )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailed,
                               UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( true,
              type.IsSet( UdsDtcStatusBitType::kTestFailed, UdsDtcStatusBitType::kTestFailedThisOperationCycle ) );
}

/// Verify that UdsDtcStatusBitType::isSet() returns false when kTestFailed byte is not set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_kTestFailed_false )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( false, type.IsSet( UdsDtcStatusBitType::kTestFailed ) );
}

/// Verify that UdsDtcStatusBitType::isSet() returns false when several input bytes are not set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsSet_multiple_parameters_false )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailed,
                               UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( false,
              type.IsSet( UdsDtcStatusBitType::kTestFailed, UdsDtcStatusBitType::kWarningIndicatorRequested ) );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns true when kTestFailed byte is not set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestFailed_true )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( true, type.IsNotSet( UdsDtcStatusBitType::kTestFailed ) );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns true when some input bytes are not set.
///
/// Test Methods:
/// test_equi_class, test_interface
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

/// Verify that UdsDtcStatusBitType::IsNotSet() returns false when kTestFailed byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestFailed_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestFailed );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns false when kTestFailedThisOperationCycle byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestFailedThisOperationCycle_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestFailedThisOperationCycle );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns false when kPendingDTC byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kPendingDTC_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kPendingDTC );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns false when kConfirmedDTC byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kConfirmedDTC_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kConfirmedDTC );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns false when kTestNotCompletedSinceLastClear byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestNotCompletedSinceLastClear_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestNotCompletedSinceLastClear );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns false when kTestFailedSinceLastClear byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestFailedSinceLastClear_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestFailedSinceLastClear );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns false when kTestNotCompletedThisOperationCycle byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kTestNotCompletedThisOperationCycle_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kTestNotCompletedThisOperationCycle );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns false when kWarningIndicatorRequested byte is set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_kWarningIndicatorRequested_false )
{
   checkUdsDtcStatusByteTypeIsNotSet( UdsDtcStatusBitType::kWarningIndicatorRequested );
}

/// Verify that UdsDtcStatusBitType::IsNotSet() returns false when some input bytes are set.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( DTCInformation_UT_UdsDtcStatusByteType, UdsDtcStatusByteType_IsNotSet_multiple_parameters_false )
{
   UdsDtcStatusByteType type { UdsDtcStatusBitType::kTestFailed,
                               UdsDtcStatusBitType::kTestFailedThisOperationCycle };

   EXPECT_EQ( false,
              type.IsNotSet( UdsDtcStatusBitType::kTestFailed, UdsDtcStatusBitType::kWarningIndicatorRequested ) );
}
