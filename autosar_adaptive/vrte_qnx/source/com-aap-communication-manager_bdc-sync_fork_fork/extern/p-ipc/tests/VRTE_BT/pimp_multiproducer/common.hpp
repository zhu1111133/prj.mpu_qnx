//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "SharedBarrier.hpp"

SharedBarrier ConnectBarrier{"connect_barrier_4_procs", 4};
SharedBarrier StartTestBarrier{"start_barrier_4_procs", 4};

static constexpr uint32_t nrOfSendValues = 1000000;
