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

#ifndef PIPC_SA_UTILS_VARIABLESIZEARRAY_HPP
#define PIPC_SA_UTILS_VARIABLESIZEARRAY_HPP

#include <memory>

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Variable Size Array class.
 *
 * The variable size of the array has to be initialized during the initialization phase. It allocates an array of a
 * given size. The class uses an unique_ptr which deletes the allocated array if it goes out of scope. To allocate the
 * array the new operator is used to ensure that in case of not enough free heap to allocate the array, a nullptr and no
 * exception is thrown. The required initialization sequence is required 1. constructor call 2. init() call.
 */
template<typename T>
class VariableSizeArray
{
public:
    VariableSizeArray()  = default;
    ~VariableSizeArray() = default;

    /** @brief Overloaded index operator. */
    T& operator[](size_t i)
    {
        return memory_[i];
    }

    /** @brief Reset the private ptr and allocate the T[size] array. */
    void init(size_t size)
    {
        memory_.reset(new T[size]);
        size_ = size;
    }

    /** @brief Return the actual size of the array. */
    size_t size() const
    {
        return size_;
    }

private:
    /** @brief The internal ptr to the allocated array. */
    std::unique_ptr<T[]> memory_{nullptr};
    /** @brief The size of the array. */
    size_t size_{0};
};

} // namespace utils
} // namespace pipc_sa

#endif
