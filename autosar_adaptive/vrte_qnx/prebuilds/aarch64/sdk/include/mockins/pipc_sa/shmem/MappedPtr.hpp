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

#ifndef PIPC_SA_SHMEM_MAPPED_PTR_HPP
#define PIPC_SA_SHMEM_MAPPED_PTR_HPP

#include "mocks/pipc_sa/shmem/Mock_MappedPtr.hpp"

namespace pipc_sa
{
namespace shmem
{
inline namespace mockin
{
template<typename T>
using MappedPtr = mock::internal::Mock_MappedPtr<T>;

} // namespace mockin
} // namespace shmem
} // namespace pipc_sa
#endif // PIPC_SA_SHMEM_MAPPED_PTR_HPP
