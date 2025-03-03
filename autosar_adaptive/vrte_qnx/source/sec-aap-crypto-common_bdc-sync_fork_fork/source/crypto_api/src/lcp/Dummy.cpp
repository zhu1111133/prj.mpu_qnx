/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "Dummy.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{

namespace
{

class DummyHandler final : public svc::crypto::handlers::Handler
{
public:
    DummyHandler(): svc::crypto::handlers::Handler(ipc::crypto_providers::DUMMY_LCP, nullptr)
    {
    }

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override
    {
        static_cast<void>(req);
        return ipc::IPCReturnCode::NO_ERROR;
    }
};

} // namespace

core::Result<void> Dummy::Init()
{
    // Here do initialization and switch on ctxId to create appropriate handler, provider etc.
    // Below is a code example:
    //
    // auto factory = svc::crypto::providers::GetFactory(mProvider);
    // switch (mCtxId)
    // {
    // case ipc::CtxID::RngCtx:
    // {
    //     // This is an example how to create a Context from Service and the service handler.
    //     auto svc = factory->CreateRng();
    //     if (svc == nullptr)
    //     {
    //         LOG_ERROR("ctx %hu not supported by provider %hu",
    //                    (uint16_t)mCtxId,
    //                    (uint16_t)mProvider);
    //     }
    //     mSvcHandler =
    //         std::make_unique<svc::crypto::handlers::Rng>(mProvider, mData.get(), std::move(svc));
    // }
    // break;
    // default:
    //     LOG_ERROR << "unknown ctxId:"<< static_cast<uint16_t>(mCtxId);
    //     return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    // }

    // init handler with a dummy one
    mSvcHandler = std::make_unique<DummyHandler>();

    return {};
}

} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
