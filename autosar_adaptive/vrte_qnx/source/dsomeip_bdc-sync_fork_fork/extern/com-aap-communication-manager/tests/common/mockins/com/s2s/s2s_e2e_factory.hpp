/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef S2S_E2E_FACTORY_HPP
#define S2S_E2E_FACTORY_HPP

#include "mocks/com/s2s/Mock_s2s_e2e_factory.hpp"

namespace com
{
namespace s2s
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
static Mock_S2SE2EFactory* MockS2SE2EFactory;

} // namespace mock

inline namespace mockin
{
/** @brief Wrapper functions to call the static object's functions. */

static inline std::vector<com::s2s::S2SE2EProtectorConfig> getProtectors(
    const flatbuffers::Vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>>&
        triggerToEventMappings,
    const std::string& eventName)
{
    return mock::MockS2SE2EFactory->getProtectors(triggerToEventMappings, eventName);
}

static inline std::vector<com::s2s::S2SE2ECheckerConfig> getCheckers(
    const flatbuffers::Vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>>&
        triggerToEventMappings,
    const std::string& eventName)
{
    return mock::MockS2SE2EFactory->getCheckers(triggerToEventMappings, eventName);
}
} // namespace mockin
} // namespace s2s
} // namespace com

#endif
