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
/// @file      Mock_ProcessStateNotifier.hpp
/// @brief     Mock for the ProcessStateNotifier class
/// @author    Arnaud Riess
//====================================================================================

#ifndef _MOCK_PSN_HPP_INCLUDED
#define _MOCK_PSN_HPP_INCLUDED

#include "ProcessStateNotifier.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_ProcessStateNotifier : public exm::psn::ProcessStateNotifier
{
public:
    MOCK_METHOD0(Init, ara::core::Result<void>());

    MOCK_METHOD1(QueuePosixProcess, ara::core::Result<void>(const exm::psc::PosixProcess& f_posixProcess));

    ara::core::Result<void> Init_real()
    {
        return psn.Init();
    }

    ara::core::Result<void> QueuePosixProcess_real(const exm::psc::PosixProcess& f_posixProcess)
    {
        return psn.QueuePosixProcess(f_posixProcess);
    }

private:
    exm::psn::ProcessStateNotifier psn;
};
} // namespace testing
} // namespace exm
#endif