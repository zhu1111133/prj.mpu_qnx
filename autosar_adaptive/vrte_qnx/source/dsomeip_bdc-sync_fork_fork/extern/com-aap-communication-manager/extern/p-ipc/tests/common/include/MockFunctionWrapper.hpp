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

#ifndef TESTS_COMMON_MOCKFUNCTIONWRAPPER_HPP
#define TESTS_COMMON_MOCKFUNCTIONWRAPPER_HPP

#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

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
    using Command   = pipc::utils::Command<R(pipc::utils::Placeholder&, Args...)>;

public:
    MockFunctionWrapper() : function_(BaseClass::AsStdFunction())
    {
    }

    ~MockFunctionWrapper()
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

    /**
     * @brief Get the mock as Command for testing purpose
     *
     * @return Command
     */
    auto asCommand()
    {
        return Command::template create<decltype(&MockFunctionWrapper::call), &MockFunctionWrapper::call>(*this);
    }

    /**
     * @brief Get the mock as const Command for testing purpose
     *
     * @return Command
     */
    auto asConstCommand() const
    {
        return Command::template create<decltype(&MockFunctionWrapper::call), &MockFunctionWrapper::callConst>(*this);
    }

    /**
     * @brief A function with the WrapperFunction signature that can be used for
     *        Command creation. Just calls the internal function_.
     *
     * @param args
     * @return R
     */
    R call(Args&&... args)
    {
        return function_(std::forward<Args>(args)...);
    }

    R callConst(Args&&... args) const
    {
        return function_(std::forward<Args>(args)...);
    }

private:
    /** @brief The mock as std function. */
    std::function<R(Args...)> function_;
};

#endif // TESTS_COMMON_MOCKFUNCTIONWRAPPER_HPP
