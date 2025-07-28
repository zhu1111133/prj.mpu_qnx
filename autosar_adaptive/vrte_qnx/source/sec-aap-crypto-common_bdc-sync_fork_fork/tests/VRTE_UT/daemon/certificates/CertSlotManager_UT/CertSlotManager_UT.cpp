//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file	   CertSlotManager_UT.cpp
/// @brief     Unit test  for CertSlotManager class
/// @author    VRTE security team
/// @copyright 2022
///

#include "MockCertManagerConfig.hpp"
#include "MockIMemoryManager.hpp"
#include "MockIRamCertContainer.hpp"
#include "certificates/ICertificateContainer.hpp"
#include "certificates/certstore/CertSlotManager.hpp"

#include "AraCoreResultHelper.hpp"

#include "gtest/gtest.h"
#include <gmock/gmock.h>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

using namespace ara::crypto;
using namespace svc::crypto::certstore;
using namespace svc::crypto::certstore::test;
using namespace svc::crypto::test;

/// @brief Unit Test of class CertSlotManager
///
/// @defgroup CertSlotManager_Unit_Test CertSlotManager Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: CertSlotManager Unit Test
///      :id: TS_UNIT_CERTSLOTMANAGER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_CERTSLOTMANAGER
///
///      **Test Scope**
///
///      | Verify the behaviour of CertSlotManager. This tests all elements and methods of the
///      class.
///
///      **Test Design**
///
///      Google test with interfaces for class CertSlotManager.
///
/// @endverbatim
class certSlotManager_UT : public ::testing::Test
{
protected:
    std::shared_ptr<MockIMemoryManager> mockIMemM;
    std::shared_ptr<MockIRamCertContainer> mockIRamC;
    MockCertManagerConfig& mockCertConfig;
    CertSlotManager certslotm;

public:
    certSlotManager_UT():
        mockIMemM(new MockIMemoryManager),
        mockIRamC(new MockIRamCertContainer),
        mockCertConfig(static_cast<MockCertManagerConfig&>(svc::crypto::certstore::GetInstance())),
        certslotm(*mockIMemM, *mockIRamC, mockCertConfig){

        };
    ~certSlotManager_UT()
    {
        svc::crypto::certstore::resetInstance();
    }

    const ara::core::InstanceSpecifier dummyCertSlot1Ispec{"dummyCertSlot1"};
    const CertSlotId dummyCertSlotId1 = 1;
    const int dummyResId1 = 3;
};

TEST_F(certSlotManager_UT, loadCertSlotSuccess)
{
    EXPECT_CALL(mockCertConfig, GetCertSlotId)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(dummyCertSlotId1)));
    EXPECT_CALL(mockCertConfig, IsCertSlotEmpty)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(mockCertConfig, GetContentProps)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue()));
    EXPECT_CALL(*mockIRamC, AllocateElement)
        .WillOnce(Return(ara::core::Result<RamCertId>::FromValue((RamCertId)32)));
    EXPECT_CALL(*mockIRamC, PopulateFromCertSlot)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, MarkElementReadOnly)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retVal = certslotm.loadCertSlot(dummyCertSlot1Ispec);
    ASSERT_TRUE(retVal.HasValue());
}

TEST_F(certSlotManager_UT, loadCertSlotEmpty)
{
    EXPECT_CALL(mockCertConfig, GetCertSlotId)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(dummyCertSlotId1)));
    EXPECT_CALL(mockCertConfig, IsCertSlotEmpty)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    auto retVal = certslotm.loadCertSlot(dummyCertSlot1Ispec);
    ASSERT_TRUE(retVal.HasValue());
}

TEST_F(certSlotManager_UT, loadCertSlotFailure)
{
    ara::core::InstanceSpecifier nonExistingISpec("nonExisting");
    EXPECT_CALL(mockCertConfig, GetCertSlotId)
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto retVal = certslotm.loadCertSlot(nonExistingISpec);
    ASSERT_FALSE(retVal.HasValue());
    EXPECT_EQ(retVal.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(certSlotManager_UT, incrementFailure)
{
    certslotm.incrementRefCount(dummyCertSlotId1);
}

TEST_F(certSlotManager_UT, incrementRefCountSuccess)
{
    const CertSlotId dummyCertSlotId = 10;

    EXPECT_CALL(mockCertConfig, IsCertSlotEmpty)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(mockCertConfig, GetContentProps)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<CertSlotContentProps>::FromValue()));
    EXPECT_CALL(*mockIRamC, AllocateElement)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<RamCertId>::FromValue((RamCertId)32)));
    EXPECT_CALL(*mockIRamC, PopulateFromCertSlot)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, MarkElementReadOnly)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    auto retVal = certslotm.loadCertSlot(dummyCertSlotId);
    auto retVal1 = certslotm.loadCertSlot(dummyCertSlotId1);

    certslotm.incrementRefCount(dummyCertSlotId);
}

TEST_F(certSlotManager_UT, decrementFailure)
{
    certslotm.decrementRefCount(dummyCertSlotId1);
}

TEST_F(certSlotManager_UT, decrementSuccess)
{
    const CertSlotId dummyCertSlotId = 10;

    EXPECT_CALL(mockCertConfig, IsCertSlotEmpty)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(mockCertConfig, GetContentProps)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<CertSlotContentProps>::FromValue()));
    EXPECT_CALL(*mockIRamC, AllocateElement)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<RamCertId>::FromValue((RamCertId)32)));
    EXPECT_CALL(*mockIRamC, PopulateFromCertSlot)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, MarkElementReadOnly)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, DecrementRefCount)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retVal = certslotm.loadCertSlot(dummyCertSlotId);
    auto retVal1 = certslotm.loadCertSlot(dummyCertSlotId1);

    certslotm.incrementRefCount(dummyCertSlotId);
    certslotm.decrementRefCount(dummyCertSlotId1);
    certslotm.decrementRefCount(dummyCertSlotId);
}

TEST_F(certSlotManager_UT, closeCertSlotFailure)
{
    bool input = true;
    certslotm.closeCertSlot(dummyCertSlotId1, input);
}

TEST_F(certSlotManager_UT, closeCertSlotSuccess)
{
    bool input = true;

    EXPECT_CALL(mockCertConfig, IsCertSlotEmpty)
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(mockCertConfig, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue()));
    EXPECT_CALL(*mockIRamC, AllocateElement)
        .Times(1)
        .WillOnce(Return(ara::core::Result<RamCertId>::FromValue((RamCertId)32)));
    EXPECT_CALL(*mockIRamC, PopulateFromCertSlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, MarkElementReadOnly)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, DecrementRefCount)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retVal1 = certslotm.loadCertSlot(dummyCertSlotId1);
    certslotm.closeCertSlot(dummyCertSlotId1, input);
}

TEST_F(certSlotManager_UT, closeCertSlotInputFailed)
{
    bool input = false;

    EXPECT_CALL(mockCertConfig, IsCertSlotEmpty)
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(mockCertConfig, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue()));
    EXPECT_CALL(*mockIRamC, AllocateElement)
        .Times(1)
        .WillOnce(Return(ara::core::Result<RamCertId>::FromValue((RamCertId)32)));
    EXPECT_CALL(*mockIRamC, PopulateFromCertSlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, MarkElementReadOnly)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, DecrementRefCount)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retVal1 = certslotm.loadCertSlot(dummyCertSlotId1);
    certslotm.closeCertSlot(dummyCertSlotId1, input);
}

TEST_F(certSlotManager_UT, getRuntimeVersionOfCertSlotFailure)
{
    auto retVal = certslotm.getRuntimeVersionOfCertSlot(dummyCertSlotId1);
    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(certSlotManager_UT, getRuntimeVersionOfCertSlotSuccess)
{
    EXPECT_CALL(mockCertConfig, IsCertSlotEmpty)
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(mockCertConfig, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue()));
    EXPECT_CALL(*mockIRamC, AllocateElement)
        .Times(1)
        .WillOnce(Return(ara::core::Result<RamCertId>::FromValue((RamCertId)32)));
    EXPECT_CALL(*mockIRamC, PopulateFromCertSlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, MarkElementReadOnly)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retVal1 = certslotm.loadCertSlot(dummyCertSlotId1);
    auto retVal = certslotm.getRuntimeVersionOfCertSlot(dummyCertSlotId1);

    ASSERT_TRUE(retVal.HasValue());
}

TEST_F(certSlotManager_UT, getCertIdFailure)
{
    auto retVal = certslotm.getCertId(dummyCertSlotId1);
    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(certSlotManager_UT, getCertIdSuccess)
{
    EXPECT_CALL(mockCertConfig, IsCertSlotEmpty)
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(mockCertConfig, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue()));
    EXPECT_CALL(*mockIRamC, AllocateElement)
        .Times(1)
        .WillOnce(Return(ara::core::Result<RamCertId>::FromValue((RamCertId)32)));
    EXPECT_CALL(*mockIRamC, PopulateFromCertSlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, MarkElementReadOnly)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retVal1 = certslotm.loadCertSlot(dummyCertSlotId1);
    auto retVal = certslotm.getCertId(dummyCertSlotId1);

    ASSERT_TRUE(retVal.HasValue());
}

TEST_F(certSlotManager_UT, openCertSlotFailure)
{
    bool rwAccess = true;

    auto retVal = certslotm.openCertSlot(dummyCertSlotId1, rwAccess);
    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(certSlotManager_UT, openCertSlotSuccess)
{
    bool rwAccess = true;

    EXPECT_CALL(mockCertConfig, IsCertSlotEmpty)
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(mockCertConfig, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue()));
    EXPECT_CALL(*mockIRamC, AllocateElement)
        .Times(1)
        .WillOnce(Return(ara::core::Result<RamCertId>::FromValue((RamCertId)32)));
    EXPECT_CALL(*mockIRamC, PopulateFromCertSlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockIRamC, MarkElementReadOnly)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retVal1 = certslotm.loadCertSlot(dummyCertSlotId1);
    certslotm.openCertSlot(dummyCertSlotId1, rwAccess);

    ASSERT_TRUE(retVal1.HasValue());
}

TEST_F(certSlotManager_UT, importToCertSlotFailure)
{
    RamCertId cachedRamCertId = 10;
    EXPECT_CALL(*mockIRamC, GetContentProps)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<CertMaterialProperties>::FromError(CryptoErrc::kUnreservedResource)));

    auto retVal = certslotm.importToCertSlot(dummyCertSlotId1, cachedRamCertId);
    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(certSlotManager_UT, importToCertSlotSuceess)
{
    RamCertId cachedRamCertId = 10;
    EXPECT_CALL(*mockIRamC, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertMaterialProperties>::FromValue()));
    EXPECT_CALL(*mockIRamC, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromValue()));
    EXPECT_CALL(mockCertConfig, Update)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retVal = certslotm.importToCertSlot(dummyCertSlotId1, cachedRamCertId);
    ASSERT_TRUE(retVal.HasValue());
}

TEST_F(certSlotManager_UT, importToCertSlotGetdatafailure)
{
    RamCertId cachedRamCertId = 10;
    EXPECT_CALL(*mockIRamC, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertMaterialProperties>::FromValue()));
    EXPECT_CALL(*mockIRamC, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
            CryptoErrc::kUnreservedResource)));

    auto retVal = certslotm.importToCertSlot(dummyCertSlotId1, cachedRamCertId);
    ASSERT_FALSE(retVal.HasValue());
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
