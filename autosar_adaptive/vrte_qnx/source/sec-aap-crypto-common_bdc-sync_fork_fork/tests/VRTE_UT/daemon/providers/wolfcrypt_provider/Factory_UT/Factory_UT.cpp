#include <gtest/gtest.h>

#include "AlgId.hpp"
#include "MockKeyStorageProvider.hpp"
#include "providers/wolfcrypt_provider/Factory.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;

TEST(DaemonWolfsslFactory, All)
{
    MockKeyStorageProvider ksp;

    svc::crypto::providers::wolfcrypt_provider::Factory f;

    ASSERT_TRUE(f.CreateCryptoProvider(ksp));
    ASSERT_TRUE(f.CreateKeyDerivFunc(datastore::kdf::DataWrapper::Sptr{}, ksp, CtxAlgId::PBKDF2));
    ASSERT_TRUE(f.CreateBlockCipher(ksp));
    ASSERT_TRUE(f.CreateMac(ksp, CtxAlgId::CMAC_AES_128));
    ASSERT_TRUE(f.CreateKeyWrapper(datastore::keywrapper::DataWrapper::Sptr{}, ksp));
    ASSERT_TRUE(f.CreateRng(CtxAlgId::RNG_GLOBAL));
    ASSERT_TRUE(f.CreateStreamCipher(ksp, CtxAlgId::CTR_AES_128));
    ASSERT_TRUE(f.CreateHashFunc(datastore::hashfunc::DataWrapper::Sptr{}, ksp, CtxAlgId::SHA_1));
    ASSERT_TRUE(f.CreateAuthCipher(ksp, CtxAlgId::GCM_AES_128));
    ASSERT_TRUE(f.CreateSigner(ksp, CtxAlgId::EDDSA_ED25519));
    ASSERT_TRUE(f.CreateVerifier(ksp, CtxAlgId::ECDSA_SECP256R1_SHA_256));
    ASSERT_TRUE(f.CreateDecryptorPrivate(ksp));
    ASSERT_TRUE(f.CreateEncryptorPublic(ksp));
    ASSERT_TRUE(f.CreateKeyDecapsulator(ksp));
    ASSERT_TRUE(f.CreateKeyEncapsulator(ksp));
    ASSERT_TRUE(f.CreateSigEncode(ksp));
    ASSERT_TRUE(f.CreateMsgRecovery(ksp));
    ASSERT_TRUE(f.CreateKeyAgree(ksp, CtxAlgId::ECDH_256));
    // wolfssl does not support an external storage provider, so a nullptr is returned
    ASSERT_FALSE(f.CreatePersistentKeyStorage());
    ASSERT_FALSE(f.CreateEphemeralKeyStorage());
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
