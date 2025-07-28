#ifndef MOCK_S2S_SERIALIZER_INTERFACE_HPP
#define MOCK_S2S_SERIALIZER_INTERFACE_HPP

#include "serializer/IS2SSerializer.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace serializer
{
namespace testing
{
template<typename SampleType_T>

class Mock_IS2SSerializer : public com::serializer::IS2SSerializer<SampleType_T>
{
public:
    MOCK_METHOD4_T(GetISignalData,
                   bool(std::vector<uint8_t>& iSignalOutBuffer,
                        const SampleType_T* objectp,
                        const std::string& iSignalName,
                        const uint32_t iSignalLength));
};

} // namespace testing
} // namespace serializer
} // namespace com

#endif // MOCK_S2S_SERIALIZER_INTERFACE_HPP
