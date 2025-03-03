/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "AlgId.hpp"
#include "lcp/Dummy.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{
namespace ut
{
TEST(Lcp, Dummy)
{
    const auto ctxId = ipc::CtxID::CryptoProvider;
    const auto provider = ipc::crypto_providers::DUMMY_LCP;
    const auto algId = CtxAlgId::CBC_AES_128_PKCS7;
    Dummy o{ctxId, provider, algId};

    ASSERT_TRUE(o.Init());

    const ipc::IPCRequest req{ipc::ReqID::Start};
    ASSERT_TRUE(o.Send(&req, sizeof(req)));

    ipc::IPCResponse rsp;
    size_t rspSize = sizeof(rsp);
    ASSERT_TRUE(o.Recv(&rsp, rspSize));

    ASSERT_EQ(o.GetAlgId(), algId);
    ASSERT_EQ(o.GetCtxId(), ctxId);
    ASSERT_EQ(o.GetServiceProvider(), provider);

    ipc::PeerCredentials pc;
    ASSERT_FALSE(o.GetPeerCredentials(pc));

    o.GetConnectionID();

    ASSERT_NE(o.GetTargetMem(), nullptr);
}

TEST(Lcp, DummySendWithoutInit)
{
    Dummy o{ipc::CtxID::AuthCipherCtx,
            ipc::crypto_providers::DUMMY_LCP,
            CtxAlgId::CBC_AES_128_PKCS7};

    const ipc::IPCRequest req{ipc::ReqID::Start};
    ASSERT_FALSE(o.Send(&req, sizeof(req)));
}

TEST(Lcp, DummySendBufEmpty)
{
    Dummy o{ipc::CtxID::AuthCipherCtx,
            ipc::crypto_providers::DUMMY_LCP,
            CtxAlgId::CBC_AES_128_PKCS7};

    ASSERT_TRUE(o.Init());

    ASSERT_FALSE(o.Send(nullptr, 0));
}

TEST(Lcp, DummyRecvBufEmpty)
{
    Dummy o{ipc::CtxID::AuthCipherCtx,
            ipc::crypto_providers::DUMMY_LCP,
            CtxAlgId::CBC_AES_128_PKCS7};

    ASSERT_TRUE(o.Init());

    size_t sz = 0;

    ASSERT_FALSE(o.Recv(nullptr, sz));
}

} // namespace ut
} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
