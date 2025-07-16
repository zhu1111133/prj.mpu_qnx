/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef S2S_VALIDATION_HPP
#define S2S_VALIDATION_HPP

#include "mocks/com/s2s/Mock_s2s_validation.hpp"

namespace com
{
namespace s2s
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
static Mock_S2SValidation* MockS2SValidation;

} // namespace mock

inline namespace mockin
{
/** @brief Wrapper functions to call the static object's functions. */

static inline S2SEventConfig getAndValidateEventConfig(
    const flatbuffers::Vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>>&
        triggerToEventMappings,
    const std::string& eventName)
{
    return mock::MockS2SValidation->getAndValidateEventConfig(triggerToEventMappings, eventName);
}
} // namespace mockin
} // namespace s2s
} // namespace com

#endif
