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
    const auto ctxId = ipc::CtxID::AuthCipherCtx;
    const auto provider = ipc::crypto_providers::DUMMY_LCP;
    const auto algId = CtxAlgId::CBC_AES_128_PKCS7;
    Dummy o{ctxId, provider, algId};

    ASSERT_TRUE(o.Init());

    const ipc::IPCRequest req{ipc::ReqID::HashInit};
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

} // namespace ut
} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
