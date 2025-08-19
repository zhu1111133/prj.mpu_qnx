#ifndef MOCK_S2S_DESERIALIZER_INTERFACE_HPP
#define MOCK_S2S_DESERIALIZER_INTERFACE_HPP

#include "serializer/IS2SDeserializer.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace s2s
{
namespace testing
{
template<typename SampleType_T>

class Mock_IS2SDeserializer : public com::serializer::IS2SDeserializer<SampleType_T>
{
public:
    MOCK_METHOD4_T(SetISignalData,
                   bool(const std::vector<uint8_t>& iSignalInBuffer,
                        SampleType_T* objectp,
                        const std::string& iSignalName,
                        const uint32_t iSignalLength));
};

} // namespace testing
} // namespace s2s
} // namespace com

#endif // MOCK_S2S_DESERIALIZER_INTERFACE_HPP
