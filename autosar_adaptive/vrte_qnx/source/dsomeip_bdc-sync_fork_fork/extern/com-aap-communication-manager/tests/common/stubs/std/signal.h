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
#ifndef STUB_SIGNAL_H
#define STUB_SIGNAL_H

#include "mocks/std/Mock_signal.hpp"

#include <csignal>

inline namespace stub
{
std::unique_ptr<Mock_signal> Mock_Signal_ptr;

inline _signal_handler_* Stub_signal(int sig, _signal_handler_* func)
{
    return Mock_Signal_ptr->signal(sig, func);
}
} // namespace stub
#endif // STUB_SIGNAL_H
