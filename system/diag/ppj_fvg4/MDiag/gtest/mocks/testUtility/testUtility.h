#ifndef _TEST_UTILITY_H_
#define _TEST_UTILITY_H_

#include <cstdint>
#include <functional>
#include <iostream>
#include <tuple>
#include "gmock/gmock.h"

namespace diag{

namespace gtest
{
template<typename>
struct  is_tuple_impl : std::false_type{};

template<typename ...T>
struct is_tuple_impl<std::tuple<T...>> : std::true_type{};

template<typename T>
bool is_tuple(T t)
{
    if constexpr (is_tuple_impl<T>::value)
    {
        return true;
    }

    return false;
}


template<typename TestFunction, typename TestParam, typename ExceptAction, typename ExceptResult>
class DiagUTCase
{
public:
    DiagUTCase& SetFunc(TestFunction f)
    {
        func_ = f;
        return *this;
    }

    DiagUTCase& SetParam(TestParam p)
    {
        param_ = p;
        return *this;
    }

    DiagUTCase& SetExpect(ExceptAction expect)
    {
        except_ = expect;
        return *this;
    }

    DiagUTCase& SetExpectResult(ExceptResult result)
    {
        result_ = result;
        return *this;
    }

    // template <typename U>
    // struct is_tuple : std::false_type {};
    // template <typename ...Types>
    // struct is_tuple<std::tuple<Types...>> : std::true_type {};

    // template <typename F, typename ...TArgs>
    // using CallableReturnsVoid = std::enable_if_t<std::is_void<std::result_of_t<std::decay_t<F>(TArgs...)>>::value>;


    // template <typename TestF, typename TestP, typename ExceptF, typename ExceptR, typename = std::enable_if_t<is_tuple<TestP>>>
    // void startTest(TestF tf, TestP tp, ExceptF ef, ExceptR er)
    // {
    //     ef(er, std::apply(tf, tp));
    // }

    // template <typename TestF, typename TestP, typename ExceptF, typename = CallableReturnsVoid<F>>
    // void startTest(TestF tf, TestP tp, ExceptF ef)
    // {
    //     except_(result_, func_(param_));
    // }

    void startTest()
    {
        except_(result_, std::apply(func_, param_));
    }

    void startTestReturnVoid()
    {
        except_(std::apply(func_, param_));
    }
private:
    // DiagMockCase mock_;
    TestFunction func_;
    TestParam param_;
    ExceptAction except_;
    ExceptResult result_;
};

template<typename TestFunction, typename TestParam, typename ExceptAction>
class DiagUTCase<TestFunction, TestParam, ExceptAction, void>
{
public:
    DiagUTCase& SetFunc(TestFunction f)
    {
        func_ = f;
        return *this;
    }

    DiagUTCase& SetParam(TestParam p)
    {
        param_ = p;
        return *this;
    }

    DiagUTCase& SetExpect(ExceptAction expect)
    {
        except_ = expect;
        return *this;
    }

    // DiagUTCase& SetExpectResult(ExceptResult result)
    // {
    //     result_ = result;
    //     return *this;
    // }

    // template <typename U>
    // struct is_tuple : std::false_type {};
    // template <typename ...Types>
    // struct is_tuple<std::tuple<Types...>> : std::true_type {};

    // template <typename F, typename ...TArgs>
    // using CallableReturnsVoid = std::enable_if_t<std::is_void<std::result_of_t<std::decay_t<F>(TArgs...)>>::value>;


    // template <typename TestF, typename TestP, typename ExceptF, typename ExceptR, typename = std::enable_if_t<is_tuple<TestP>>>
    // void startTest(TestF tf, TestP tp, ExceptF ef, ExceptR er)
    // {
    //     ef(er, std::apply(tf, tp));
    // }

    // template <typename TestF, typename TestP, typename ExceptF, typename = CallableReturnsVoid<F>>
    // void startTest(TestF tf, TestP tp, ExceptF ef)
    // {
    //     except_(result_, func_(param_));
    // }

    // void startTest()
    // {
    //     except_(result_, std::apply(func_, param_));
    // }

    void startTest()
    {
        except_(std::apply(func_, param_));
    }
private:
    // DiagMockCase mock_;
    TestFunction func_;
    TestParam param_;
    ExceptAction except_;
};

} // namespace gtest
} // namespace diag


#endif // _TEST_UTILITY_H_