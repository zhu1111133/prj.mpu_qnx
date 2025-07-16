//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2025 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef S2S_DESERIALIZER_INTERFACE_HPP
#define S2S_DESERIALIZER_INTERFACE_HPP

#include <string>
#include <vector>

namespace com
{
namespace serializer
{
/**
 * @brief Interface that will be inherited by the S2S deserialization classes
 */
template<typename SampleType_T>
class IS2SDeserializer
{
protected:
    /** @brief Default constructor. */
    IS2SDeserializer() = default;

public:
    /** @brief Copy constructor not allowed. */
    IS2SDeserializer(const IS2SDeserializer&) = delete;

    /** @brief Move constructor not allowed. */
    IS2SDeserializer(IS2SDeserializer&&) = delete;

    /** @brief Virtual destructor. */
    virtual ~IS2SDeserializer() = default;

    /** @brief Copy assignment operator not allowed. */
    IS2SDeserializer& operator=(const IS2SDeserializer&) = delete;

    /** @brief Move assignment operator not allowed. */
    IS2SDeserializer& operator=(IS2SDeserializer&&) = delete;

    /**
     * @brief Function used to set the signal data to a object
     * @param iSignalInBuffer Vector that contains the signal data
     * @param objectp Object where to set the signal data
     * @param iSignalHash Identifier Used to determine which member of the Object should be used to set the signal data
     * @param iSignalLength Length of signal data - used for validation purposes
     * @return TRUE if the object can be used
     */
    virtual bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer,
                                SampleType_T* objectp,
                                const uint32_t iSignalHash,
                                const uint32_t iSignalLength)
        = 0;
};

} // namespace serializer
} // namespace com

#endif
