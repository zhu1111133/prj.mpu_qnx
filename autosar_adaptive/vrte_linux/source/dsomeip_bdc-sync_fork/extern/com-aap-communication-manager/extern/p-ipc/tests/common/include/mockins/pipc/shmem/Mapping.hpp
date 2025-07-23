/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_SHMEM_MAPPING_HPP
#define PIPC_SHMEM_MAPPING_HPP

#include "mocks/pipc/shmem/Mock_Mapping.hpp"

namespace pipc
{
namespace shmem
{
// using Mapping = testing::NiceMock<mock::Mock_Mapping>;
class Mapping : public mock::Mock_Mapping
{
};
} // namespace shmem
} // namespace pipc

#endif // PIPC_SHMEM_MAPPING_HPP
