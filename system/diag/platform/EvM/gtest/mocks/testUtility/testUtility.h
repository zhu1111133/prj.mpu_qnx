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
template<typename Base, typename T>
inline bool is_type(T* t)
{
    return dynamic_cast<const Base *>(t) != nullptr;
}
// template<typename MockObj, typename MockAction, const char* MockFunc>
// class DiagMockCase
// {
// public:
//     DiagMockCase& SetMockOject(MockObj& obj)
//     {
//         obj_ = obj;
//         return *this;
//     }
//     DiagMockCase& SetMockAction(MockAction& action)
//     {
//         action_ = action;
//         return *this;
//     }

// private:
//     MockObj obj_;
//     MockAction action_;
// };
template<typename TestFunction, typename TestParam, typename ExceptAction>
class DiagUTCase
{
public:
    DiagUTCase& SetFunc(TestFunction& f)
    {
        func_ = f;
        return *this;
    }

    DiagUTCase& SetParam(TestParam& p)
    {
        param_ = p;
        return *this;
    }

    DiagUTCase& SetExpect(ExceptAction& expect)
    {
        except_ = expect;
        return *this;
    }

    void startTest()
    {
        if(is_type<std::tuple>(&param_))
        {
            except_(std::apply(func_, param_));
        }
        else
        {
            except_(func_(param_));
        }

    }
private:
    // DiagMockCase mock_;
    TestFunction func_;
    TestParam param_;
    ExceptAction except_;
};


// template<typename TestFunction, typename ExceptAction>
// class DiagUTCase
// {
// public:
//     DiagUTCase& SetFunc(TestFunction& f)
//     {
//         func_ = f;
//         return *this;
//     }

//     DiagUTCase& SetExpect(ExceptAction& expect)
//     {
//         except_ = expect;
//         return *this;
//     }

//     void startTest()
//     {
//         except_(func_());
//     }
// private:
//     // DiagMockCase mock_;
//     TestFunction func_;
//     ExceptAction except_;
// };

} // namespace gtest
} // namespace diag


#endif // _TEST_UTILITY_H_