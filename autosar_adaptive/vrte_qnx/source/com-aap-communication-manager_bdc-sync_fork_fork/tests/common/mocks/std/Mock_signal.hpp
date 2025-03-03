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
#ifndef MOCK_SIGNAL_HPP
#define MOCK_SIGNAL_HPP

#include "gmock/gmock.h"

inline namespace mock
{
extern "C" using _signal_handler_ = void(int);

class Mock_signal
{
public:
    MOCK_METHOD2(signal, _signal_handler_*(int, _signal_handler_*));
};

} // namespace mock

#endif // MOCK_SIGNAL_HPP
