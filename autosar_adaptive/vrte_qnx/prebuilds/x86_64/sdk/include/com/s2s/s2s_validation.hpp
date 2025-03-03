#ifndef S2S_VALIDATION_HPP
#define S2S_VALIDATION_HPP

#include "s2s/s2s_types.hpp"

namespace com
{
namespace s2s
{
/**
 * @brief Function that returns an S2S configuration associated to an event
 * This function will also validate the configuration and will store the result
 * in S2SEventConfig.isConfigurationValid.
 * The following validation will be performed:
 *  - Check that the event has at least 1 signal mapped
 *  - Check that the signals mapped to the event are not duplicated
 *  - Check that the signals mapped to the event are in the same PDU
 *  - Check that the PDU length is greater than 0
 *  - Check that the signals have a length greater than 0
 *  - Check that the signals do not overlap in the PDU
 *  - Check that the signals do not pass the PDU size
 * @param triggerToEventMappings event to signal triggering mappings
 * @param eventName event name
 * @return S2SEventConfig
 */
S2SEventConfig getAndValidateEventConfig(
    const flatbuffers::Vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>>&
        triggerToEventMappings,
    const std::string& eventName);

} // namespace s2s
} // namespace com

#endif
