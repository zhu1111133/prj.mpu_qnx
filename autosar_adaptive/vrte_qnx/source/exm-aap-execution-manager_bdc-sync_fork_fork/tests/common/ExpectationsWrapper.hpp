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
/// @file      ExpectationsWrapper.hpp
/// @brief     Declaration/Definition of wrapper class for Expectations
/// @author    baetz
///            Pankaj
//====================================================================================
#ifndef EXPECTATIONSWRAPPER_HPP_
#define EXPECTATIONSWRAPPER_HPP_

#include "utils/Expectations.hpp"

///
/// @brief Class provides wrapper for SignalOneCall function of utils::Expectations class.
///

namespace exm
{
namespace testing
{

class ExpectationsWrapper
{
public:
    void SignalOneCall()
    {
        e.SignalOneCall();
    }

    void StartWaiting()
    {
        e.StartWaiting(10000000, nullptr);
    }

    void StartWaiting(uint32_t t)
    {
        e.StartWaiting(t, nullptr);
    }

    void IncrementExpectationsBy(int32_t x)
    {
        e.IncrementExpectationsBy(x);
    }

    utils::Expectations e;
};
} // namespace testing
} // namespace exm
#endif
