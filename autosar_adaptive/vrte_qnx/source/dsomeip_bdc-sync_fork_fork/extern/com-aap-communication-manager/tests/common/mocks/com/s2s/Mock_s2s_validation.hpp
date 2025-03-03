/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COM_S2S_TESTING_MOCK_S2S_VALIDATION_HPP
#define COM_S2S_TESTING_MOCK_S2S_VALIDATION_HPP

#include "s2s/s2s_types.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace s2s
{
namespace mock
{
class Mock_S2SValidation
{
public:
    MOCK_METHOD(S2SEventConfig,
                getAndValidateEventConfig,
                (const flatbuffers::Vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>>&,
                 const std::string&));
};

} // namespace mock
} // namespace s2s
} // namespace com

#endif // COM_S2S_TESTING_MOCK_S2S_VALIDATION_HPP
