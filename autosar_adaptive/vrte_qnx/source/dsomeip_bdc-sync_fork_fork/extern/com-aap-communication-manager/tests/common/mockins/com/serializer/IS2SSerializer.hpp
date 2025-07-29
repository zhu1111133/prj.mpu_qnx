#ifndef S2S_SERIALIZER_INTERFACE_HPP
#define S2S_SERIALIZER_INTERFACE_HPP

#include "gmock/gmock.h"

namespace com
{
namespace serializer
{
template<typename SampleType_T>

class IS2SSerializer
{
public:
    MOCK_CONST_METHOD0(GetISignalOutBufferSize, size_t());

    MOCK_METHOD4_T(GetISignalData,
                   bool(std::vector<uint8_t>& iSignalOutBuffer,
                        const SampleType_T* objectp,
                        const std::string& iSignalName,
                        const uint32_t iSignalLength));
};

} // namespace serializer
} // namespace com

#endif
