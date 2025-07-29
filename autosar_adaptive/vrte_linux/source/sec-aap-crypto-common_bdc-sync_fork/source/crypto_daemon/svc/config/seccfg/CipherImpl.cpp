#include "CipherImpl.hpp"

#include "AlgId.hpp"
#include "providers/Entrypoint.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
core::Result<std::vector<std::uint8_t>>
CipherImpl::Encrypt(core::Span<const uint8_t> plaintext,
                    core::Span<const uint8_t> nonce,
                    ipc::crypto_providers::CryptoProviderId cp,
                    svc::crypto::keystore::IKeyStorageProvider& ksp,
                    svc::crypto::keystore::ResourceId key) const noexcept

{
    const auto* factory = svc::crypto::providers::GetFactory(cp);
    if (factory == nullptr)
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("crypto provider %hu is not valid", static_cast<uint16_t>(cp));
        return core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kInvalidArgument);
    }

    const auto cipher = factory->CreateAuthCipher(ksp, CtxAlgId::GCM_AES_128);

    auto err = cipher->SetKey(key, CryptoTransform::kEncrypt);
    if (err != CryptoErrc::kNoError)
    {
        CLOG_ERROR("SetKey failed");
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    err = cipher->Start(nonce.data(), nonce.size());
    if (err != CryptoErrc::kNoError)
    {
        CLOG_ERROR("Start failed");
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    constexpr std::size_t authTagSize = 16U;

    std::vector<std::uint8_t> ciphertext;
    ciphertext.resize(plaintext.size() + authTagSize);

    err = cipher->Encrypt(plaintext.data(), plaintext.size(), ciphertext.data(), ciphertext.size());
    if (err != CryptoErrc::kNoError)
    {
        CLOG_ERROR("Encrypt failed");
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    std::size_t outSize = authTagSize;
    std::uint8_t* authTag = ciphertext.data() + plaintext.size();
    err = cipher->GetDigest(authTag, outSize);
    if (err != CryptoErrc::kNoError)
    {
        CLOG_ERROR("GetDigest failed");
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    return ciphertext;
}

core::Result<std::vector<std::uint8_t>>
CipherImpl::Decrypt(core::Span<const uint8_t> buf,
                    core::Span<const uint8_t> nonce,
                    ipc::crypto_providers::CryptoProviderId cp,
                    svc::crypto::keystore::IKeyStorageProvider& ksp,
                    svc::crypto::keystore::ResourceId key) const noexcept
{
    const std::size_t authTagSize = 16U; // for AES-GCM

    if (buf.size() < authTagSize)
    {
        CLOG_ERROR("input buffer size smaller than auth tag size");
        return core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kInvalidArgument);
    }

    const auto* factory = svc::crypto::providers::GetFactory(cp);
    if (factory == nullptr)
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("crypto provider %hu is not valid", static_cast<uint16_t>(cp));
        return core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kInvalidArgument);
    }

    auto cipher = factory->CreateAuthCipher(ksp, CtxAlgId::GCM_AES_128);

    const std::size_t ciphertextSize = buf.size() - authTagSize;
    const std::size_t plaintextSize = ciphertextSize;

    const auto* const ciphertext = buf.data();
    const auto* const authTag = ciphertext + ciphertextSize;

    auto err = cipher->SetKey(key, CryptoTransform::kDecrypt);
    if (err != CryptoErrc::kNoError)
    {
        CLOG_ERROR("SetKey failed");
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    err = cipher->Start(nonce.data(), nonce.size());
    if (err != CryptoErrc::kNoError)
    {
        CLOG_ERROR("Start failed");
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    std::vector<std::uint8_t> plaintext;
    plaintext.resize(plaintextSize);

    err = cipher->Decrypt(ciphertext,
                          ciphertextSize,
                          authTag,
                          authTagSize,
                          plaintext.data(),
                          plaintextSize);
    if (err != CryptoErrc::kNoError)
    {
        CLOG_ERROR("Decrypt failed");
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    return plaintext;
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
