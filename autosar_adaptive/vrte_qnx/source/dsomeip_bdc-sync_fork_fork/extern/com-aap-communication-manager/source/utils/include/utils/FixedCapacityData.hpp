//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_UTILS_FIXED_CAPACITY_DATA_HPP
#define COM_UTILS_FIXED_CAPACITY_DATA_HPP

/** @brief The max. size of the E2E payload. */
#define MAX_E2E_PAYLOAD_SIZE 16U

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace com
{
namespace utils
{
/**
 * @brief Class used to store a fixed capacity data.
 *
 * @tparam NCapacity The number of bytes for the capacity.
 * @tparam NAlign The alignment of the data storage.
 */
template<size_t NCapacity, size_t NAlign = alignof(size_t)>
class FixedCapacityData
{
public:
    /** @brief Default constructor. */
    FixedCapacityData() : size_(0)
    {
    }

    /** @brief Constructor with given size. */
    FixedCapacityData(size_t size) : size_(size)
    {
    }

    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast below:
    The 'storage_' member variable is created with the corresponding size 'NCapacity' and the correct alignment
    'NAlign'. The memory 'storage_' is reinterpreted as a byte array (uint8_t-pointer).
    The reinterpret_cast is well defined.
    Only when accessing the returned byte array it is advisable to be careful,
    the size 'size()' defined here should always be used.
    The correct use is the responsibility of the user.
    */

    /** @brief Return a pointer to the start of the data. */
    uint8_t* data()
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The memory is interpreted as an uint8 array. See rationale.", true) */
        // clang-format on
        return reinterpret_cast<uint8_t*>(&storage_);
    }

    /** @brief Return a const pointer to the start of the data. */
    const uint8_t* data() const
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The memory is interpreted as an uint8 array. See rationale.", true) */
        // clang-format on
        return reinterpret_cast<const uint8_t*>(&storage_);
    }

    /** @brief Returns the size of the data stored. */
    size_t size() const
    {
        return size_;
    }

private:
    /** @brief Size of the data stored. */
    size_t size_;
    /** @brief The storage for the data. */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "No possible workaround for not using this type of struct.", true)
    // clang-format on
    std::aligned_storage_t<NCapacity, NAlign> storage_{};
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_FIXED_CAPACITY_DATA_HPP
