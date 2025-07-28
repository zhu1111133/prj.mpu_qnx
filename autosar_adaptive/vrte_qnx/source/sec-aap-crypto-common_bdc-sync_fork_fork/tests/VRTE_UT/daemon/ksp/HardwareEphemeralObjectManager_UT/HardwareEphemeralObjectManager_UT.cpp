//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#define private public
#include "ksp/deployment/HardwareEphemeralObjectManager.hpp"
#undef private
#include "AraCoreResultHelper.hpp"
#include "MockCryptoProviderRegistry.hpp"
#include "MockEphemeralKeyStorage.hpp"
#include "MockProviderFactory.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto::ksp;
using namespace svc::crypto::providers::test;
using namespace svc::crypto::providers;
using namespace ara::crypto;

class HardwareEphemeralObjectManager_UT : public testing::Test
{
public:
    HardwareEphemeralObjectManager_UT():
        mCryptoRegistry(
            static_cast<MockCryptoProviderRegistry&>(CryptoProviderRegistryFactory::GetInstance()))
    {
        dummyCryptoData.insert(dummyCryptoData.begin(), dummyData.begin(), dummyData.end());
        dummyContainerProps = {ksp::KeyDeploymentType::RT_HARDWARE,
                               ksp::CryptoMaterialEncodingFormat::CUSTOM,
                               ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};
    }

    static HardwareEphemeralObjectManager::HardwareHandle currentHandleCount;

protected:
    HardwareEphemeralObjectManager& hardwareEphemeralObjectManager =
        HardwareEphemeralObjectManager::GetInstance();
    IRuntimeObject::RuntimeData ephemeralData;
    ksp::IKeyStorageProvider::CryptoObjectContainerProps ephemeralDataInfo;
    HardwareEphemeralObjectManager::RuntimeHandlerSptr ephemeralDataHandler;
    MockCryptoProviderRegistry& mCryptoRegistry;
    MockProviderFactory mFactory;

    IKeyStorageProvider::CryptoObjectContainerProps dummyContainerProps;
    IKeyStorageProvider::CryptoObjectData dummyCryptoData{};
    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
};

/*  Variable to maintain the handlecount of ephemeral object manager
    Since HardwareEphemeralObjectManager follows singleton pattern, a single static instance exists
    Operation done by a test case will affect remaining ones, so there is a need to maintain this
   count */
HardwareEphemeralObjectManager::HardwareHandle
    HardwareEphemeralObjectManager_UT::currentHandleCount = 0;

TEST_F(HardwareEphemeralObjectManager_UT, ClearHardwareHandle_Failure_Invalidhandle)
{
    // Pass a handle id which is not yet inserted by ephemeral object manager
    auto res = hardwareEphemeralObjectManager.ClearHardwareHandle(currentHandleCount + 1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObjectManager_UT,
       ClearHardwareHandle_Success_Validhandle_nullEphemeralHandle)
{
    // Insert a valid handle into the ephemeral object manager with ephemeralDataHandler not
    // initialized
    ephemeralDataHandler = nullptr;
    auto res = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                        dummyContainerProps,
                                                                        ephemeralDataHandler);
    currentHandleCount++;
    ASSERT_TRUE(res.HasValue());

    // Pass the successfully inserted handle to clear operation and check whether clear operation is
    // successful since ephemeralDataHandler is nullptr a call to EphemeralKeyStorageProvider->Clear
    // is not made
    auto clearstatus = hardwareEphemeralObjectManager.ClearHardwareHandle(currentHandleCount);

    ASSERT_TRUE(clearstatus.HasValue());
}

TEST_F(HardwareEphemeralObjectManager_UT, ClearHardwareHandle_Success_Validhandle)
{
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();
    MockEphemeralKeyStorage* pEphemeralKeyM = EphemeralKeyM.get();

    // Insert a valid object into the ephemeral object manager
    auto res = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                        dummyContainerProps,
                                                                        EphemeralKeyM);
    currentHandleCount++;
    ASSERT_TRUE(res.HasValue());

    EXPECT_CALL(*pEphemeralKeyM, Clear(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    // Pass the successfully inserted handle to clear operation and check whether it is successful
    auto clearstatus = hardwareEphemeralObjectManager.ClearHardwareHandle(currentHandleCount);

    ASSERT_TRUE(clearstatus.HasValue());
}

TEST_F(HardwareEphemeralObjectManager_UT, GetEphemeralKeyManager_Failure_Factoryptr)
{
    ara::crypto::ipc::crypto_providers::CryptoProviderId provider = 5U;

    EXPECT_CALL(mCryptoRegistry, GetFactory(_)).WillOnce(Return(nullptr));
    auto res = hardwareEphemeralObjectManager.GetEphemeralKeyManager(provider);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareEphemeralObjectManager_UT, GetEphemeralKeyManager_Failure_EphemeralKeyStorageptr)
{
    ara::crypto::ipc::crypto_providers::CryptoProviderId provider = 5U;

    EXPECT_CALL(mCryptoRegistry, GetFactory(_)).WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreateEphemeralKeyStorage()).WillOnce(Return(ByMove(nullptr)));

    auto res = hardwareEphemeralObjectManager.GetEphemeralKeyManager(provider);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HardwareEphemeralObjectManager_UT, GetEphemeralKeyManager_Success_EphemeralKeyStorageptr)
{
    ara::crypto::ipc::crypto_providers::CryptoProviderId provider = 5U;
    std::unique_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();

    EXPECT_CALL(mCryptoRegistry, GetFactory(_)).WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreateEphemeralKeyStorage())
        .WillOnce(Return(ByMove(std::move(EphemeralKeyM))));

    auto res = hardwareEphemeralObjectManager.GetEphemeralKeyManager(provider);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareEphemeralObjectManager_UT, DecrementReferenceCount_Failure_Invalidhandle)
{
    // Pass a handle id which is not yet inserted by ephemeral object manager
    HardwareEphemeralObjectManager::HardwareHandle invalidHandle = 99;
    auto res = hardwareEphemeralObjectManager.DecrementReferenceCount(invalidHandle);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObjectManager_UT, DecrementReferenceCount_Success_Validhandle)
{
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();
    MockEphemeralKeyStorage* pEphemeralKeyM = EphemeralKeyM.get();

    // Insert a valid object into the ephemeral object manager
    auto status = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                           dummyContainerProps,
                                                                           EphemeralKeyM);
    currentHandleCount++;
    ASSERT_TRUE(status.HasValue());

    EXPECT_CALL(*pEphemeralKeyM, Clear(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Pass a handle id which is inserted by ephemeral object manager
    auto res = hardwareEphemeralObjectManager.DecrementReferenceCount(currentHandleCount);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareEphemeralObjectManager_UT, DecrementReferenceCount_Success_referenceCountSetToTwo)
{
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();
    MockEphemeralKeyStorage* pEphemeralKeyM = EphemeralKeyM.get();

    // Insert a valid object into the ephemeral object manager
    auto status = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                           dummyContainerProps,
                                                                           EphemeralKeyM);
    currentHandleCount++;
    ASSERT_TRUE(status.HasValue());

    // Invoke Increment reference count for the inserted hanlde
    (void)hardwareEphemeralObjectManager.IncrementReferenceCount(currentHandleCount);

    // Pass the handle id which is inserted by ephemeral object manager
    // A call to Clear is not expected
    EXPECT_CALL(*pEphemeralKeyM, Clear(_)).Times(0);
    auto res = hardwareEphemeralObjectManager.DecrementReferenceCount(currentHandleCount);

    ASSERT_TRUE(res.HasValue());

    // Invoke DecrementReferenceCount again
    // A call to Clear is now expected
    EXPECT_CALL(*pEphemeralKeyM, Clear(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    auto result = hardwareEphemeralObjectManager.DecrementReferenceCount(currentHandleCount);

    ASSERT_TRUE(result.HasValue());
}

TEST_F(HardwareEphemeralObjectManager_UT, DecrementReferenceCount_Success_referenceCountZero)
{
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();
    MockEphemeralKeyStorage* pEphemeralKeyM = EphemeralKeyM.get();

    // Insert a valid object into the ephemeral object manager
    auto status = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                           dummyContainerProps,
                                                                           EphemeralKeyM);
    currentHandleCount++;
    ASSERT_TRUE(status.HasValue());

    // Set the reference count to zero
    auto foundHandle =
        hardwareEphemeralObjectManager.mEphemeralObjectCollection.find(currentHandleCount);
    foundHandle->second.referenceCount = 0U;

    // Pass the handle id which is inserted by ephemeral object manager
    EXPECT_CALL(*pEphemeralKeyM, Clear(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    auto res = hardwareEphemeralObjectManager.DecrementReferenceCount(currentHandleCount);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareEphemeralObjectManager_UT, IncrementReferenceCount_Failure_Invalidhandle)
{
    // Pass a handle id which is not yet inserted by ephemeral object manager
    auto res = hardwareEphemeralObjectManager.IncrementReferenceCount(currentHandleCount + 1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObjectManager_UT, IncrementReferenceCount_Success_Validhandle)
{
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();

    // Insert a valid object into the ephemeral object manager
    auto status = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                           dummyContainerProps,
                                                                           EphemeralKeyM);
    currentHandleCount++;
    ASSERT_TRUE(status.HasValue());

    // Pass a handle id which is inserted by ephemeral object manager
    auto res = hardwareEphemeralObjectManager.IncrementReferenceCount(currentHandleCount);

    ASSERT_TRUE(res.HasValue());

    // Clear the handle
    MockEphemeralKeyStorage* pEphemeralKeyM = EphemeralKeyM.get();
    EXPECT_CALL(*pEphemeralKeyM, Clear(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    (void)hardwareEphemeralObjectManager.ClearHardwareHandle(currentHandleCount);
}

TEST_F(HardwareEphemeralObjectManager_UT, GetDataHandler_Failure_InvalidHandleID)
{
    auto res = hardwareEphemeralObjectManager.GetDataHandler(currentHandleCount + 1);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObjectManager_UT, GetDataHandler_Failure_InvalidHandler)
{
    ephemeralDataHandler = nullptr;
    auto res = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(ephemeralData,
                                                                        ephemeralDataInfo,
                                                                        ephemeralDataHandler);
    currentHandleCount++;
    ASSERT_TRUE(res.HasValue());

    auto gethandler_res = hardwareEphemeralObjectManager.GetDataHandler(currentHandleCount);
    ASSERT_FALSE(gethandler_res.HasValue());
    ASSERT_EQ(gethandler_res.Error(), ara::crypto::CryptoErrc::kUnexpectedValue);

    // Clear the entry
    (void)hardwareEphemeralObjectManager.ClearHardwareHandle(currentHandleCount);
}

TEST_F(HardwareEphemeralObjectManager_UT, GetDataHandler_Success)
{
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();
    MockEphemeralKeyStorage* pEphemeralKeyM = EphemeralKeyM.get();

    auto res = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                        dummyContainerProps,
                                                                        EphemeralKeyM);
    currentHandleCount++;
    ASSERT_TRUE(res.HasValue());

    auto gethandler_res = hardwareEphemeralObjectManager.GetDataHandler(currentHandleCount);
    ASSERT_TRUE(gethandler_res.HasValue());

    // Clear the entry
    EXPECT_CALL(*pEphemeralKeyM, Clear(_))
        .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    (void)hardwareEphemeralObjectManager.ClearHardwareHandle(currentHandleCount);
}

TEST_F(HardwareEphemeralObjectManager_UT, GetData_Failure_Invalidhandle)
{
    // Pass a handle id which is not yet inserted by ephemeral object manager
    auto res = hardwareEphemeralObjectManager.GetData(currentHandleCount + 1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObjectManager_UT, GetData_Success_Validhandle)
{
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();
    MockEphemeralKeyStorage* pEphemeralKeyM = EphemeralKeyM.get();

    // Insert a valid object into the ephemeral object manager
    auto status = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                           dummyContainerProps,
                                                                           EphemeralKeyM);
    currentHandleCount++;
    ASSERT_TRUE(status.HasValue());

    // Pass a handle id which is not yet inserted by ephemeral object manager
    auto res = hardwareEphemeralObjectManager.GetData(currentHandleCount);
    ASSERT_TRUE(res.HasValue());
    IKeyStorageProvider::CryptoObjectData cryptoData(res.Value().begin(), res.Value().end());
    ASSERT_EQ(cryptoData, dummyCryptoData);

    // Clear the entry
    EXPECT_CALL(*pEphemeralKeyM, Clear(_))
        .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    (void)hardwareEphemeralObjectManager.ClearHardwareHandle(currentHandleCount);
}

TEST_F(HardwareEphemeralObjectManager_UT, GetDataInfo_Failure_Invalidhandle)
{
    // Pass a handle id which is not yet inserted by ephemeral object manager
    auto res = hardwareEphemeralObjectManager.GetDataInfo(currentHandleCount + 1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObjectManager_UT, GetDataInfo_Success_Validhandle)
{
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();
    MockEphemeralKeyStorage* pEphemeralKeyM = EphemeralKeyM.get();

    // Insert a valid object into the ephemeral object manager
    auto status = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                           dummyContainerProps,
                                                                           EphemeralKeyM);
    currentHandleCount++;
    ASSERT_TRUE(status.HasValue());

    // Pass a handle id which is not yet inserted by ephemeral object manager
    auto res = hardwareEphemeralObjectManager.GetDataInfo(currentHandleCount);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(res.Value().DeploymentType, dummyContainerProps.DeploymentType);
    ASSERT_EQ(res.Value().Format, dummyContainerProps.Format);
    ASSERT_EQ(res.Value().TargetProvider, dummyContainerProps.TargetProvider);

    // Clear the entry
    EXPECT_CALL(*pEphemeralKeyM, Clear(_))
        .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    (void)hardwareEphemeralObjectManager.ClearHardwareHandle(currentHandleCount);
}

TEST_F(HardwareEphemeralObjectManager_UT, InsertRuntimeHardwareData_MaxattemptFail)
{
    hardwareEphemeralObjectManager.m_gHandleIdCounter = 0U;

    // Insert 5 elements into the ephemeral key manager and check whether the operation was
    // successful
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();

    for (uint8_t idx = 1; idx <= 5; idx++)
    {
        // Insert a valid object into the ephemeral object manager
        auto status = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                               dummyContainerProps,
                                                                               EphemeralKeyM);
        currentHandleCount++;
        ASSERT_TRUE(status.HasValue());
    }

    ASSERT_EQ(hardwareEphemeralObjectManager.m_gHandleIdCounter, 6U);

    // Simulating the condition for counter rollback when it exceeds uint32 count
    // EphemeralObjectManager already has five elements
    // We are checking for condition where EphemeralObjectManager is trying to insert object from
    // handle count 1 But since the handle is not free, it attempts a maximum of 5 times and then
    // returns an error
    hardwareEphemeralObjectManager.m_gHandleIdCounter = 0U;
    auto res = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                        dummyContainerProps,
                                                                        EphemeralKeyM);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kUnexpectedValue);

    // Clear the map
    hardwareEphemeralObjectManager.mEphemeralObjectCollection.clear();
}

TEST_F(HardwareEphemeralObjectManager_UT, InsertRuntimeHardwareData_Success)
{
    hardwareEphemeralObjectManager.m_gHandleIdCounter = 0U;

    // Insert 4 elements into the ephemeral key manager and check whether the operation was
    // successful
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();

    for (uint8_t idx = 1; idx <= 4; idx++)
    {
        // Insert a valid object into the ephemeral object manager
        auto status = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                               dummyContainerProps,
                                                                               EphemeralKeyM);
        currentHandleCount++;
        ASSERT_TRUE(status.HasValue());
    }

    ASSERT_EQ(hardwareEphemeralObjectManager.m_gHandleIdCounter, 5U);

    // Simulating the condition for counter rollback when it exceeds uint32 count
    // EphemeralObjectManager already has four elements
    // We are checking for condition where EphemeralObjectManager is trying to insert object from
    // handle count 1 Since we try a max of 5 times, we should successfully insert the object
    hardwareEphemeralObjectManager.m_gHandleIdCounter = 0U;
    auto res = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                        dummyContainerProps,
                                                                        EphemeralKeyM);
    ASSERT_TRUE(res.HasValue());

    // Clear the map
    hardwareEphemeralObjectManager.mEphemeralObjectCollection.clear();
}

TEST_F(HardwareEphemeralObjectManager_UT, Destructor_Check)
{
    std::shared_ptr<MockEphemeralKeyStorage> EphemeralKeyM;
    EphemeralKeyM = std::make_unique<MockEphemeralKeyStorage>();
    MockEphemeralKeyStorage* pEphemeralKeyM = EphemeralKeyM.get();

    auto status = hardwareEphemeralObjectManager.InsertRuntimeHardwareData(dummyCryptoData,
                                                                           dummyContainerProps,
                                                                           EphemeralKeyM);
    currentHandleCount++;
    ASSERT_TRUE(status.HasValue());

    // For inserted object, check whether Clear function is invoked
    EXPECT_CALL(*pEphemeralKeyM, Clear(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    // call the destructor and check whether the map is cleated
    hardwareEphemeralObjectManager.~HardwareEphemeralObjectManager();
}

} // namespace test
} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
