/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COM_S2S_TESTING_MOCK_S2S_E2E_FACTORY_HPP
#define COM_S2S_TESTING_MOCK_S2S_E2E_FACTORY_HPP

#include "s2s/s2s_types.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace s2s
{
namespace mock
{
class Mock_S2SE2EFactory
{
public:
    MOCK_METHOD(std::vector<com::s2s::S2SE2EProtectorConfig>,
                getProtectors,
                (const flatbuffers::Vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>>&,
                 const std::string&));
    MOCK_METHOD(std::vector<com::s2s::S2SE2ECheckerConfig>,
                getCheckers,
                (const flatbuffers::Vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>>&,
                 const std::string&));
};

} // namespace mock
} // namespace s2s
} // namespace com

#endif
