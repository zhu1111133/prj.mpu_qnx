#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AlgIdFuncs.hpp"
#include "BytesUtil.hpp"
#include "handlers/Rng.hpp"
#include "providers/wolfcrypt_provider/RngImpl.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;
using namespace api::utils;

class SctDaemonCrypRng : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    handlers::Rng handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::RngImpl>(CtxAlgId::RNG_LOCAL),
    };
};

TEST_F(SctDaemonCrypRng, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypRng, SCT2_RngClientRequests)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RngInit});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RngGlobalInit});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RngGenerate});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RngFree});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RngSeedROM});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kBusyResource)
        << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RngSeed});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kUnsupported) << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kUnsupported) << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RngAddEntropy});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kUnsupported) << MakeErrorCode(shm.ErrorCode, 0).Message();
}
} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
