#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_MSGRECOVERY_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_MSGRECOVERY_HPP_

#include <memory>

namespace svc
{
namespace crypto
{
namespace providers
{
class MsgRecovery
{
public:
    using Uptr = std::unique_ptr<MsgRecovery>;

    MsgRecovery() = default;

    virtual ~MsgRecovery() = default;

    virtual ara::crypto::CryptoErrc SetKey(std::uint32_t id) = 0;
    virtual ara::crypto::CryptoErrc
    DecodeAndVerify(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) = 0;

protected:
    MsgRecovery(const MsgRecovery&) = default;
    MsgRecovery& operator=(const MsgRecovery&) = default;
    MsgRecovery(MsgRecovery&&) = default;
    MsgRecovery& operator=(MsgRecovery&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
