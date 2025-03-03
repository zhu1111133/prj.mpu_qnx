//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_UTILS_FIXED_SIZE_QUEUE_HPP
#define COM_UTILS_FIXED_SIZE_QUEUE_HPP

#include "ara/core/result.h"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace utils
{
inline namespace mockin
{
template<typename T, size_t N>
class FixedSizeQueue
{
public:
    MOCK_METHOD1(emplace, ara::core::Result<void>(pipc::utils::Command<void(pipc::utils::Placeholder&)>));
    MOCK_METHOD0(empty, bool());
    MOCK_METHOD0(pop, void());
    MOCK_METHOD0(front, pipc::utils::Command<void(pipc::utils::Placeholder&)>());
};
} // namespace mockin
} // namespace utils
} // namespace com

#endif // COM_UTILS_FIXED_SIZE_QUEUE_HPP
