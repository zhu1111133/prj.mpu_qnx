/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "lcp/Factory.hpp"

#include <gmock/gmock.h>

#include "AlgId.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{

using namespace ::testing;

class BaseMock : public Base
{
public:
    BaseMock():
        Base(ipc::CtxID::Invalid, ipc::crypto_providers::PROVIDER_NOT_DEFINED, kAlgIdUndefined)
    {
    }

    virtual ~BaseMock() = default;

    MOCK_METHOD(core::Result<void>, Init, (), (override));
};

core::Result<Base::Uptr>
Create(ipc::CtxID ctxId, ipc::crypto_providers::CryptoProviderId provider, CryptoAlgId algId)
{
    if (provider == ipc::crypto_providers::DUMMY_LCP)
    {
        if (ctxId == ipc::CtxID::X509Provider)
        {
            // to be able to cover everything
            return core::Result<Base::Uptr>::FromError(CryptoErrc::kRuntimeFault);
        }
        if (ctxId == ipc::CtxID::Invalid)
        {
            auto r = std::make_unique<NiceMock<BaseMock>>();
            ON_CALL(*r, Init).WillByDefault(
                Return(core::Result<void>::FromError(CryptoErrc::kInvalidArgument)));
            return {std::move(r)};
        }
    }
    return {std::make_unique<NiceMock<BaseMock>>()};
}

} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
