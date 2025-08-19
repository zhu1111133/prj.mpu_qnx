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
/// @brief     Unit test  for RamCertContainer class
/// @author    VRTE security team
/// @copyright 2022
///

// mocks
#include "MockCertLib.hpp"
#include "MockCertManagerConfig.hpp"
#include "MockMemoryManager.hpp"

#include "certificates/certstore/RamCertContainer.hpp"
#include "gtest/gtest.h"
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
namespace certstore = svc::crypto::certstore;
namespace keystore = svc::crypto::keystore;
// namespace alias instead of keyword "using namespace"

using ::testing::_;
using ::testing::DoAll;
using ::testing::IgnoreResult;
using ::testing::NiceMock;
using ::testing::Return;

class TestRamCertContainer : public ::testing::Test
{
public:
protected:
    std::unique_ptr<certstore::RamCertContainer> m_ram_cert_container; // class under test

    // mocks of dependencies
    std::shared_ptr<NiceMock<keystore::MockIMemoryManager>> m_mockMemMgr;
    std::unique_ptr<NiceMock<certstore::MockCertManagerConfig>> m_mockCertMgrCfg;
    std::shared_ptr<NiceMock<certstore::MockCertLib>> m_mockCertLib;

    // for test data

    // setup and teardown
    virtual void SetUp()
    {
        std::unique_ptr<certstore::ICertManagerConfig> imgrcfg =
            std::make_unique<certstore::MockCertManagerConfig>();
        m_mockCertLib = std::make_shared<NiceMock<certstore::MockCertLib>>();
        m_mockCertMgrCfg = std::make_unique<NiceMock<certstore::MockCertManagerConfig>>();
        m_mockMemMgr = std::make_shared<NiceMock<keystore::MockIMemoryManager>>();

        m_ram_cert_container = std::make_unique<certstore::RamCertContainer>(*m_mockMemMgr,
                                                                             *m_mockCertMgrCfg,
                                                                             *m_mockCertLib);
    }
    virtual void TearDown()
    {
        // nothing to tear down , all are smart ptrs!
    }
};

// test strategy for UT :  test cases should be positive , negative, boundary value test cases

TEST_F(TestRamCertContainer, InsertCallsAllocate)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                 certificateRow);
}

// todo :  fixme : this case is not achievable with mocks, may be needs refactoring or stubs
TEST_F(TestRamCertContainer, InsertCallsAllocate_HandleOverflow)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    ON_CALL(*m_mockMemMgr, allocateMemory).WillByDefault(testing::Return(nullptr));
    auto insert_result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);
    // assert
    ASSERT_FALSE(insert_result.HasValue())
        << "Should Not contain Value when allocate Memory fails ";
    ASSERT_EQ(insert_result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestRamCertContainer, InsertCallsAllocate_MemoryManagerAllocateNull)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    size_t certDataSize = 5;
    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    ON_CALL(*m_mockMemMgr, allocateMemory)
        .WillByDefault(testing::Return(keystore::IMemoryManager::MemoryHandleType(nullptr)));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);
    // assert
    EXPECT_EQ(result.HasValue(), false) << " ara::core::Result must contain error(Not a value) "
                                           "when allocateMemory fails/returns nullptr ";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource)
        << "Error code must be set accordingly ";
}

TEST_F(TestRamCertContainer, Insert_withInvalidParameters_certDataAsNullptr)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    const size_t certDataSize = 5; //  not zero  for this test case
    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    ON_CALL(*m_mockMemMgr, allocateMemory).WillByDefault(Return(newMemHandle.begin()));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{nullptr, certDataSize},
                                     certificateRow);

    // assert
    EXPECT_FALSE(result.HasValue())
        << "Cert data passed as nullptr,then Result should contain error not Value ";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInvalidArgument)
        << " Correct Error code must be set correctly, check the changes in the implementation";
}

TEST_F(TestRamCertContainer, Insert_withInvalidParameters_certSizeZero)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    size_t certDataSize = 0;                          //  not zero  for this test case

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    keystore::IMemoryManager::MemoryHandleType newMemHandle = malloc(certDataSize);

    ON_CALL(*m_mockMemMgr, allocateMemory).WillByDefault(testing::Return(newMemHandle));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    free(newMemHandle);
    // assert
    EXPECT_FALSE(result.HasValue()) << "Cert size zero, then Result should contain error not Value";
    EXPECT_EQ(result.Error(),
              ara::crypto::CryptoErrc::kUnreservedResource); // todo : is error correct ?
}

TEST_F(TestRamCertContainer, MarkReadOnlyFailsForNonExistingCertId)
{
    // arrange
    certstore::RamCertId certid = 0;
    // act
    auto result = m_ram_cert_container->MarkElementReadOnly(certid);
    // assert
    EXPECT_FALSE(result.HasValue())
        << " ceriticate which is not inserted yet , cannot be marked read only, hence should not "
           "return ara::core::result with a value but an error";
}

TEST_F(TestRamCertContainer, MarkReadOnlyHappyCase_setToTrue)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;
    certstore::RamCertId certid = 0;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    EXPECT_TRUE(result.HasValue());
    certid = result.Value();

    // assert
    EXPECT_TRUE(m_ram_cert_container->IsElementReadOnly(certid))
        << " MarkReadOnly failed for cert id : " << certid << "\n";
}

TEST_F(TestRamCertContainer, MarkReadOnlyHappyCase_setToFalse)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;
    certstore::RamCertId certid = 0;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(false)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    ASSERT_TRUE(result.HasValue());
    certid = result.Value();
    auto mark_result = m_ram_cert_container->MarkElementReadOnly(certid);
    ASSERT_TRUE(mark_result.HasValue());

    auto mark_check_result = m_ram_cert_container->IsElementReadOnly(certid);
    ASSERT_TRUE(mark_check_result.HasValue());
    // assert
    EXPECT_EQ(mark_check_result.Value(), true)
        << " MarkReadOnly failed for cert id : " << certid << "\n";
}

TEST_F(TestRamCertContainer, IsElementReadOnly_WithoutMarkingReadOnly_NonReadOnlyElementInserted)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;
    certstore::RamCertId certid = 0;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(false)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    ASSERT_TRUE(result.HasValue());
    certid = result.Value();

    auto mark_check_result = m_ram_cert_container->IsElementReadOnly(certid);
    ASSERT_TRUE(mark_check_result.HasValue());
    // assert
    EXPECT_EQ(mark_check_result.Value(), false)
        << " MarkReadOnly failed for cert id : " << certid << "\n";
}

// cert len more than len

// get cert format non happy cases
TEST_F(TestRamCertContainer, GetCertFormat_ForNonExistingCert_ReturnsError)
{
    // arrange
    certstore::RamCertId certid = 0;
    // act
    auto result = m_ram_cert_container->GetCertFormat(certid);

    // assert
    EXPECT_FALSE(result.HasValue())
        << "For Non Existing certificate , i.e which is not inserted, GetCertFormat should return "
           "ara::core::Result with error , not a value ";
}
// get cert format happy case
TEST_F(TestRamCertContainer, GetCertFormat_ForInsertedExistingCert_ReturnsValue)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    auto format_result = m_ram_cert_container->GetCertFormat(result.Value());

    // assert
    EXPECT_TRUE(format_result.HasValue());
    EXPECT_TRUE(format_result.Value() == ara::crypto::Serializable::kFormatPemEncoded)
        << " certificate encoding format should be same as the one set in insert call";
}

// is element empty non happy
TEST_F(TestRamCertContainer, IsElementEmpty_ElementDoesNotExist)
{ // arrange
    certstore::RamCertId certid = 0;
    // act
    auto result = m_ram_cert_container->IsElementEmpty(certid);

    // assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource)
        << "Error code must be set correctly, in case of non exisiting element it should be "
           "kUnreservedResource ";
}
// is element empty happy  empty

TEST_F(TestRamCertContainer, IsElementEmpty_ElementExistsAndEmpty)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[7] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 7;
    contentProps.mCertSlotProps.certificateSize = certDataSize;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;

    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    auto isempty_result = m_ram_cert_container->IsElementEmpty(result.Value());
    // assert
    EXPECT_TRUE(isempty_result.HasValue())
        << "For Inserted element, IsElementEmpty should Return a Value ";
    // EXPECT_FALSE(result.Value()); // cannot really test to find an empty element because
    // insert will not allow me to add it
}

// is element empty happy  non-empty
TEST_F(TestRamCertContainer, IsElementEmpty_ElementExistsAndNonEmpty)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[7] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 7;
    contentProps.mCertSlotProps.certificateSize = certDataSize;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;

    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    auto isempty_result = m_ram_cert_container->IsElementEmpty(result.Value());
    // assert
    EXPECT_TRUE(isempty_result.HasValue());
    EXPECT_TRUE(result.Value());
}
// cert no found case for all

// get content props happy
TEST_F(TestRamCertContainer, GetContentProps_Existing)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    // act
    auto content_result = m_ram_cert_container->GetContentProps(result.Value());

    // assert
    EXPECT_TRUE(content_result.HasValue());
}
// get content props non happy case
TEST_F(TestRamCertContainer, GetContentProps_NonExisting)
{ // arrange

    certstore::RamCertId certid = 0;

    // act
    auto dec_result = m_ram_cert_container->GetContentProps(certid);

    // assert
    EXPECT_FALSE(dec_result.HasValue());
    EXPECT_EQ(dec_result.Error(), ara::crypto::CryptoErrc::kUnreservedResource)
        << "Error code must be set correctly, in case of non exisiting element it should be "
           "kUnreservedResource ";
}

// GetCertMaterial non exisiting
TEST_F(TestRamCertContainer, GetData_NonExisitingCert)
{ // arrange

    certstore::RamCertId certid = 0;

    // act
    auto result = m_ram_cert_container->GetCertMaterial(certid);
    // assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource)
        << "Error code must be set correctly, in case of non exisiting element it should be "
           "kUnreservedResource ";
}
// GetCertMaterial readonly
TEST_F(TestRamCertContainer, GetData_ReadOnlyCert)
{ // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    // act
    auto get_result = m_ram_cert_container->GetCertMaterial(result.Value());

    // assert
    EXPECT_TRUE(get_result.HasValue())
        << " Result returned from GetCertMaterial for inserted certificate should contain Value";
}
// GetCertMaterial happy
TEST_F(TestRamCertContainer, GetData_NonReadOnly)
{ // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(false)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    // act
    auto get_result = m_ram_cert_container->GetCertMaterial(result.Value());

    // assert
    EXPECT_FALSE(get_result.HasValue())
        << " Result returned from GetCertMaterial for inserted certificate "
           "which is not ReadOnly should contain Error ";
}
// increment ref count

TEST_F(TestRamCertContainer, IncrementRefCount_for_NonExistingElements_ReturnsError)
{
    // arrange
    certstore::RamCertId certid = 0;

    // act
    auto result = m_ram_cert_container->IncrementRefCount(certid);

    // assert
    EXPECT_FALSE(result.HasValue()) << " Result returned from IncrementRefCount for non existing "
                                       "certificate should contain Error";
}
TEST_F(TestRamCertContainer, IncrementRefCount_for_InsertedElement_ReturnsValue)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    // act
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    // assert
    EXPECT_TRUE(result.HasValue())
        << " Result returned from IncrementRefCount for inserted certificate should contain Value";
}

// decrement ref count
TEST_F(TestRamCertContainer, DecrementRefCount_for_NonExistingElements_ReturnsError)
{
    // arrange
    certstore::RamCertId certid = 0;

    // act
    auto result = m_ram_cert_container->DecrementRefCount(certid);

    // assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource)
        << "Error code must be set correctly, in case of non exisiting element it should be "
           "kUnreservedResource ";
}

TEST_F(TestRamCertContainer, DecrementRefCount_for_InsertedExistingElements_ReturnsValue)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    // act
    auto dec_result = m_ram_cert_container->DecrementRefCount(result.Value());

    // assert
    EXPECT_TRUE(dec_result.HasValue());
}

TEST_F(TestRamCertContainer, DecrementRefCountAll_for_InsertedExistingElements_ReturnsValue)
{
    // arrange
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    // act
    auto dec_result = m_ram_cert_container->DecrementRefCountAll();

    // assert
    EXPECT_TRUE(dec_result.HasValue());
}

// SetContentProps
TEST_F(TestRamCertContainer, SetContentProps_NonExistingCert)
{
    // arrange
    certstore::RamCertId ramCertId = 0;

    certstore::CertMaterialProperties propsToBeSet;
    // act
    auto result = m_ram_cert_container->SetContentProps(ramCertId, propsToBeSet);

    // assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource)
        << "Error code must be set correctly, in case of non exisiting element it should be "
           "kUnreservedResource ";
}

TEST_F(TestRamCertContainer, SetContentProps_InsertedCert)
{
    // arrange
    certstore::RamCertId ramCertId = 0;
    certstore::CertMaterialProperties propsToBeSet;
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));

    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    ramCertId = result.Value();
    // act
    auto content_result = m_ram_cert_container->SetContentProps(ramCertId, propsToBeSet);
    // assert
    EXPECT_TRUE(content_result.HasValue());
}

TEST_F(TestRamCertContainer, SetContentProps_InsertedCert_ReadOnlyCase)
{
    // arrange
    certstore::RamCertId ramCertId = 0;
    certstore::CertMaterialProperties propsToBeSet;
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    ASSERT_TRUE(result.HasValue());
    ramCertId = result.Value();
    // act
    auto content_result = m_ram_cert_container->SetContentProps(ramCertId, propsToBeSet);
    // assert
    ASSERT_TRUE(content_result.HasValue());
}

// PopulateFromCertSlot
TEST_F(TestRamCertContainer, PopulateFromCertSlot_NonExistingCert)
{
    // arrange
    certstore::RamCertId ramCertId = 0;
    certstore::CertSlotId certSlotId = 0;
    certstore::CertMaterialProperties propsToBeSet;
    // act
    auto result = m_ram_cert_container->PopulateFromCertSlot(ramCertId, certSlotId, propsToBeSet);

    // assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource)
        << "Error code must be set correctly, in case of non exisiting element it should be "
           "kUnreservedResource ";
}

TEST_F(TestRamCertContainer, PopulateFromCertSlot_ExistingCert_ReadOnly)
{
    // arrange
    certstore::RamCertId ramCertId = 0;
    certstore::CertSlotId certSlotId = 0;
    certstore::CertMaterialProperties propsToBeSet;
    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    ramCertId = result.Value();
    // act
    auto populate_result =
        m_ram_cert_container->PopulateFromCertSlot(ramCertId, certSlotId, propsToBeSet);
    // assert
    EXPECT_FALSE(populate_result.HasValue()) << "The Method under test must return an error "
                                                "instead of a value when certificate is readonly ";
    EXPECT_EQ(populate_result.Error(), ara::crypto::CryptoErrc::kUsageViolation)
        << "Error code must be set appropriately ";
}
TEST_F(TestRamCertContainer, PopulateFromCertSlot_ExistingCert_NonReadOnly_CallToConfig)
{
    // arrange
    certstore::RamCertId ramCertId = 0;
    certstore::CertSlotId certSlotId = 0;
    certstore::CertMaterialProperties propsToBeSet;
    certstore::CertMaterialProperties contentProps;
    std::vector<std::uint8_t> certArr =
        {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 7;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(false)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr}, certificateRow);

    ramCertId = result.Value();
    // assert
    EXPECT_CALL(*m_mockCertMgrCfg, GetCertMaterial)
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::vector<std::uint8_t>>::FromValue(certArr)));
    // act
    auto populate_result =
        m_ram_cert_container->PopulateFromCertSlot(ramCertId, certSlotId, propsToBeSet);
    // assert
    EXPECT_TRUE(populate_result.HasValue()) << "The Method under test must return an error "
                                               "instead of a value when certificate is readonly ";
}

TEST_F(TestRamCertContainer, PopulateFromCertSlot_ExistingCert_CallToConfigGetCertMaterialFail)
{
    // arrange
    certstore::RamCertId ramCertId = 0;
    certstore::CertSlotId certSlotId = 0;

    certstore::CertMaterialProperties contentProps;
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(false)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    ramCertId = result.Value();
    // setting return value of mCertManagerConfig.GetCertMaterial
    ON_CALL(*m_mockCertMgrCfg, GetCertMaterial)
        .WillByDefault(testing::Return(ara::core::Result<std::vector<std::uint8_t>>::FromError(
            ara::crypto::CryptoErrc::kRuntimeFault)));
    // act
    auto populate_result =
        m_ram_cert_container->PopulateFromCertSlot(ramCertId, certSlotId, contentProps);
    // assert
    EXPECT_FALSE(populate_result.HasValue());
    EXPECT_EQ(populate_result.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(TestRamCertContainer,
       PopulateFromCertSlot_ExistingCert_CallToConfigGetCertMaterialReturnsValue)
{
    // arrange
    certstore::RamCertId ramCertId = 0;
    certstore::CertSlotId certSlotId = 0;

    certstore::CertMaterialProperties contentProps;
    std::vector<std::uint8_t> certArr =
        {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 7;

    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(false)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr}, certificateRow);

    ramCertId = result.Value();
    // setting return value of mCertManagerConfig.GetCertMaterial
    ON_CALL(*m_mockCertMgrCfg, GetCertMaterial)
        .WillByDefault(
            testing::Return(ara::core::Result<std::vector<std::uint8_t>>::FromValue(certArr)));
    // act
    auto populate_result =
        m_ram_cert_container->PopulateFromCertSlot(ramCertId, certSlotId, contentProps);
    // assert
    EXPECT_TRUE(populate_result.HasValue());
}
// Find cert
TEST_F(TestRamCertContainer, FindCert_ErrorCase_NonExistingCert)
{
    ara::core::String issuerDn;
    ara::core::Vector<ara::core::Byte> serialNumber;
    auto findCertRes = m_ram_cert_container->FindCert(certstore::CertQuery::Create()
                                                          .SetIssuerDn(issuerDn)
                                                          .SetSerialNumber(serialNumber)
                                                          .GetQuery());

    // assert
    EXPECT_FALSE(findCertRes.HasValue());
    EXPECT_EQ(findCertRes.Error(), ara::crypto::CryptoErrc::kUnknownIdentifier)
        << "Error code must be set correctly, in case of non exisiting element it should be "
           "kUnknownIdentifier ";
}
TEST_F(TestRamCertContainer, FindCert_Success)
{
    ara::core::String issuerDn;
    ara::core::Vector<ara::core::Byte> serialNumber;
    certstore::IRamCertContainer::CertificateTableRow certificateRow;
    certstore::CertMaterialProperties contentProps;
    contentProps.mIsSession = true; // the certificate in the table has the session flag set => it
                                    // is taken into account for finding certs
    std::uint8_t certArr[10] = {1, 2, 3, 4, 5, 6, 7}; // randomly chose data which is non null
    const size_t certDataSize = 5;

    certificateRow.SetContentProps(contentProps)
        .SetReadOnly(true)
        .SetFormatId(ara::crypto::Serializable::kFormatPemEncoded);

    // insert certificate
    std::array<uint8_t, certDataSize> newMemHandle;
    EXPECT_CALL(*m_mockMemMgr, allocateMemory).Times(1).WillOnce(Return(newMemHandle.begin()));
    auto result =
        m_ram_cert_container->Insert(ara::crypto::ReadOnlyMemRegion{certArr, certDataSize},
                                     certificateRow);

    // expect wolfssl to return a match
    EXPECT_CALL(*m_mockCertLib, MatchCertificateAttributes).Times(1).WillOnce(Return(true));
    ;

    auto findCertRes = m_ram_cert_container->FindCert(certstore::CertQuery::Create()
                                                          .SetIssuerDn(issuerDn)
                                                          .SetSerialNumber(serialNumber)
                                                          .GetQuery());

    // assert
    EXPECT_TRUE(findCertRes.HasValue());
}

TEST_F(TestRamCertContainer, SetValue_notFound)
{
    certstore::RamCertId certid = 0;
    std::vector<uint8_t> serializedCert = {0x22, 0x44};
    auto setValueRes =
        m_ram_cert_container->SetValue(certid,
                                       ara::crypto::ReadOnlyMemRegion{serializedCert},
                                       ara::crypto::Serializable::kFormatDerEncoded);

    // assert

    EXPECT_FALSE(setValueRes.HasValue());
    EXPECT_EQ(setValueRes.Error(), ara::crypto::CryptoErrc::kUnreservedResource)
        << "Error code must be set correctly, in case of non exisiting element it should be "
           "kUnknownIdentifier ";
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
