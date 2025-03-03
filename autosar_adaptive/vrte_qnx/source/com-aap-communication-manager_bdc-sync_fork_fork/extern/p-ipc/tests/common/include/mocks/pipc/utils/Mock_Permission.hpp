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

#ifndef PIPC_UTILS_MOCK_PERMISSION_HPP
#define PIPC_UTILS_MOCK_PERMISSION_HPP

namespace pipc
{
namespace utils
{
namespace mock
{
enum class Mock_Permission : uint8_t
{
    kNone      = 0,
    kRead      = 1, /**< Read permission */
    kWrite     = 2, /**< Write permission */
    kReadWrite = 3  /**< Read & Write permission */
};
} // namespace mock
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_MOCK_PERMISSION_HPP
