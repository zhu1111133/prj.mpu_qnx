#ifndef S2S_DESERIALIZER_INTERFACE_HPP
#define S2S_DESERIALIZER_INTERFACE_HPP

#include "mocks/com/serializer/Mock_IS2SDeserializer.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace serializer
{
using SampleType       = uint8_t;
using IS2SDeserializer = com::s2s::testing::Mock_IS2SDeserializer<SampleType>;

} // namespace serializer
} // namespace com

#endif
