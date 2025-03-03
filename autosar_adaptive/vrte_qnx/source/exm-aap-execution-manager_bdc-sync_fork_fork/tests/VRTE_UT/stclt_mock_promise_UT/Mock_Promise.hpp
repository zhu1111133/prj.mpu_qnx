
//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
/// @copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.

//====================================================================================

#ifndef MOCK_PROMISE_HPP_INCLUDED
#define MOCK_PROMISE_HPP_INCLUDED

#include "ara/core/promise.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{
namespace core
{

template <typename T, typename E = ErrorCode>
class MockPromise : public Promise<T, E>
{
};

template <typename E>
class MockPromise<void, E> : public Promise<void, E>
{
public:
    MOCK_METHOD0(get_future, Future<void, E>());
};

static std::unique_ptr<MockPromise<void>> s_mockPromise_p{};

template <typename E>
Future<void, E> Promise<void, E>::get_future(void)
{
    std::cout << "ara::core::Future<void, E>  ara::core::Promise<void, E>::get_future(void)" << std::endl;
    return s_mockPromise_p->get_future();
}

} // namespace core
} // namespace ara

#endif // MOCK_PROMISE_HPP_INCLUDED
