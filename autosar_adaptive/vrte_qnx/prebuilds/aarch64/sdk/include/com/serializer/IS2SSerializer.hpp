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

#ifndef S2S_SERIALIZER_INTERFACE_HPP
#define S2S_SERIALIZER_INTERFACE_HPP

#include <string>
#include <vector>

namespace com
{
namespace serializer
{
/**
 * @brief Interface that will be inherited by the S2S serialization classes
 */
template<typename SampleType_T>
class IS2SSerializer
{
protected:
    /** @brief Default constructor. */
    IS2SSerializer() = default;

public:
    /** @brief Copy constructor not allowed. */
    IS2SSerializer(const IS2SSerializer&) = delete;

    /** @brief Move constructor not allowed. */
    IS2SSerializer(IS2SSerializer&&) = delete;

    /** @brief Virtual destructor. */
    virtual ~IS2SSerializer() = default;

    /** @brief Copy assignment operator not allowed. */
    IS2SSerializer& operator=(const IS2SSerializer&) = delete;

    /** @brief Move assignment operator not allowed. */
    IS2SSerializer& operator=(IS2SSerializer&&) = delete;

    /**
     * @brief Function to get the minimum size the signal out buffer must have.
     * @return The size of the buffer.
     */
    virtual size_t GetISignalOutBufferSize() const = 0;

    /**
     * @brief Function used to get the signal data from a object
     * @param iSignalOutBuffer Vector where the signal data will be placed
     * @param objectp Object from where to extract the signal data
     * @param iSignalHash Identifier used to determine which member of the Object should be used to extract the signal data
     * @param iSignalLength Length of signal data - used for validation purposes
     * @return TRUE if out vector can be used
     */
    virtual bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer,
                                const SampleType_T* objectp,
                                const uint32_t iSignalHash,
                                const uint32_t iSignalLength)
        = 0;
};

} // namespace serializer
} // namespace com

#endif
