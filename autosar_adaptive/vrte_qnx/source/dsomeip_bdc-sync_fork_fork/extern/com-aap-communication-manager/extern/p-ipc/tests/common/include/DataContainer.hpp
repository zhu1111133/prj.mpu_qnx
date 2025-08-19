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

#ifndef TEST_COMMON_DATA_CONTAINER_HPP
#define TEST_COMMON_DATA_CONTAINER_HPP

#include <cstddef>
#include <cstdint>
#include <type_traits>

/** @brief A generic container with a data array. */
template<size_t N, bool TriviallyDestructible = true>
struct DataContainer;

template<size_t N>
struct DataContainer<N, true>
{
    /** @brief Constructor with some value initialization. */
    DataContainer(uint64_t val = 0) noexcept
    {
        for (size_t i = 0; i < N / 8; i++)
            payload[i] = val;
    }

    /** @brief Volatile to suppress compiler optimizations. */
    // TODO: use std::array
    volatile uint64_t payload[N / 8U];
    static_assert(N % 8 == 0, "N must be a multiple of 8");
};

template<size_t N>
struct DataContainer<N, false> : public DataContainer<N, true>
{
    using DataContainer<N, true>::DataContainer;

    /** @brief Destructor with resetting values to 0. */
    ~DataContainer()
    {
        for (size_t i = 0; i < N / 8; i++)
            this->payload[i] = 0;
    }
};

#endif // TEST_COMMON_DATA_CONTAINER_HPP
