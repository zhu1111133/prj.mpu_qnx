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
/// @file
/// @brief     Unit test for CertificateContainer class
/// @author    VRTE security team
/// @copyright 2022
///

#include "MockCertLib.hpp"
#include "MockCertManagerConfig.hpp"
#include "MockCertSlotManager.hpp"
#include "MockCertificateIOIHandleIdUtils.hpp"
#include "MockIRamCertContainer.hpp"
#include "MockMemoryManager.hpp"
#include "ara/crypto/common/serializable.h"
#include "certificates/CertificateContainer.hpp"
#include "certificates/certstore/ICertificateIOIHandleIdUtils.hpp"
#include "certificates/certstore/IRamCertContainer.hpp"
#include "gtest/gtest.h"
#include <cstring>
#include <gmock/gmock.h>
#include <memory>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto::certstore;

using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::IgnoreResult;
using ::testing::NiceMock;
using ::testing::Return;

/// @brief Unit Test of class CertificateContainer
///
/// @defgroup CertificateContainer_Unit_Test KeySlot Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: CertificateContainer Unit Test
///      :id: TS_UNIT_CERTIFICATECONTAINER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_CERTIFICATECONTAINER
///
///      **Test Scope**
///
///      | Verify the behaviour of CertificateContainer. This tests all elements and methods of the
///      class.
///
///      **Test Design**
///
///      Google test with interfaces for class CertificateContainer.
///      Private methods are tested indirectly, as public methods get tested.
///      All dependencies have been mocked.
///
/// @endverbatim
class CertificateContainer_UT : public ::testing::Test
{
public:
protected:
    std::shared_ptr<CertificateContainer> m_cert_container; // class under test

    // mocks of dependencies
    std::shared_ptr<NiceMock<MockIMemoryManager>> m_mockMemMgr;
    std::shared_ptr<NiceMock<MockIRamCertContainer>> m_mockRamCertCont;
    std::shared_ptr<NiceMock<MockCertSlotManager>> m_mockCertSlotMgr;
    std::shared_ptr<NiceMock<certstore::MockCertManagerConfig>> m_mockCertMgrCfg;
    std::shared_ptr<NiceMock<MockCertLib>> m_mockCertLib;
    std::shared_ptr<NiceMock<MockCertificateIOIHandleIdUtils>> m_mockIOIUtils;
    // for test data
    std::shared_ptr<ara::crypto::ipc::CryptoDataType> mShmObj;
    ara::crypto::Guid mGuid;
    // setup and teardown

    virtual void SetUp()
    {
        mShmObj = std::make_shared<ara::crypto::ipc::CryptoDataType>();

        m_mockMemMgr = std::make_shared<NiceMock<MockIMemoryManager>>();
        m_mockRamCertCont = std::make_shared<NiceMock<MockIRamCertContainer>>();
        m_mockCertSlotMgr = std::make_shared<NiceMock<MockCertSlotManager>>();
        m_mockCertMgrCfg = std::make_shared<NiceMock<MockCertManagerConfig>>();
        m_mockCertLib = std::make_shared<NiceMock<MockCertLib>>();
        m_mockIOIUtils = std::make_shared<NiceMock<MockCertificateIOIHandleIdUtils>>();
        m_cert_container = std::make_shared<CertificateContainer>(*m_mockMemMgr,
                                                                  *m_mockRamCertCont,
                                                                  *m_mockCertSlotMgr,
                                                                  *m_mockCertMgrCfg,
                                                                  *m_mockCertLib,
                                                                  *m_mockIOIUtils);
    }
    virtual void TearDown()
    {
        // nothing to tear down , all are smart ptrs !
    }
};

// test strategy for UT :  test cases should be positive , negative, boundary value test cases

/**************************** Test cases for ParseCertificate *****************************/
TEST_F(CertificateContainer_UT, ParseCertificate_PEMEncodingInvokes_CertificatePemToDer)
{
    // test data :

    std::array<uint8_t, 5> certBuffer{0x22, 0x33, 0x44, 0x55, 0x66};
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to kFormatPemEncoded
    mShmObj->certAttr.certFormat = ara::crypto::Serializable::kFormatPemEncoded;
    // for sequence control
    InSequence s;
    EXPECT_CALL(*m_mockCertLib, CertificatePemToDer);
    EXPECT_CALL(*m_mockCertLib, DecodeCertificate);
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleSetMSB).Times(1);
    auto requestRes =
        m_cert_container->ParseCertificate(certBuffer, mShmObj->certAttr, mShmObj->KeyHandleId);
}

TEST_F(CertificateContainer_UT, ParseCertificate_PEMEncoding_ConversionFails)
{
    // test data :
    std::array<uint8_t, 5> certBuffer{0x22, 0x33, 0x44, 0x55, 0x66};
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to kFormatPemEncoded
    mShmObj->certAttr.certFormat = ara::crypto::Serializable::kFormatPemEncoded;
    // for sequence control
    InSequence s;
    // forcing CertificatePemToDer to return error by setting behavior of mock function
    ON_CALL(*m_mockCertLib, CertificatePemToDer)
        .WillByDefault(testing::Return(ara::core::Result<std::vector<uint8_t>>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource)));
    auto requestRes =
        m_cert_container->ParseCertificate(certBuffer, mShmObj->certAttr, mShmObj->KeyHandleId);
    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kInsufficientResource);
}

TEST_F(CertificateContainer_UT, ParseCertificate_UnsupportedFormat_Returns_)
{
    mShmObj->buffType.inOut_1.data();
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to non supported formats
    // !!! adjust this if more formats are supported in the future!!
    for (ara::crypto::Serializable::FormatId i = ara::crypto::Serializable::kFormatDefault;
         i <= ara::crypto::Serializable::kFormatRawValueOnly;
         i++)
    {
        mShmObj->certAttr.certFormat = static_cast<ara::crypto::Serializable::FormatId>(i);

        auto requestRes = m_cert_container->ParseCertificate(
            ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                           mShmObj->buffType.inOutSz_1},
            mShmObj->certAttr,
            mShmObj->KeyHandleId);
        EXPECT_FALSE(requestRes.HasValue());
        EXPECT_FALSE(requestRes.HasValue());
        EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
                  CryptoErrc::kUnknownIdentifier)
            << " In unsupported certificate format case, errorCode should not be 0 (set to "
               "appropriate "
               "error code), since returning 0 means no error. Extend test cases if the format "
               "being "
               "given as test input is supported now! "; // error code should be set hence not equal
                                                         // to
                                                         // 0
                                                         // todo : possibly expect an appropriate
                                                         // error code!
    }
}

TEST_F(CertificateContainer_UT, ParseCertificate_CertFormatDer_DoesNotCall_CertificatePemToDer)
{
    mShmObj->buffType.inOut_1.data();
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to
    mShmObj->certAttr.certFormat =
        ara::crypto::Serializable::kFormatDerEncoded; // format is arbitrary , does
                                                      // not matter in this case!
    // won't invoke CertificatePemToDer
    EXPECT_CALL(*m_mockCertLib, CertificatePemToDer).Times(0);
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleSetMSB).Times(1);
    auto requestRes = m_cert_container->ParseCertificate(
        ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                       mShmObj->buffType.inOutSz_1},
        mShmObj->certAttr,
        mShmObj->KeyHandleId);
}

// todo : as and when developer extends supported formats, extend test cases too !
// also depends on what you consider a Unit, should be handled at some place, better handled at
// every level.
TEST_F(CertificateContainer_UT, ParseCertificate_EmptyInput)
{
    // test data :
    mShmObj->buffType.inOut_1.data();
    mShmObj->buffType.inOutSz_1 = 0;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to kFormatPemEncoded
    mShmObj->certAttr.certFormat =
        ara::crypto::Serializable::kFormatPemEncoded; // format is arbitrary , does
                                                      // not matter in this case!
    auto requestRes = m_cert_container->ParseCertificate(
        ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                       mShmObj->buffType.inOutSz_1},
        mShmObj->certAttr,
        mShmObj->KeyHandleId);
    // if input is empty , error code must not be 0!
    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidArgument)
        << " Input is empty : i.e inSize is 0";
}

// During the course of development if the part of the code which may invoke this method with
// nullptr! Hence the test case
TEST_F(CertificateContainer_UT, ParseCertificate_NullInput)
{
    mShmObj->buffType.inOut_1.data();
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to kFormatPemEncoded
    mShmObj->certAttr.certFormat =
        ara::crypto::Serializable::kFormatPemEncoded; // format is arbitrary , does
                                                      // not matter in this case!
    auto requestRes = m_cert_container->ParseCertificate(
        ara::crypto::ReadOnlyMemRegion{nullptr, mShmObj->buffType.inOutSz_1},
        mShmObj->certAttr,
        mShmObj->KeyHandleId);
    // if input is empty , error code must not be 0!
    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidArgument)
        << " Input is nullptr ";
}

TEST_F(CertificateContainer_UT, ParseCertificate_DecodeCertificateReturningError)
{
    // test data :

    mShmObj->buffType.inOut_1.data();
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to kFormatPemEncoded
    mShmObj->certAttr.certFormat =
        ara::crypto::Serializable::kFormatPemEncoded; // can be der as well

    // all intermediate calls are configured to return value and ParseCertificate wont return error
    // until this call is hit now force mock to return error
    ON_CALL(*m_mockCertLib, DecodeCertificate)
        .WillByDefault(testing::Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource)));
    auto requestRes = m_cert_container->ParseCertificate(
        ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                       mShmObj->buffType.inOutSz_1},
        mShmObj->certAttr,
        mShmObj->KeyHandleId);
    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kInsufficientResource); // error code same as that being
                                                  // set for behavior of mock
}

// Public method  ParseCertificate invokes private method InstantiateCert
TEST_F(CertificateContainer_UT,
       ParseCertificate_DecodeCertificateReturningValue_invokesInstantiateCert)
{
    // test data :

    mShmObj->buffType.inOut_1.data();
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to kFormatPemEncoded
    mShmObj->certAttr.certFormat =
        ara::crypto::Serializable::kFormatPemEncoded; // can be der as well
    // private function InstantiateCert invokes Insert on ramcontainer
    EXPECT_CALL(*m_mockRamCertCont, Insert);
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleSetMSB).Times(1);
    auto requestRes = m_cert_container->ParseCertificate(
        ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                       mShmObj->buffType.inOutSz_1},
        mShmObj->certAttr,
        mShmObj->KeyHandleId);
}

TEST_F(CertificateContainer_UT, ParseCertificate_InstantiateCert_ErrorCase)
{
    // test data :

    mShmObj->buffType.inOut_1.data();
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to kFormatPemEncoded
    mShmObj->certAttr.certFormat =
        ara::crypto::Serializable::kFormatPemEncoded; // can be der as well
    // private function InstantiateCert invokes Insert on ramcontainer
    // force to return error
    ON_CALL(*m_mockRamCertCont, Insert)
        .WillByDefault(testing::Return(
            ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto requestRes = m_cert_container->ParseCertificate(
        ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                       mShmObj->buffType.inOutSz_1},
        mShmObj->certAttr,
        mShmObj->KeyHandleId);
    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kUnreservedResource); // error code same as that being
                                                // set for behavior of mock
}

TEST_F(CertificateContainer_UT, ParseCertificate_CertificateIDSet)
{
    // test data :

    mShmObj->buffType.inOut_1.data();
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to kFormatPemEncoded
    mShmObj->certAttr.certFormat =
        ara::crypto::Serializable::kFormatPemEncoded; // can be der as well
    // force certificate ID value through mock , otherwise by default returns a value set to 0
    RamCertId certId = 10;
    ON_CALL(*m_mockRamCertCont, Insert)
        .WillByDefault(testing::Return(ara::core::Result<RamCertId>::FromValue(RamCertId(certId))));
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleSetMSB)
        .Times(1)
        .WillOnce(Return(certId | kVolatileCertContainer));
    auto requestRes = m_cert_container->ParseCertificate(
        ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                       mShmObj->buffType.inOutSz_1},
        mShmObj->certAttr,
        mShmObj->KeyHandleId);
    // expect certificate ID , based on RAM / Persistent storage
    EXPECT_EQ(mShmObj->KeyHandleId, (certId | kVolatileCertContainer))
        << "certificate ID not set properly !";
}
TEST_F(CertificateContainer_UT, ParseCertificate_EverythingSucceedsNoErrorReturned)
{
    // test data :

    mShmObj->buffType.inOut_1.data();
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    // set certificate format to kFormatPemEncoded
    mShmObj->certAttr.certFormat =
        ara::crypto::Serializable::kFormatPemEncoded; // can be der as well
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleSetMSB)
        .Times(1)
        .WillOnce(Return(kVolatileCertContainer));
    // force certificate ID value through mock
    auto requestRes = m_cert_container->ParseCertificate(
        ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                       mShmObj->buffType.inOutSz_1},
        mShmObj->certAttr,
        mShmObj->KeyHandleId);

    EXPECT_TRUE(requestRes.HasValue());
}

/**************************** Test cases for ImportPersistent *****************************/
TEST_F(CertificateContainer_UT, ImportPersistent_loadCertSlot_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertSlotMgr, loadCertSlot(An<const ara::core::InstanceSpecifier&>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromError(CryptoErrc::kInvalidArgument)));
    auto requestRes = m_cert_container->ImportPersistent(instSpec.Value(), certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidArgument);
}

TEST_F(CertificateContainer_UT, ImportPersistent_getRuntimeVersionOfCertSlot_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertSlotMgr, getRuntimeVersionOfCertSlot)
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<CertSlotId>::FromError(CryptoErrc::kIncompatibleObject)));

    auto requestRes = m_cert_container->ImportPersistent(instSpec.Value(), certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kIncompatibleObject);
}

TEST_F(CertificateContainer_UT, ImportPersistent_openCertSlot_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertSlotMgr, openCertSlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kBusyResource)));

    auto requestRes = m_cert_container->ImportPersistent(instSpec.Value(), certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kBusyResource);
}

TEST_F(CertificateContainer_UT, ImportPersistent_CertificateHandleIsVolatile_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    // only certs in volatile can be persisted. fail:
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(false));

    auto requestRes = m_cert_container->ImportPersistent(instSpec.Value(), certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kAccessViolation);
}

TEST_F(CertificateContainer_UT, ImportPersistent_GetContentProps_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockRamCertCont, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertMaterialProperties>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto requestRes = m_cert_container->ImportPersistent(instSpec.Value(), certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnreservedResource);
}

TEST_F(CertificateContainer_UT, ImportPersistent_SetContentProps_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockRamCertCont, SetContentProps)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto requestRes = m_cert_container->ImportPersistent(instSpec.Value(), certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnreservedResource);
}

TEST_F(CertificateContainer_UT, ImportPersistent_importToCertSlot_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertSlotMgr, importToCertSlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kBusyResource)));

    auto requestRes = m_cert_container->ImportPersistent(instSpec.Value(), certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kBusyResource);
}

TEST_F(CertificateContainer_UT, ImportPersistent_success)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    auto requestRes = m_cert_container->ImportPersistent(instSpec.Value(), certInterfaceId);

    EXPECT_TRUE(requestRes.HasValue());
}

/**************************** Test cases for ImportVolatile *****************************/
TEST_F(CertificateContainer_UT, ImportVolatile_CertificateHandleIsVolatile_failed)
{
    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(false));
    auto requestRes = m_cert_container->ImportVolatile(certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kResourceFault);
}

TEST_F(CertificateContainer_UT, ImportVolatile_GetContentProps_failed)
{
    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockRamCertCont, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertMaterialProperties>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto requestRes = m_cert_container->ImportVolatile(certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnreservedResource);
}

TEST_F(CertificateContainer_UT, ImportVolatile_SetContentProps_failed)
{
    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockRamCertCont, SetContentProps)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto requestRes = m_cert_container->ImportVolatile(certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnreservedResource);
}

TEST_F(CertificateContainer_UT, ImportVolatile_IncrementRefCount_failed)
{
    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockRamCertCont, IncrementRefCount)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto requestRes = m_cert_container->ImportVolatile(certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnreservedResource);
}

TEST_F(CertificateContainer_UT, ImportVolatile_success)
{
    const svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    auto requestRes = m_cert_container->ImportVolatile(certInterfaceId);

    EXPECT_TRUE(requestRes.HasValue());
}

/**************************** Test cases for LoadCertificate *****************************/
TEST_F(CertificateContainer_UT, LoadCertificate_loadCertSlot_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    ara::crypto::ipc::certificateAttributes certAttr;

    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertSlotMgr, loadCertSlot(An<const ara::core::InstanceSpecifier&>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromError(CryptoErrc::kInvalidArgument)));

    auto requestRes =
        m_cert_container->LoadCertificate(instSpec.Value(), certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidArgument);
}

TEST_F(CertificateContainer_UT, LoadCertificate_getRuntimeVersionOfCertSlot_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    ara::crypto::ipc::certificateAttributes certAttr;

    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertSlotMgr, getRuntimeVersionOfCertSlot)
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<CertSlotId>::FromError(CryptoErrc::kIncompatibleObject)));

    auto requestRes =
        m_cert_container->LoadCertificate(instSpec.Value(), certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kIncompatibleObject);
}

TEST_F(CertificateContainer_UT, LoadCertificate_openCertSlot_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    ara::crypto::ipc::certificateAttributes certAttr;

    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertSlotMgr, openCertSlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kBusyResource)));

    auto requestRes =
        m_cert_container->LoadCertificate(instSpec.Value(), certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kBusyResource);
}

TEST_F(CertificateContainer_UT, LoadCertificate_GetContentProps_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    ara::crypto::ipc::certificateAttributes certAttr;

    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromError(
            ara::crypto::CryptoErrc::kInvalidInputSize)));

    auto requestRes =
        m_cert_container->LoadCertificate(instSpec.Value(), certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidInputSize);
}

TEST_F(CertificateContainer_UT, LoadCertificate_GetContentProps_certificateType_unsupported)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    ara::crypto::ipc::certificateAttributes certAttr;

    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    CertSlotContentProps contentProps;
    contentProps.certificateType = CertificateType::kCvcCertificate;
    contentProps.isRoot = false;
    contentProps.certificateSize = 10;
    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue(contentProps)));

    auto requestRes =
        m_cert_container->LoadCertificate(instSpec.Value(), certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnsupportedFormat);
}

TEST_F(CertificateContainer_UT, LoadCertificate_GetCertMaterial_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    ara::crypto::ipc::certificateAttributes certAttr;

    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertMgrCfg, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::vector<std::uint8_t>>::FromError(
            ara::crypto::CryptoErrc::kInvalidInputSize)));

    auto requestRes =
        m_cert_container->LoadCertificate(instSpec.Value(), certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidInputSize);
}

TEST_F(CertificateContainer_UT, LoadCertificate_DecodeCertificate_failed)
{
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

    ara::crypto::ipc::certificateAttributes certAttr;

    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    EXPECT_CALL(*m_mockCertLib, DecodeCertificate)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource)));

    auto requestRes =
        m_cert_container->LoadCertificate(instSpec.Value(), certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kInsufficientResource);
}

/**************************** Test cases for CleanupVolatileStorage *****************************/
TEST_F(CertificateContainer_UT, CleanupVolatileStorage_success)
{
    auto requestRes = m_cert_container->CleanupVolatileStorage();

    EXPECT_TRUE(requestRes.HasValue());
}

/**************************** Test cases for Remove *****************************/
TEST_F(CertificateContainer_UT, Remove_GetContentProps_failed)
{
    CertificateIOIHandleId certInterfaceHandle = 0;
    bool certificateFound;

    // remove volatile cert
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*m_mockRamCertCont, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertMaterialProperties>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto requestRes = m_cert_container->Remove(certInterfaceHandle, certificateFound);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnreservedResource);
}

TEST_F(CertificateContainer_UT, Remove_SetContentProps_failed)
{
    CertificateIOIHandleId certInterfaceHandle = 0;
    bool certificateFound;

    // remove volatile cert
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*m_mockRamCertCont, SetContentProps)
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUsageViolation)));

    auto requestRes = m_cert_container->Remove(certInterfaceHandle, certificateFound);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUsageViolation);
}

TEST_F(CertificateContainer_UT, Remove_volatile_success)
{
    CertificateIOIHandleId certInterfaceHandle = 0;
    bool certificateFound;

    // remove volatile cert
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(true));

    auto requestRes = m_cert_container->Remove(certInterfaceHandle, certificateFound);

    EXPECT_TRUE(requestRes.HasValue());
}

TEST_F(CertificateContainer_UT, Remove_persistent_GetInstanceSpecifier_failed)
{
    CertificateIOIHandleId certInterfaceHandle = 0;
    bool certificateFound;

    // remove persistent cert
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument)));

    auto requestRes = m_cert_container->Remove(certInterfaceHandle, certificateFound);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidArgument);
}

TEST_F(CertificateContainer_UT, Remove_persistent_Insert_failed)
{
    CertificateIOIHandleId certInterfaceHandle = 0;
    bool certificateFound;

    // remove persistent cert
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*m_mockRamCertCont, Insert)
        .Times(1)
        .WillOnce(testing::Return(ara::core::Result<RamCertId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource))); // extend for more error codes if
                                                             // necessary

    auto requestRes = m_cert_container->Remove(certInterfaceHandle, certificateFound);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnreservedResource);
}

TEST_F(CertificateContainer_UT, Remove_persistent_loadCertSlot_failed)
{
    CertificateIOIHandleId certInterfaceHandle = 0;
    bool certificateFound;

    // remove persistent cert
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*m_mockCertSlotMgr, loadCertSlot(An<const ara::core::InstanceSpecifier&>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromError(CryptoErrc::kInvalidArgument)));

    auto requestRes = m_cert_container->Remove(certInterfaceHandle, certificateFound);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidArgument);
}

TEST_F(CertificateContainer_UT, Remove_persistent_importPersistent_volatile)
{
    CertificateIOIHandleId certInterfaceHandle = 0;
    bool certificateFound;

    // the first call refers to the cert we want to remove => it has to be persistent
    // the second time is in private method importPersistent. we persist a dummy volatile cert.
    // false => the dummy is actually persistent, error
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile)
        .Times(2)
        .WillRepeatedly(Return(false));

    auto requestRes = m_cert_container->Remove(certInterfaceHandle, certificateFound);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kAccessViolation);
}

TEST_F(CertificateContainer_UT, Remove_persistent_success)
{
    CertificateIOIHandleId certInterfaceHandle = 0;
    bool certificateFound;

    // check dummy volatile cert, called 2nd
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(true));
    // remove persistent cert, called first
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile)
        .Times(1)
        .WillOnce(Return(false))
        .RetiresOnSaturation();

    auto requestRes = m_cert_container->Remove(certInterfaceHandle, certificateFound);

    EXPECT_TRUE(requestRes.HasValue());
}

/**************************** Test cases for FindCertBySn *****************************/
TEST_F(CertificateContainer_UT, FindCertBySn_emptySN)
{
    ara::crypto::ipc::certificateAttributes certAttr;
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    // Find a certificate by its serial number and issue DN => we need to initialize these two
    std::array<uint8_t, 0> serialNumber = {};
    certAttr.serialNumberSize = serialNumber.size();
    std::memcpy(certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size());

    std::array<uint8_t, 5> dn = {0x21, 0x32, 0x43, 0x54, 0x65};
    certAttr.issuerDnSize = dn.size();
    std::memcpy(certAttr.issuerDn.data(), dn.data(), dn.size());

    auto requestRes = m_cert_container->FindCertBySn(certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kIncompatibleArguments);
}

TEST_F(CertificateContainer_UT, FindCertBySn_EmptyDN)
{
    ara::crypto::ipc::certificateAttributes certAttr;
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    // Find a certificate by its serial number and issue DN => we need to initialize these two
    std::array<uint8_t, 6> serialNumber = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    certAttr.serialNumberSize = serialNumber.size();
    std::memcpy(certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size());

    std::array<uint8_t, 0> dn = {};
    certAttr.issuerDnSize = dn.size();
    std::memcpy(certAttr.issuerDn.data(), dn.data(), dn.size());

    auto requestRes = m_cert_container->FindCertBySn(certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kIncompatibleArguments);
}

TEST_F(CertificateContainer_UT, FindCertBySn_FindCert_not_found)
{
    ara::crypto::ipc::certificateAttributes certAttr;
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    // Find a certificate by its serial number and issue DN => we need to initialize these two
    std::array<uint8_t, 6> serialNumber = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    certAttr.serialNumberSize = serialNumber.size();
    std::memcpy(certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size());

    std::array<uint8_t, 5> dn = {0x21, 0x32, 0x43, 0x54, 0x65};
    certAttr.issuerDnSize = dn.size();
    std::memcpy(certAttr.issuerDn.data(), dn.data(), dn.size());

    // not found in volatile
    EXPECT_CALL(*m_mockRamCertCont, FindCert)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<CertSlotId>::FromError(ara::crypto::CryptoErrc::kUnknownIdentifier)));

    // not found in persistent either
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<CertSlotId>::FromError(ara::crypto::CryptoErrc::kUnknownIdentifier)));

    auto requestRes = m_cert_container->FindCertBySn(certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnknownIdentifier);
}

TEST_F(CertificateContainer_UT, FindCertBySn_FoundVolatile_GetData_failed)
{
    ara::crypto::ipc::certificateAttributes certAttr;
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    RamCertId certId = 78;

    // Find a certificate by its serial number and issue DN => we need to initialize these two
    std::array<uint8_t, 6> serialNumber = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    certAttr.serialNumberSize = serialNumber.size();
    std::memcpy(certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size());

    std::array<uint8_t, 5> dn = {0x21, 0x32, 0x43, 0x54, 0x65};
    certAttr.issuerDnSize = dn.size();
    std::memcpy(certAttr.issuerDn.data(), dn.data(), dn.size());

    // found in volatile
    EXPECT_CALL(*m_mockRamCertCont, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certId))));

    // unable to get data
    EXPECT_CALL(*m_mockRamCertCont, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
            ara::crypto::CryptoErrc::kBusyResource)));

    auto requestRes = m_cert_container->FindCertBySn(certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kBusyResource);
}

TEST_F(CertificateContainer_UT, FindCertBySn_FoundVolatile_DecodeCertificate_failed)
{
    ara::crypto::ipc::certificateAttributes certAttr;
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    RamCertId certId = 78;

    // Find a certificate by its serial number and issue DN => we need to initialize these two
    std::array<uint8_t, 6> serialNumber = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    certAttr.serialNumberSize = serialNumber.size();
    std::memcpy(certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size());

    std::array<uint8_t, 5> dn = {0x21, 0x32, 0x43, 0x54, 0x65};
    certAttr.issuerDnSize = dn.size();
    std::memcpy(certAttr.issuerDn.data(), dn.data(), dn.size());

    // found in volatile
    EXPECT_CALL(*m_mockRamCertCont, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certId))));

    // unable to decode certificate
    EXPECT_CALL(*m_mockCertLib, DecodeCertificate)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource)));

    auto requestRes = m_cert_container->FindCertBySn(certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kInsufficientResource);
}

TEST_F(CertificateContainer_UT, FindCertBySn_FoundVolatile_IncrementRefCount_failed)
{
    ara::crypto::ipc::certificateAttributes certAttr;
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    RamCertId certId = 78;

    // Find a certificate by its serial number and issue DN => we need to initialize these two
    std::array<uint8_t, 6> serialNumber = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    certAttr.serialNumberSize = serialNumber.size();
    std::memcpy(certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size());

    std::array<uint8_t, 5> dn = {0x21, 0x32, 0x43, 0x54, 0x65};
    certAttr.issuerDnSize = dn.size();
    std::memcpy(certAttr.issuerDn.data(), dn.data(), dn.size());

    // found in volatile
    EXPECT_CALL(*m_mockRamCertCont, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certId))));

    EXPECT_CALL(*m_mockRamCertCont, IncrementRefCount)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto requestRes = m_cert_container->FindCertBySn(certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnreservedResource);
}

TEST_F(CertificateContainer_UT, FindCertBySn_FoundVolatile_success)
{
    ara::crypto::ipc::certificateAttributes certAttr;
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    RamCertId certId = 78;

    // Find a certificate by its serial number and issue DN => we need to initialize these two
    std::array<uint8_t, 6> serialNumber = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    certAttr.serialNumberSize = serialNumber.size();
    std::memcpy(certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size());

    std::array<uint8_t, 5> dn = {0x21, 0x32, 0x43, 0x54, 0x65};
    certAttr.issuerDnSize = dn.size();
    std::memcpy(certAttr.issuerDn.data(), dn.data(), dn.size());

    // found in volatile
    EXPECT_CALL(*m_mockRamCertCont, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certId))));

    auto requestRes = m_cert_container->FindCertBySn(certAttr, certInterfaceId);

    EXPECT_TRUE(requestRes.HasValue());
}

TEST_F(CertificateContainer_UT, FindCertBySn_persistent_GetInstanceSpecifier_failed)
{
    ara::crypto::ipc::certificateAttributes certAttr;
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    RamCertId certId = 785;

    // Find a certificate by its serial number and issue DN => we need to initialize these two
    std::array<uint8_t, 6> serialNumber = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    certAttr.serialNumberSize = serialNumber.size();
    std::memcpy(certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size());

    std::array<uint8_t, 5> dn = {0x21, 0x32, 0x43, 0x54, 0x65};
    certAttr.issuerDnSize = dn.size();
    std::memcpy(certAttr.issuerDn.data(), dn.data(), dn.size());

    // not found in volatile
    EXPECT_CALL(*m_mockRamCertCont, FindCert)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<CertSlotId>::FromError(ara::crypto::CryptoErrc::kUnknownIdentifier)));

    // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument)));

    auto requestRes = m_cert_container->FindCertBySn(certAttr, certInterfaceId);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidArgument);
}

TEST_F(CertificateContainer_UT, FindCertBySn_persistent_success)
{
    ara::crypto::ipc::certificateAttributes certAttr;
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;

    RamCertId certId = 785;

    // Find a certificate by its serial number and issue DN => we need to initialize these two
    std::array<uint8_t, 6> serialNumber = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    certAttr.serialNumberSize = serialNumber.size();
    std::memcpy(certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size());

    std::array<uint8_t, 5> dn = {0x21, 0x32, 0x43, 0x54, 0x65};
    certAttr.issuerDnSize = dn.size();
    std::memcpy(certAttr.issuerDn.data(), dn.data(), dn.size());

    // not found in volatile
    EXPECT_CALL(*m_mockRamCertCont, FindCert)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<CertSlotId>::FromError(ara::crypto::CryptoErrc::kUnknownIdentifier)));

    // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certId))));

    auto requestRes = m_cert_container->FindCertBySn(certAttr, certInterfaceId);

    EXPECT_TRUE(requestRes.HasValue());
}

/**************************** Test cases for VerifyCert *****************************/
TEST_F(CertificateContainer_UT, VerifyCert_userVolatile_GetData_failed)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(true));
    // unable to get data
    EXPECT_CALL(*m_mockRamCertCont, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
            ara::crypto::CryptoErrc::kBusyResource)));

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kBusyResource);
}

TEST_F(CertificateContainer_UT, VerifyCert_userVolatile_rootVolatile_GetData_failed)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(2).WillRepeatedly(Return(true));
    // second call, root cert
    // unable to get data
    EXPECT_CALL(*m_mockRamCertCont, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
            ara::crypto::CryptoErrc::kBusyResource)));
    // first call, user cert
    EXPECT_CALL(*m_mockRamCertCont, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromValue()))
        .RetiresOnSaturation();

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kBusyResource);
}

TEST_F(CertificateContainer_UT, VerifyCert_userVolatile_rootVolatile_kExpired)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(2).WillRepeatedly(Return(true));
    // second call, root cert
    // unable to get data
    // first call, user cert
    EXPECT_CALL(*m_mockRamCertCont, GetCertMaterial)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromValue()));

    EXPECT_CALL(*m_mockCertLib, VerifyCert)
        .Times(1)
        .WillOnce(Return(ara::crypto::x509::Certificate::Status::kExpired));

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_TRUE(requestRes.HasValue());
    EXPECT_EQ(requestRes.Value(), ara::crypto::x509::Certificate::Status::kExpired);
}

TEST_F(CertificateContainer_UT, VerifyCert_userVolatile_rootVolatile_kValid)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(2).WillRepeatedly(Return(true));
    // second call, root cert
    // first call, user cert
    EXPECT_CALL(*m_mockRamCertCont, GetCertMaterial)
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromValue()));

    EXPECT_CALL(*m_mockCertLib, VerifyCert)
        .Times(1)
        .WillOnce(Return(ara::crypto::x509::Certificate::Status::kValid));

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_TRUE(requestRes.HasValue());
    EXPECT_EQ(requestRes.Value(), ara::crypto::x509::Certificate::Status::kValid);
}

TEST_F(CertificateContainer_UT, VerifyCert_userPersistent_GetCertMaterial_failed)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*m_mockCertMgrCfg, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::vector<std::uint8_t>>::FromError(
            ara::crypto::CryptoErrc::kInvalidInputSize)));

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidInputSize);
}

TEST_F(CertificateContainer_UT, VerifyCert_userPersistent_GetCertFormat_failed)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnsupported);
}

TEST_F(CertificateContainer_UT, VerifyCert_userPersistent_rootPersistent_GetCertMaterial_failed)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile)
        .Times(2)
        .WillRepeatedly(Return(false));

    // second call for root cert
    EXPECT_CALL(*m_mockCertMgrCfg, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::vector<std::uint8_t>>::FromError(
            ara::crypto::CryptoErrc::kInvalidInputSize)));

    // first call for user cert
    EXPECT_CALL(*m_mockCertMgrCfg, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::vector<std::uint8_t>>::FromValue()))
        .RetiresOnSaturation();

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kInvalidInputSize);
}

TEST_F(CertificateContainer_UT, VerifyCert_userPersistent_rootPersistent_GetCertFormat_failed)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile)
        .Times(2)
        .WillRepeatedly(Return(false));

    // second call for root cert
    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    // first call for user cert
    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(
            ara::crypto::Serializable::kFormatDerEncoded)))
        .RetiresOnSaturation();

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnsupported);
}

TEST_F(CertificateContainer_UT, VerifyCert_userPersistent_rootPersistent_GetCertFormat_mixed)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile)
        .Times(2)
        .WillRepeatedly(Return(false));

    // second call for root cert
    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(
            ara::crypto::Serializable::kFormatPemEncoded)));

    // first call for user cert
    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(
            ara::crypto::Serializable::kFormatDerEncoded)))
        .RetiresOnSaturation();

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_FALSE(requestRes.HasValue());
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()), CryptoErrc::kUnsupportedFormat);
}

TEST_F(CertificateContainer_UT, VerifyCert_userPersistent_rootPersistent_kNoTrust)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile)
        .Times(2)
        .WillRepeatedly(Return(false));

    EXPECT_CALL(*m_mockCertLib, VerifyCert)
        .Times(1)
        .WillOnce(Return(ara::crypto::x509::Certificate::Status::kNoTrust));

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_TRUE(requestRes.HasValue());
    EXPECT_EQ(requestRes.Value(), ara::crypto::x509::Certificate::Status::kNoTrust);
}

TEST_F(CertificateContainer_UT, VerifyCert_userPersistent_rootPersistent_kInvalid)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    certstore::CertificateIOIHandleId rootCertId = 0x01;
    bool skipFlag = false;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile)
        .Times(2)
        .WillRepeatedly(Return(false));

    EXPECT_CALL(*m_mockCertLib, VerifyCert)
        .Times(1)
        .WillOnce(Return(ara::crypto::x509::Certificate::Status::kInvalid));

    auto requestRes = m_cert_container->VerifyCert(certId, rootCertId, skipFlag, rootCertCustomTime, userCertCustomTime);

    EXPECT_TRUE(requestRes.HasValue());
    EXPECT_EQ(requestRes.Value(), ara::crypto::x509::Certificate::Status::kInvalid);
}

TEST_F(CertificateContainer_UT, ParseCustomCertExtensionskInvalidCertid)
{
    certstore::CertificateIOIHandleId certId = 0;
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;
    EXPECT_CALL(*m_mockRamCertCont, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
            ara::crypto::CryptoErrc::kBusyResource)));

    auto requestRes = m_cert_container->ParseCustomCertExtensions(certId, mShmObj->buffType);

    EXPECT_FALSE(requestRes.HasValue());
}

TEST_F(CertificateContainer_UT, ParseCustomCertExtensionskInvalidParseExtension)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;
    EXPECT_CALL(*m_mockCertLib, ParseCustomCertExtensions)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault)));

    auto requestRes = m_cert_container->ParseCustomCertExtensions(certId, mShmObj->buffType);

    EXPECT_FALSE(requestRes.HasValue());
}

TEST_F(CertificateContainer_UT, ParseCustomCertExtensionskvalidParseExtension)
{
    certstore::CertificateIOIHandleId certId = 0x18;
    mShmObj->buffType.inOutSz_1 = 10;
    mShmObj->ErrorCode = CryptoErrc::kNoError;

    EXPECT_CALL(*m_mockCertLib, ParseCustomCertExtensions)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto requestRes = m_cert_container->ParseCustomCertExtensions(certId, mShmObj->buffType);

    EXPECT_TRUE(requestRes.HasValue());
}

/**************************** Test cases for ExportPublicly *****************************/
TEST_F(CertificateContainer_UT, ExportPublicly_FindCert_failed)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatPemEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};

    // not found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<CertSlotId>::FromError(ara::crypto::CryptoErrc::kUnknownIdentifier)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kUnknownIdentifier);
}


TEST_F(CertificateContainer_UT, ExportPublicly_GetInstanceSpecifier_failed)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatPemEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};

    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);             
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kInvalidArgument);
}

TEST_F(CertificateContainer_UT, ExportPublicly_loadOpenCertSlot_failed)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatPemEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromValue(ara::core::InstanceSpecifier("NIST/PKITS/CertSetAsRoot"))));
    
    EXPECT_CALL(*m_mockCertSlotMgr, loadCertSlot(An<const ara::core::InstanceSpecifier&>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromError(CryptoErrc::kInvalidArgument)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);             
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kInvalidArgument);
}

TEST_F(CertificateContainer_UT, ExportPublicly_GetContentProps_failed)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatPemEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromValue(ara::core::InstanceSpecifier("NIST/PKITS/CertSetAsRoot"))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromError(
            ara::crypto::CryptoErrc::kInvalidInputSize)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);             
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kInvalidInputSize);
}


TEST_F(CertificateContainer_UT, ExportPublicly_GetContentProps_certificateType)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatPemEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromValue(ara::core::InstanceSpecifier("NIST/PKITS/CertSetAsRoot"))));

    CertSlotContentProps contentProps;
    contentProps.certificateType = CertificateType::kCvcCertificate;
    contentProps.isRoot = false;
    contentProps.certificateSize = 10;

    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue(contentProps)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);             
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kUnsupportedFormat);
}


TEST_F(CertificateContainer_UT, ExportPublicly_GetCertFormat_failed)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatPemEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromValue(ara::core::InstanceSpecifier("NIST/PKITS/CertSetAsRoot"))));

    CertSlotContentProps contentProps;
    contentProps.certificateType = CertificateType::kX509Certificate;
    contentProps.isRoot = false;
    contentProps.certificateSize = 10;

    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue(contentProps)));

    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);             
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kUnsupported);
}


TEST_F(CertificateContainer_UT, ExportPublicly_GetCertMaterial_failed)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatPemEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");
    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromValue(ara::core::InstanceSpecifier("NIST/PKITS/CertSetAsRoot"))));
    
    CertSlotContentProps contentProps;
    contentProps.certificateType = CertificateType::kX509Certificate;
    contentProps.isRoot = false;
    contentProps.certificateSize = 10;

    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue(contentProps)));

    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(
            ara::crypto::Serializable::kFormatDerEncoded)))
        .RetiresOnSaturation();

    EXPECT_CALL(*m_mockCertMgrCfg, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::vector<std::uint8_t>>::FromError(
            ara::crypto::CryptoErrc::kInvalidInputSize)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);             
    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kInvalidInputSize);
}

TEST_F(CertificateContainer_UT, ExportPublicly_CertificateDerToPem_failed)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatPemEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromValue(ara::core::InstanceSpecifier("NIST/PKITS/CertSetAsRoot"))));

    CertSlotContentProps contentProps;
    contentProps.certificateType = CertificateType::kX509Certificate;
    contentProps.isRoot = false;
    contentProps.certificateSize = 10;

    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue(contentProps)));

    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(
            ara::crypto::Serializable::kFormatDerEncoded)))
        .RetiresOnSaturation();

    EXPECT_CALL(*m_mockCertLib, CertificateDerToPem)
         .Times(1)
        .WillOnce(Return(ara::core::Result<std::vector<uint8_t>>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);

    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kInsufficientResource);
}

TEST_F(CertificateContainer_UT, ExportPublicly_kUnsupportedFormat)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatDerEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromValue(ara::core::InstanceSpecifier("NIST/PKITS/CertSetAsRoot"))));

    CertSlotContentProps contentProps;
    contentProps.certificateType = CertificateType::kX509Certificate;
    contentProps.isRoot = false;
    contentProps.certificateSize = 10;

    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue(contentProps)));

    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(
            ara::crypto::Serializable::kFormatRawValueOnly)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);

    EXPECT_EQ(static_cast<CryptoErrc>(requestRes.Error().Value()),
              CryptoErrc::kUnsupportedFormat);
}

TEST_F(CertificateContainer_UT, ExportPublicly_CertificateDerToDer_Success)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatDerEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromValue(ara::core::InstanceSpecifier("NIST/PKITS/CertSetAsRoot"))));

    CertSlotContentProps contentProps;
    contentProps.certificateType = CertificateType::kX509Certificate;
    contentProps.isRoot = false;
    contentProps.certificateSize = 10;

    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue(contentProps)));

    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(
            ara::crypto::Serializable::kFormatDerEncoded)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);
    EXPECT_TRUE(requestRes.HasValue());
}

TEST_F(CertificateContainer_UT, ExportPublicly_CertificateDerToPem_Success)
{
    svc::crypto::certstore::CertificateIOIHandleId certInterfaceId = 0;
    const ara::crypto::Serializable::FormatId formatId{ara::crypto::Serializable::kFormatPemEncoded};
    ara::crypto::ReadWriteMemRegion rawDerCert{};
    ara::core::String issuerDn{};
    ara::core::Vector<ara::core::Byte> serialNumber{};
    auto instSpec = ara::core::InstanceSpecifier::Create("instanceSpecifier");

    // expect instance specifier to be valid
    EXPECT_EQ(instSpec.HasValue(), true);

     // found in persistent
    EXPECT_CALL(*m_mockCertMgrCfg, FindCert)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotId>::FromValue(RamCertId(certInterfaceId))));

    EXPECT_CALL(*m_mockCertMgrCfg, GetInstanceSpecifier)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromValue(ara::core::InstanceSpecifier("NIST/PKITS/CertSetAsRoot"))));

    CertSlotContentProps contentProps;
    contentProps.certificateType = CertificateType::kX509Certificate;
    contentProps.isRoot = false;
    contentProps.certificateSize = 10;

    EXPECT_CALL(*m_mockCertMgrCfg, GetContentProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CertSlotContentProps>::FromValue(contentProps)));

    EXPECT_CALL(*m_mockCertMgrCfg, GetCertFormat)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(
            ara::crypto::Serializable::kFormatDerEncoded)));

    auto requestRes = m_cert_container->ExportPublicly(certInterfaceId,
                                                       formatId,
                                                       serialNumber,
                                                       issuerDn,
                                                       rawDerCert);
    EXPECT_TRUE(requestRes.HasValue());
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
