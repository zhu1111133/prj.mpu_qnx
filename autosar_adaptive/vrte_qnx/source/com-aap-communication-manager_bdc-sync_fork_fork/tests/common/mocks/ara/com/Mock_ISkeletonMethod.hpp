//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_ISkeletonMethod.hpp
/// @brief     Declaration/Definition of Mock_ISkeletonMethod
/// @author    huy7si
//=============================================================================

#ifndef ARA_COM_TESTING_MOCK_ISKELETON_METHOD_HPP
#define ARA_COM_TESTING_MOCK_ISKELETON_METHOD_HPP

#include "ara/com/ISkeletonMethod.hpp"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace testing
{
using ::testing::_;

///@brief Mock declaration/definition for IProxyMethod interface
/// Creating mocks for the ISkeletonMethod comes with one restriction from gmock side.
///     - gmock does not support variadic templates in such a way, that only one mock can handle a flexible number of
///     argument types.
///         -> For each fix number of argument types one dedicated mock has to be provided.
///

/**
 * \brief Generic mock, which throws away the input arguments
 *
 * This doesn't allow for checking against given inputs,
 * but it's enough for simple EXPECT_CALL use cases
 *
 * TODO: We could actually write out the first couple of RegisterProcessingFunction() calls
 * and then we have only one class again..
 */
template<typename... TArgs>
class Mock_ISkeletonMethodFireForget : public ISkeletonMethodFireForget<TArgs...>
{
public:
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_METHOD0_T(Offer, ara::core::Result<void>());
    MOCK_METHOD0_T(StopOffer, void());

    /** \brief Function to forward the public call to an internal mocked function */
    MOCK_METHOD0_T(_RegisterProcessingFunction, void());

    void RegisterProcessingFunction(std::function<void(const TArgs...)>&& f_func) override
    {
        static_cast<void>(f_func);
        _RegisterProcessingFunction();
    }
};

template<typename TArg0>
class Mock_ISkeletonMethodFireForgetArg1 : public ISkeletonMethodFireForget<TArg0>
{
public:
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_METHOD0_T(Offer, ara::core::Result<void>());
    MOCK_METHOD0_T(StopOffer, void());
    MOCK_METHOD1_T(RegisterProcessingFunction, void(std::function<void(const TArg0)>&& f_func));
};

template<typename TArg0, typename TArg1>
class Mock_ISkeletonMethodFireForgetArg2 : public ISkeletonMethodFireForget<TArg0, TArg1>
{
public:
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_METHOD0_T(Offer, ara::core::Result<void>());
    MOCK_METHOD0_T(StopOffer, void());
    MOCK_METHOD1_T(RegisterProcessingFunction, void(std::function<void(const TArg0, const TArg1)>&& f_func));
};

/**
 * \brief Generic mock, which throws away the input arguments
 *
 * This doesn't allow for checking against given inputs,
 * but it's enough for simple EXPECT_CALL use cases
 *
 * TODO: We could actually write out the first couple of RegisterProcessingFunction() calls
 * and then we have only one class again..
 */
template<typename MethodOutput_T, typename... TArgs>
class Mock_ISkeletonMethod : public ISkeletonMethod<MethodOutput_T, TArgs...>
{
public:
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_METHOD0_T(Offer, ara::core::Result<void>());
    MOCK_METHOD0_T(StopOffer, void());
    MOCK_METHOD0_T(RegisterProcessingFunction, void());

    void RegisterProcessingFunction(std::function<ara::core::Future<MethodOutput_T>(const TArgs...)>&& f_func) override
    {
        function = std::move(f_func);
        RegisterProcessingFunction();
    }

    // Keep the processing function inside of the mock, so it can be checked for further tests.
    std::function<ara::core::Future<MethodOutput_T>(const TArgs...)> function;
};

template<typename MethodOutput_T, typename TArg0>
class Mock_ISkeletonMethodArg1 : public ISkeletonMethod<MethodOutput_T, TArg0>
{
public:
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_METHOD0_T(Offer, ara::core::Result<void>());
    MOCK_METHOD0_T(StopOffer, void());
    MOCK_METHOD1_T(RegisterProcessingFunction,
                   void(std::function<ara::core::Future<MethodOutput_T>(const TArg0)>&& f_func));
};

template<typename MethodOutput_T, typename TArg0, typename TArg1>
class Mock_ISkeletonMethodArg2 : public ISkeletonMethod<MethodOutput_T, TArg0, TArg1>
{
public:
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_METHOD0_T(Offer, ara::core::Result<void>());
    MOCK_METHOD0_T(StopOffer, void());
    MOCK_METHOD1_T(RegisterProcessingFunction,
                   void(std::function<ara::core::Future<MethodOutput_T>(const TArg0, const TArg1)>&& f_func));
};

} // namespace testing
} // namespace com
} // namespace ara

#endif // ARA_COM_TESTING_MOCK_ISKELETON_METHOD_HPP
