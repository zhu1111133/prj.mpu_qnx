//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_IProxyMethod.hpp
/// @brief     Declaration/Definition of Mock_IProxyMethod
/// @author    huy7si
//=============================================================================

#ifndef ARA_COM_TESTING_MOCK_IPROXY_METHOD_HPP
#define ARA_COM_TESTING_MOCK_IPROXY_METHOD_HPP

#include "ara/com/IProxyMethod.hpp"
#include "ara/com/IProxyMethodFireForget.hpp"
#include "ara/core/promise.h"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace testing
{
using ::testing::_;
using ::testing::Return;

///@brief Mock declaration/definition for IProxyMethod interface
/// Creating mocks for the IProxyMethod comes with some restrictions from gmock side.
/// 1. gmock does not support variadic templates in such a way, that only one mock can handle a flexible number of
/// argument types.
///      -> For each fix number of argument types one dedicated mock has to be provided.
/// 2. gmock does not allow to mock overloaded () operator directly.
///      -> Manual mock implemetation needs to be provided.
///      -> In order to use gmock EXPECTATIONS, a separate MOCK function is called internally.
///

/**
 * \brief Generic mock, which throws away the input arguments
 *
 * This doesn't allow for checking against given inputs,
 * but it's enough for simple EXPECT_CALL use cases
 *
 * TODO: We could actually write out the first couple of operator() calls
 * and then we have only one class again..
 */
template<typename... TArgs>
class Mock_IProxyMethodFireForget : public IProxyMethodFireForget<TArgs...>
{
public:
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());

    MOCK_METHOD0_T(BracketOperator, void());

    void operator()(const TArgs...) override
    {
        BracketOperator();
    }
};

template<typename TArg0>
class Mock_IProxyMethodFireForgetArg1 : public IProxyMethodFireForget<TArg0>
{
public:
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());

    MOCK_METHOD1_T(BracketOperator, void(const TArg0));
    virtual void operator()(const TArg0 arg0) override
    {
        BracketOperator(arg0);
    }
};

template<typename TArg0, typename TArg1>
class Mock_IProxyMethodFireForgetArg2 : public IProxyMethodFireForget<TArg0, TArg1>
{
public:
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());

    MOCK_METHOD2_T(BracketOperator, void(const TArg0, const TArg1));
    virtual void operator()(const TArg0 arg0, const TArg1 arg1) override
    {
        BracketOperator(arg0, arg1);
    }
};

/**
 * \brief Generic mock, which throws away the input arguments
 *
 * This doesn't allow for checking against given inputs,
 * but it's enough for simple EXPECT_CALL use cases
 *
 * TODO: We could actually write out the first couple of operator() calls
 * and then we have only one class again..
 */
template<typename TOutput, typename... TArgs>
class Mock_IProxyMethod : public IProxyMethod<TOutput, TArgs...>
{
public:
    using SMState = ara::com::e2e::SMState;

    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());

    MOCK_METHOD0_T(BracketOperator, TOutput());

    ara::core::Future<TOutput> operator()(const TArgs...) override
    {
        ara::core::Promise<TOutput> p;
        p.set_value(BracketOperator());
        return p.get_future();
    }
    MOCK_CONST_METHOD0(GetE2EStateMachineState, SMState());
};

/**
 * @brief Specialization for void inputs.
 * 
 * @tparam TOutput Output type can still be anything.
 */
template<typename TOutput>
class Mock_IProxyMethod<TOutput, void> : public IProxyMethod<TOutput, void>
{
public:
    using SMState = ara::com::e2e::SMState;

    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());

    MOCK_METHOD0_T(BracketOperator, TOutput());

    ara::core::Future<TOutput> operator()() override
    {
        ara::core::Promise<TOutput> p;
        p.set_value(BracketOperator());
        return p.get_future();
    }
    MOCK_CONST_METHOD0(GetE2EStateMachineState, SMState());
};

template<typename TOutput, typename TArg0>
class Mock_IProxyMethodArg1 : public IProxyMethod<TOutput, TArg0>
{
public:
    using SMState = ara::com::e2e::SMState;

    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_METHOD1_T(BracketOperator, TOutput(const TArg0));
    virtual ara::core::Future<TOutput> operator()(const TArg0 arg0) override
    {
        ara::core::Promise<TOutput> p;
        p.set_value(BracketOperator(arg0));
        return p.get_future();
    }
    MOCK_CONST_METHOD0(GetE2EStateMachineState, SMState());
};

template<typename TOutput, typename TArg0, typename TArg1>
class Mock_IProxyMethodArg2 : public IProxyMethod<TOutput, TArg0, TArg1>
{
public:
    using SMState = ara::com::e2e::SMState;

    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_METHOD2_T(BracketOperator, TOutput(const TArg0, const TArg1));
    virtual ara::core::Future<TOutput> operator()(const TArg0 arg0, const TArg1 arg1) override
    {
        ara::core::Promise<TOutput> p;
        p.set_value(BracketOperator(arg0, arg1));
        return p.get_future();
    }
    MOCK_CONST_METHOD0(GetE2EStateMachineState, SMState());
};

} // namespace testing
} // namespace com
} // namespace ara

#endif // ARA_COM_TESTING_MOCK_IPROXY_METHOD_HPP
