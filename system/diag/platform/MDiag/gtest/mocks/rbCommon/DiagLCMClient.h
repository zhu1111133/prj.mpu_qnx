#ifndef __DIAGLCMCLIENT_H__
#define __DIAGLCMCLIENT_H__

#include "gmock/gmock.h"

namespace diag {
namespace rbcommon {
namespace proxy {

class DiagLCMClient
{
public:

    static DiagLCMClient& getInstance()
    {
        static DiagLCMClient instance;
        return instance;
    }
    MOCK_METHOD(bool, getSystemMode, (uint8_t&));
    MOCK_METHOD(bool, setSystemMode, (const uint8_t ));
    MOCK_METHOD(void, getEachDamainSystemMode, (std::vector<uint8_t>&));
    MOCK_METHOD(uint8_t, setFastSleepMode, ());
    MOCK_METHOD(void, DiagActiveRequest, ());
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // __DIAGLCMCLIENT_H__