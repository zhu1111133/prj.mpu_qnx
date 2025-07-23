/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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

    /** @brief Return a pointer to the start of the data. */
    uint8_t* data()
    {
        return reinterpret_cast<uint8_t*>(&storage_);
    }

    /** @brief Return a const pointer to the start of the data. */
    const uint8_t* data() const
    {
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
    std::aligned_storage_t<NCapacity, NAlign> storage_;
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_FIXED_CAPACITY_DATA_HPP
