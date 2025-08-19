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

#ifndef PIPC_QNX_CONNECTION_HPP
#define PIPC_QNX_CONNECTION_HPP

#include "mocks/pipc/qnx/Mock_Connection.hpp"

namespace pipc
{
namespace qnx
{
inline namespace mockin
{
using Connection = mock::Mock_Connection;

} // namespace mockin
} // namespace qnx
} // namespace pipc

#endif // PIPC_QNX_CONNECTION_HPP
