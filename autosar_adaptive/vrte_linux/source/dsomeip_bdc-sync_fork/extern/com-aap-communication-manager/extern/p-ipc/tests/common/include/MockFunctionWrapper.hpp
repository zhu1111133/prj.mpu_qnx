/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef TESTS_COMMON_MOCKFUNCTIONWRAPPER_HPP
#define TESTS_COMMON_MOCKFUNCTIONWRAPPER_HPP

#include "gmock/gmock.h"

/**
 * @brief Function wrapper for gmock's MockFunction class.
 *
 * This is a convenience wrapper for testing, which can be used to simplify injecting
 * gmock's MockFunctions into PIPC Commands.
 *
 * @tparam F Type of the function.
 */
template<typename F>
class MockFunctionWrapper;

template<typename R, typename... Args>
class MockFunctionWrapper<R(Args...)> : public testing::MockFunction<R(Args...)>
{
    using BaseClass = testing::MockFunction<R(Args...)>;

public:
    MockFunctionWrapper() : function_(BaseClass::AsStdFunction())
    {
    }

    /**
     * @brief Get the mock as std::function.
     *
     * The function behaves almost identical to gmock's AsStdFunction,
     * it returns a reference to a std::function object stored in the wrapper
     * instead of a temporary object.
     *
     * @return std::function<R(Args...)>&
     */
    std::function<R(Args...)>& AsStdFunction()
    {
        return function_;
    }

private:
    /** @brief The mock as std function. */
    std::function<R(Args...)> function_;
};

#endif // TESTS_COMMON_MOCKFUNCTIONWRAPPER_HPP
