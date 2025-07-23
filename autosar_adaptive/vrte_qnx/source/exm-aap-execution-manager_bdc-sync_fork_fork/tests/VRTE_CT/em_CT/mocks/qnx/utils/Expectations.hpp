//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Expectations.hpp
/// @brief     Mock of Expectations
/// @author    Denisa Tichindelean
//====================================================================================
#ifndef EXPECTATIONS_HPP_INCLUDED
#define EXPECTATIONS_HPP_INCLUDED

#include "gmock/gmock.h"
#include "gmock/gmock-function-mocker.h"

#include "log/Debug.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/Mutex.hpp"
#include "utils/Time.hpp"

namespace exm
{
namespace utils
{

class ICondition
{
public:
    virtual ~ICondition() = default;
    virtual bool Fullfilled(int32_t count) = 0;
};

class Expectations;
extern std::unique_ptr<Expectations> g_mockExpectations;

class Expectations : public Mutex, public ICondition
{
public:
    Expectations() : Mutex(), ICondition(){};
    ~Expectations(){};
    Expectations(const Expectations&) = delete;
    Expectations& operator=(const Expectations&) = delete;

    MOCK_METHOD(StdReturnType, SignalOneCallMock, (), ());
    MOCK_METHOD(StdReturnType, BroadcastOneCallMock, (), ());
    MOCK_METHOD(StdReturnType, StartWaitingMock, (const uint32_t, ICondition* const), ());
    MOCK_METHOD(StdReturnType, StartWaitingMock, (const Time&, ICondition* const), ());
    MOCK_METHOD(StdReturnType, IncrementExpectationsByMock, (const int16_t), ());
    MOCK_METHOD(bool, FullfilledMock, (int32_t count), ());

    bool Fullfilled(int32_t count) override
    {
        return g_mockExpectations->FullfilledMock(count);
    }

    StdReturnType SignalOneCall()
    {
        return g_mockExpectations->SignalOneCallMock();
    }

    StdReturnType BroadcastOneCall()
    {
        return g_mockExpectations->BroadcastOneCallMock();
    }

    StdReturnType StartWaiting(const uint32_t ms_relative_timeout, ICondition* const condition)
    {
        return g_mockExpectations->StartWaitingMock(ms_relative_timeout, condition);
    }

    StdReturnType StartWaiting(const Time& AbsTimeout, ICondition* const condition)
    {
        return g_mockExpectations->StartWaitingMock(AbsTimeout, condition);
    }

    StdReturnType IncrementExpectationsBy(const int16_t amount)
    {
        return g_mockExpectations->IncrementExpectationsByMock(amount);
    }
};

} // namespace utils
} // namespace exm

#endif // EXPECTATIONS_HPP_INCLUDED
