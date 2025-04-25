#ifndef __DIAGSECURITYCLIENT_H__
#define __DIAGSECURITYCLIENT_H__

#include "gmock/gmock.h"

typedef uint8_t SignatureKeyType;

namespace diag {
namespace rbcommon {
namespace proxy {

class DiagSecurityClient
{
public:

    static DiagSecurityClient& getInstance()
    {
        static DiagSecurityClient instance;
        return instance;
    }
    MOCK_METHOD(bool, GetSignatureKeyType, (SignatureKeyType&));
    MOCK_METHOD(bool, SetLifecycle, (const std::vector<uint8_t>&));
    MOCK_METHOD(bool, GetLifecycle, (uint8_t&));
    MOCK_METHOD(void, GetSeed, (const uint32_t,std::vector<uint8_t>&));
    MOCK_METHOD(void, SecAccVerify, (const std::vector<uint8_t>&,uint8_t&));
    MOCK_METHOD(void, InjectKey, (const uint8_t&,const std::vector<uint8_t>&,std::vector<uint8_t>&));
    MOCK_METHOD(void, GetKeyInjectResult, (const uint8_t&,const uint8_t&,std::vector<uint8_t>&));
    MOCK_METHOD(bool, GetALLKeyInjectResult, (const std::vector<uint8_t>&,std::vector<uint8_t>&));
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // __DIAGSECURITYCLIENT_H__