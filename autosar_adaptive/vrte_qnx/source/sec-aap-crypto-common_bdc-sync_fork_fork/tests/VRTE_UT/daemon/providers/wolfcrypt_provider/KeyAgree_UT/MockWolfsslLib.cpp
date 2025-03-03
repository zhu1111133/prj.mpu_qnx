#include "MockWolfsslLib.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
MockWolfsslLib::MockWolfsslLib()
{
    mPtr = this;
    ON_CALL(*this, wc_GetErrorString).WillByDefault(Return("defaultError"));
}

MockWolfsslLib::~MockWolfsslLib()
{
    mPtr = nullptr;
}
MockWolfsslLib* MockWolfsslLib::mPtr = nullptr;

extern "C"
{
    const char* wc_GetErrorString(int error)
    {
        return MockWolfsslLib::mPtr->wc_GetErrorString(error);
    }

    int wc_ecc_init(ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_init(key);
    }

    int wc_ecc_free(ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_free(key);
    }

    int wc_ecc_import_x963(const byte* in, word32 inLen, ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_import_x963(in, inLen, key);
    }

    int wc_ecc_import_private_key(const byte* priv,
                                  word32 privSz,
                                  const byte* pub,
                                  word32 pubSz,
                                  ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_import_private_key(priv, privSz, pub, pubSz, key);
    }

    int wc_ecc_shared_secret(ecc_key* private_key, ecc_key* public_key, byte* out, word32* outlen)
    {
        return MockWolfsslLib::mPtr->wc_ecc_shared_secret(private_key, public_key, out, outlen);
    }

    int wc_curve25519_init(curve25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_init(key);
    }

    int
    wc_curve25519_import_public_ex(const byte* in, word32 inLen, curve25519_key* key, int endian)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_import_public_ex(in, inLen, key, endian);
    }

    int wc_curve25519_import_private_ex(const byte* priv,
                                        word32 privSz,
                                        curve25519_key* key,
                                        int endian)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_import_private_ex(priv, privSz, key, endian);
    }

    int wc_curve25519_shared_secret_ex(curve25519_key* private_key,
                                       curve25519_key* public_key,
                                       byte* out,
                                       word32* outlen,
                                       int endian)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_shared_secret_ex(private_key,
                                                                    public_key,
                                                                    out,
                                                                    outlen,
                                                                    endian);
    }

    void wc_curve25519_free(curve25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_free(key);
    }

    int wc_PBKDF2(byte* output,
                  const byte* passwd,
                  int pLen,
                  const byte* salt,
                  int sLen,
                  int iterations,
                  int kLen,
                  int typeH)
    {
        return MockWolfsslLib::mPtr
            ->wc_PBKDF2(output, passwd, pLen, salt, sLen, iterations, kLen, typeH);
    }

    int wc_AesSetKeyDirect(Aes* aes, const byte* key, word32 len, const byte* iv, int dir)
    {
        return MockWolfsslLib::mPtr->wc_AesSetKeyDirect(aes, key, len, iv, dir);
    }

    int wc_AesDecryptDirect(Aes* aes, byte* out, const byte* in)
    {
        return MockWolfsslLib::mPtr->wc_AesDecryptDirect(aes, out, in);
    }

    int wc_AesEncryptDirect(Aes* aes, byte* out, const byte* in)
    {
        return MockWolfsslLib::mPtr->wc_AesEncryptDirect(aes, out, in);
    }

    int wc_HKDF(int type,
                const byte* inKey,
                word32 inKeySz,
                const byte* salt,
                word32 saltSz,
                const byte* info,
                word32 infoSz,
                byte* out,
                word32 outSz)
    {
        return MockWolfsslLib::mPtr
            ->wc_HKDF(type, inKey, inKeySz, salt, saltSz, info, infoSz, out, outSz);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
