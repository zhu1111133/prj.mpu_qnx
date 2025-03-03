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

#ifndef PIPC_SHMEM_TESTING_MOCK_SAMPLE_POOL_HPP
#define PIPC_SHMEM_TESTING_MOCK_SAMPLE_POOL_HPP

#include "pipc/loan/SamplePtr.hpp"
#include "pipc/utils/StringView.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace loan
{
namespace mock
{
template<typename T, size_t NMaxSlots>
class Mock_SamplePool
{
public:
    using SamplePtr = loan::SamplePtr<T>;

    Mock_SamplePool(const utils::StringView&, size_t, size_t)
    {
    }

    /** @brief Mock of init method */
    MOCK_METHOD2(init, void(utils::StringView&, size_t));

    /** @brief Mock of create method */
    MOCK_METHOD1(create, void(mode_t));

    /** @brief Mock of open method */
    MOCK_METHOD0(open, void());

    /** @brief Mock of allocate method */
    MOCK_METHOD0_T(allocate, SamplePtr());

    /** @brief Mock of capacity method */
    MOCK_CONST_METHOD0(capacity, size_t());

    /** @brief Mock of size method */
    MOCK_CONST_METHOD0(size, size_t());
};

} // namespace mock
} // namespace loan
} // namespace pipc

#endif // PIPC_SHMEM_TESTING_MOCK_SAMPLE_POOL_HPP
