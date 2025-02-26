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

    int wc_AesSetKeyDirect(Aes* aes, const byte* key, word32 len, const byte* iv, int dir)
    {
        return MockWolfsslLib::mPtr->wc_AesSetKeyDirect(aes, key, len, iv, dir);
    }

    int wc_AesSetKey(Aes* aes, const byte* userKey, word32 keylen, const byte* iv, int dir)
    {
        return MockWolfsslLib::mPtr->wc_AesSetKey(aes, userKey, keylen, iv, dir);
    }

    int wc_AesCtrEncrypt(Aes* aes, byte* out, const byte* in, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_AesCtrEncrypt(aes, out, in, sz);
    }

    int wc_AesCbcEncrypt(Aes* aes, byte* out, const byte* in, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_AesCbcEncrypt(aes, out, in, sz);
    }

    int wc_AesCbcDecrypt(Aes* aes, byte* out, const byte* in, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_AesCbcDecrypt(aes, out, in, sz);
    }

    int mp_init(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_init(a);
    }

    int mp_unsigned_bin_size(const mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_unsigned_bin_size(a);
    }

    int mp_add(const mp_int* a, const mp_int* b, mp_int* r)
    {
        return MockWolfsslLib::mPtr->mp_add(a, b, r);
    }

    int mp_sub(const mp_int* a, const mp_int* b, mp_int* r)
    {
        return MockWolfsslLib::mPtr->mp_sub(a, b, r);
    }

    int mp_set_int(mp_int* a, unsigned long b)
    {
        return MockWolfsslLib::mPtr->mp_set_int(a, b);
    }

    void mp_clear(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_clear(a);
    }

    int mp_copy(const mp_int* a, mp_int* r)
    {
        return MockWolfsslLib::mPtr->mp_copy(a, r);
    }

    int mp_read_unsigned_bin(mp_int* a, const byte* in, word32 inSz)
    {
        return MockWolfsslLib::mPtr->mp_read_unsigned_bin(a, in, inSz);
    }

    int mp_to_unsigned_bin(const mp_int* a, byte* out)
    {
        return MockWolfsslLib::mPtr->mp_to_unsigned_bin(a, out);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
