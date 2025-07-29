//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_SERIALIZEDSAMPLE_HPP
#define COM_BINDING_SERIALIZEDSAMPLE_HPP

#include "utils/Placeholder.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>

namespace com
{
namespace binding
{
/**
 * @brief A serialized sample.
 *
 * This class acts as overlay for not further defined storage.
 * The storage must be at least as big as the size info (uint64_t),
 * keeping the size information in bound of the storage lies in
 * responsibility of the user.
 */
class SerializedSample
{
public:
    static const size_t SOMEIP_HEADER_SIZE{8U}; ///< Bytes reserved for the SOME/IP Header Part 2

    /** @brief Constructor with given size. */
    SerializedSample(size_t size = 0U) : size_(size)
    {
    }

    /**
     * @brief Return the size of the sample (SOME/IP Header + payload).
     *
     * @return size_t The total size.
     */
    size_t size() const
    {
        return size_;
    }

    /**
     * @brief Return the size of the payload.
     *
     * @return size_t The size of the payload.
     */
    size_t payloadSize() const
    {
        if (size_ < SOMEIP_HEADER_SIZE)
        {
            return 0U;
        }
        else
        {
            return (size_ - SOMEIP_HEADER_SIZE);
        }
    }

    /**
     * @brief Resize the sample to the given size.
     *
     * The user has to provide a maxSize parameter, which the resizing is checked against.
     * if newSize is too big, no changes are done.
     *
     * @param newSize The new size to be set.
     * @param maxSize The max size to compare against.
     * @return bool Whether resizing was successful.
     */
    bool resize(size_t newSize, size_t maxSize = std::numeric_limits<size_t>::max())
    {
        if (newSize <= maxSize)
        {
            size_ = newSize;
        }
        return (newSize <= maxSize);
    }

    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast and check_reinterpret_cast_extended below:
    The first reinterpret cast brings the this-pointer in a calculable form as 'size_t' type. This can be used to
    calculate the start address of the section of the 'SerializedSample' object that starts after the header. The second
    reinterpret-cast makes the section area accessible as a byte-stream which is then also returned.
    Therefore, the following reinterpret-casts are well defined.
    */
    /**
     * @brief Return a pointer to the data section of the sample.
     *
     * @param Start position of acquired data.
     *
     * @return uint8_t* The data.
     */
    uint8_t* data(size_t dataPosition = 0U)
    {
        // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "The start address is calculated here and saved as size_t. See rationale.", true)
        size_t startAddress{reinterpret_cast<size_t>(this) + GetHeaderSize()};

        if (dataPosition >= (std::numeric_limits<size_t>::max() - startAddress))
        {
            return nullptr;
        }
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The value of the section-start-address is converted back into a byte-array-pointer. See rationale.", true)
        return reinterpret_cast<uint8_t*>((startAddress + dataPosition));
    }

    /**
     * @brief Return a pointer to the data section of the sample.
     *
     * @param Start position of acquired data.
     *
     * @return const uint8_t* The data.
     */
    const uint8_t* data(size_t dataPosition = 0U) const
    {
        // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "The start address is calculated here and saved as size_t. See rationale.", true)
        size_t startAddress{reinterpret_cast<size_t>(this) + GetHeaderSize()};

        if (dataPosition >= (std::numeric_limits<size_t>::max() - startAddress))
        {
            return nullptr;
        }
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The value of the section-start-address is converted back into a byte-array-pointer. See rationale.", true)
        return reinterpret_cast<const uint8_t*>((startAddress + dataPosition));
    }

    /**
     * @brief Return a pointer to the serialized payload section of the sample.
     *
     * @param Start position of acquired payload.
     *
     * @return uint8_t* The payload.
     */
    uint8_t* payload(size_t dataPosition = 0U)
    {
        if (dataPosition >= (std::numeric_limits<size_t>::max() - SOMEIP_HEADER_SIZE))
        {
            return nullptr;
        }
        return data(SOMEIP_HEADER_SIZE + dataPosition);
    }

    /**
     * @brief Return a pointer to the serialized payload section of the sample.
     *
     * @param Start position of acquired payload.
     *
     * @return const uint8_t* The payload.
     */
    const uint8_t* payload(size_t dataPosition = 0U) const
    {
        if (dataPosition >= (std::numeric_limits<size_t>::max() - SOMEIP_HEADER_SIZE))
        {
            return nullptr;
        }
        return data(SOMEIP_HEADER_SIZE + dataPosition);
    }

    /**
     * @brief Return the size of the header.
     *
     * @return size_t The size of the header.
     */
    static size_t GetHeaderSize()
    {
        return sizeof(uint64_t);
    }

    /**
     * @brief Return the total size of the resevered bytes (size header + SOME/Ip header)
     *
     * @return size_t The size of the reserved bytes.
     */
    static size_t GetTotalReserved()
    {
        return (GetHeaderSize() + SOMEIP_HEADER_SIZE);
    }

private:
    /** @brief Size info. */
    uint64_t size_;
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_SERIALIZEDSAMPLE_HPP
