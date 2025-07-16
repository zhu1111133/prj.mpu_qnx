/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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
template<typename T, size_t NLength>
class Mock_SamplePool
{
public:
    using SamplePtr = loan::SamplePtr<T>;

    Mock_SamplePool(const utils::StringView&, size_t)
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
