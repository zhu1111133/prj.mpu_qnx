#ifndef S2S_TRANSLATION_HPP
#define S2S_TRANSLATION_HPP

#include "s2s/s2s_types.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace s2s
{
// IMPORTANT: initializing the unique_ptr "mockedPutISignalDataToPdu_" should be done in the test_suite constructor
static std::unique_ptr<testing::MockFunction<bool()>> mockedPutISignalDataToPdu_;
inline bool putISignalDataToPdu(uint8_t*, std::vector<uint8_t>&, const ISignalConfig&)
{
    return mockedPutISignalDataToPdu_->Call();
}

static std::unique_ptr<testing::MockFunction<bool(const uint8_t*, std::vector<uint8_t>&, const ISignalConfig&)>>
    mockedGetISignalDataFromPdu_;
inline bool getISignalDataFromPdu(const uint8_t* arg1, std::vector<uint8_t>& arg2, const ISignalConfig& arg3)
{
    return mockedGetISignalDataFromPdu_->Call(arg1, arg2, arg3);
}
} // namespace s2s
} // namespace com
#endif
