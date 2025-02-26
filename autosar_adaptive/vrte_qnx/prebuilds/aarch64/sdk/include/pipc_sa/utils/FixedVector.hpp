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

#ifndef PIPC_SA_UTILS_FIXEDVECTOR_HPP
#define PIPC_SA_UTILS_FIXEDVECTOR_HPP

#include <vector>

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Vector with fixed size capacity.
 *
 * @remark
 * We cannot use the VFC fixed vector implementation as of now, because it
 * supports neither emplacing nor move semantics.
 *
 * For example:
 * If we try to erase an element from a vector with elements, which are not
 * copy-assignable, the code will fail!
 *
 */
template<typename T, size_t N>
using FixedVector = std::vector<T>;

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_FIXEDVECTOR_HPP
