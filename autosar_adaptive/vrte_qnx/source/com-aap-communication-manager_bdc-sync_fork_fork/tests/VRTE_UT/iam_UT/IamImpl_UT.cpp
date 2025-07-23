//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/ara/iam/iam.hpp"

// Unit Under Test
#define private public
#define protected public
#include "iam/IamImpl.hpp"
#undef private
#undef protected

// Mocks
#include "mocks/ara/iam/Mock_GrantRequest.hpp"

// Other includes
#include "ara/iam/iam_error.h"

#include "gtest/gtest.h"

using namespace com;
using namespace com::iam;
using namespace ::testing;

namespace test
{
namespace sd_ut
{
/// @defgroup IamImpl_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: IamImpl_UT
///     :id: TS_UT_IAMIMPL
///     :status: accepted
///     :tests: SC_COM_IAM
///     :tags: test_interface, test_equi_class
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the IAM Impl
///          class.
///
///      **Test Design**
///
///          Create an instance of IAM Impl and call the public API.
///
///          The equivalence classes are partitioned by:
///             - the type of the binding and
///             - whether the grant is accepted or rejected
///
///          .. doxygengroup:: IamImpl_UT_Test_Cases
///              :project: VRTE
/// @endverbatim
class IamImpl_UT : public Test
{
public:
    IamImpl_UT()
    {
        mockGrantRequestPIPC_ = std::make_shared<ara::iam::grantrequest::testing::Mock_GrantRequest<uint64_t>>();

        mockIam_ = &ara::iam::GetIamInstance();
        EXPECT_CALL(*mockIam_, GenerateGrantRequestPIPC()).WillRepeatedly(Return(mockGrantRequestPIPC_));
    }

protected:
    ara::iam::Iam* mockIam_;
    std::shared_ptr<ara::iam::grantrequest::testing::Mock_GrantRequest<uint64_t>> mockGrantRequestPIPC_;
};

/// @addtogroup IamImpl_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IAM Interface when IAM-lib is initialized successfully**
///
/// **Test Steps**
///  1. Call methods of IamImpl.
///
/// **Expected Result**
///  1. Methods return true for IPC implicit and SOMEIP (not implemented yet)
///  2. Methods return result of iam lib for IPC explicit.
///
/// @endverbatim
TEST_F(IamImpl_UT, TestInterfaceIAMInitialized)
{
    EXPECT_CALL(*mockIam_, Init()).WillOnce(Return(true));
    IamImpl iamImpl;

    // IPC implicit, always true
    EXPECT_TRUE(iamImpl.isOfferGranted(OfferGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IMPLICIT}));
    EXPECT_TRUE(iamImpl.isFindGranted(FindGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IMPLICIT}));
    EXPECT_TRUE(iamImpl.isProviderComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::IMPLICIT}));
    EXPECT_TRUE(iamImpl.isRequiredComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::IMPLICIT}));

    // SOMEIP, always true
    EXPECT_TRUE(iamImpl.isOfferGranted(OfferGrantInfo{0U, 0U, 0U, NetworkBindingEnum::SOME_IP}));
    EXPECT_TRUE(iamImpl.isFindGranted(FindGrantInfo{0U, 0U, 0U, NetworkBindingEnum::SOME_IP}));
    EXPECT_TRUE(iamImpl.isProviderComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::SOME_IP}));
    EXPECT_TRUE(iamImpl.isRequiredComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::SOME_IP}));

    // IPC explicit, depends on grant
    // - grant accepted
    EXPECT_CALL(*mockGrantRequestPIPC_, IsGrantedOfferService(_, _, _)).WillOnce(Return(true));
    EXPECT_TRUE(iamImpl.isOfferGranted(OfferGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IPC}));

    EXPECT_CALL(*mockGrantRequestPIPC_, IsGrantedFindService(_, _, _)).WillOnce(Return(true));
    EXPECT_TRUE(iamImpl.isFindGranted(FindGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IPC}));

    EXPECT_CALL(*mockGrantRequestPIPC_, IsGrantedRequiredComponent(_, _, _, _)).WillOnce(Return(true));
    EXPECT_TRUE(iamImpl.isRequiredComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::IPC}));

    // - grant rejected
    EXPECT_CALL(*mockGrantRequestPIPC_, IsGrantedOfferService(_, _, _)).WillOnce(Return(false));
    EXPECT_FALSE(iamImpl.isOfferGranted(OfferGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IPC}));

    EXPECT_CALL(*mockGrantRequestPIPC_, IsGrantedFindService(_, _, _)).WillOnce(Return(false));
    EXPECT_FALSE(iamImpl.isFindGranted(FindGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IPC}));

    EXPECT_CALL(*mockGrantRequestPIPC_, IsGrantedRequiredComponent(_, _, _, _)).WillOnce(Return(false));
    EXPECT_FALSE(iamImpl.isRequiredComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::IPC}));

    // - not implemented return true
    EXPECT_TRUE(iamImpl.isProviderComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::IPC}));
}

/// @addtogroup IamImpl_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IAM Interface when IAM-lib is not initialized successfully**
///
/// **Test Steps**
///  1. Call methods of IamImpl.
///
/// **Expected Result**
///  1. Methods return true for IPC implicit and SOMEIP.
///  2. Methods return false for IPC explicit.
///
/// @endverbatim
TEST_F(IamImpl_UT, TestInterfaceIAMNotInitialized)
{
    EXPECT_CALL(*mockIam_, Init())
        .WillOnce(Return(::ara::core::Result<bool>::FromError(::ara::iam::IamErrc::KParsingFailure)));
    IamImpl iamImpl;

    // IPC implicit
    EXPECT_TRUE(iamImpl.isOfferGranted(OfferGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IMPLICIT}));
    EXPECT_TRUE(iamImpl.isFindGranted(FindGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IMPLICIT}));
    EXPECT_TRUE(iamImpl.isProviderComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::IMPLICIT}));
    EXPECT_TRUE(iamImpl.isRequiredComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::IMPLICIT}));

    // SOMEIP
    EXPECT_TRUE(iamImpl.isOfferGranted(OfferGrantInfo{0U, 0U, 0U, NetworkBindingEnum::SOME_IP}));
    EXPECT_TRUE(iamImpl.isFindGranted(FindGrantInfo{0U, 0U, 0U, NetworkBindingEnum::SOME_IP}));
    EXPECT_TRUE(iamImpl.isProviderComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::SOME_IP}));
    EXPECT_TRUE(iamImpl.isRequiredComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::SOME_IP}));

    // IPC explicit
    EXPECT_FALSE(iamImpl.isOfferGranted(OfferGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IPC}));
    EXPECT_FALSE(iamImpl.isFindGranted(FindGrantInfo{0U, 0U, 0U, NetworkBindingEnum::IPC}));
    EXPECT_FALSE(iamImpl.isProviderComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::IPC}));
    EXPECT_FALSE(iamImpl.isRequiredComponentGranted(ComponentGrantInfo{0U, 0U, 0U, 0U, NetworkBindingEnum::IPC}));
}

} // namespace sd_ut
} // namespace test
