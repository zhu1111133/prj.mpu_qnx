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
