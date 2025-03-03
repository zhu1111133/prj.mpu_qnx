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

#ifndef PIPC_UTILS_MOCK_MOCK_SEMAPHORE_HPP
#define PIPC_UTILS_MOCK_MOCK_SEMAPHORE_HPP

#include "pipc/utils/TimeSpec.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace utils
{
namespace mock
{
class Mock_Semaphore
{
public:
    template<typename... Args>
    Mock_Semaphore(Args&&...)
    {
    }

    MOCK_METHOD0(wait, void());

    template<typename T>
    bool waitFor(T)
    {
        return waitFor_();
    }
    MOCK_METHOD0(waitFor_, bool());

    MOCK_METHOD0(post, void());

    MOCK_METHOD0(reset, void());
};

} // namespace mock
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_MOCK_MOCK_SEMAPHORE_HPP
