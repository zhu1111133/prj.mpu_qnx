#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "config/ConfigFactory.hpp"
#include "handlers/keys/KeyStorageProvider.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
namespace handlers = svc::crypto::handlers;
namespace ipc = ara::crypto::ipc;
class SCTDaemonKSPHandler : public ::testing::Test
{
protected:
    // test data as specified in the test spec .rst file

    // C1
    const ara::core::String validInstanceSpecifier{
        "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_aes128_1_copy"};

    // C2
    const ara::core::String invalidISpecString{"an/unknown/keyslot"};

    // C3
    const ara::core::String ISpecMatchingUID{
        "CryptoCTCorrectAccessProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_CorrectAccess"};


    // C4
    const ara::core::String ISpecDifferentUID{
        "CryptoCTWrongAccessProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_WrongAccess"};

    // instance of the class under test

    // interface base type is used, so that same test suite can be reused for all concrete types
    // possibly by using typed tests / parameterized tests

    std::unique_ptr<svc::crypto::handlers::Handler> mKSPHandlerUnderTest;

    

    ipc::CryptoDataType shm;
    const uid_t peerUidRoot = 0;
    const uid_t peerUidNonRoot = 5001;

    void SetUp() override
    {
        mKSPHandlerUnderTest =
            std::make_unique<svc::crypto::handlers::KeyStorageProvider>(&shm, peerUidRoot);
    }

    void TearDown() override
    {
    }
    static void SetUpTestSuite()
    {
        const char* flatcfgPath = "/opt/vrte/_bin/share/test/bin/DaemonKeys";
        setenv("ECUCFG_ENV_VAR_ROOTFOLDER", flatcfgPath, 1); // to override unwanted env variables
        svc::crypto::config::Init("ecucfg", flatcfgPath);
        svc::crypto::config::GetInstance().parse();
        svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();
    }
};

TEST_F(SCTDaemonKSPHandler, SCT1_UnsupportedRequest)
{
    ara::crypto::ipc::IPCRequest req{ipc::ReqID::INVALID_REQ_ID};

    auto ret = mKSPHandlerUnderTest->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ, ret);
}

TEST_F(SCTDaemonKSPHandler, SCT2_UnsupportedInstanceSpecifier)
{
    std::copy(invalidISpecString.begin(), invalidISpecString.end(), shm.buffType.inOut_1.data());
    shm.buffType.inOutSz_1 = invalidISpecString.size();

    ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotLoad};

    auto ret = mKSPHandlerUnderTest->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);

    EXPECT_EQ(CryptoErrc::kUnreservedResource, shm.ErrorCode);
}

TEST_F(SCTDaemonKSPHandler, SCT3_supportedCall)
{
    std::copy(validInstanceSpecifier.begin(), validInstanceSpecifier.end(), shm.buffType.inOut_1.data());
    shm.buffType.inOutSz_1 = validInstanceSpecifier.size();

    ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotLoad};
    shm.ErrorCode = CryptoErrc::kNoError;

    auto ret = mKSPHandlerUnderTest->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
}


TEST_F(SCTDaemonKSPHandler, SCT4_LoadKeySlotAccessCheckSuccess)
{
    std::copy(ISpecMatchingUID.begin(), ISpecMatchingUID.end(), shm.buffType.inOut_1.data());
    shm.buffType.inOutSz_1 = ISpecMatchingUID.size();

    ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotLoad};
    shm.ErrorCode = CryptoErrc::kNoError;

    std::unique_ptr<svc::crypto::handlers::Handler> mKSPHandlerUnderTestAccessCheck = std::make_unique<svc::crypto::handlers::KeyStorageProvider>(&shm, peerUidNonRoot);
    auto ret = mKSPHandlerUnderTestAccessCheck->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
}

TEST_F(SCTDaemonKSPHandler, SCT5_LoadKeySlotAccessCheckFailure)
{
    std::copy(ISpecDifferentUID.begin(), ISpecDifferentUID.end(), shm.buffType.inOut_1.data());
    shm.buffType.inOutSz_1 = ISpecDifferentUID.size();

    ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotLoad};
    shm.ErrorCode = CryptoErrc::kNoError;

    std::unique_ptr<svc::crypto::handlers::Handler> mKSPHandlerUnderTestAccessCheck = std::make_unique<svc::crypto::handlers::KeyStorageProvider>(&shm, peerUidNonRoot);
    auto ret = mKSPHandlerUnderTestAccessCheck->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    EXPECT_EQ(CryptoErrc::kAccessViolation, shm.ErrorCode);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
