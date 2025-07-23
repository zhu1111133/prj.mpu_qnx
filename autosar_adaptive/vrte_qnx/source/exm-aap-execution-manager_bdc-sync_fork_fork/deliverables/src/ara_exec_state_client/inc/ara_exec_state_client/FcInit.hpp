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
//
/// @file      FcInit.hpp
/// @brief     External initialization function used by ara::core for exm stateclient library
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#ifndef ARA_EXEC_STATE_CLIENT_FC_INIT_HPP
#define ARA_EXEC_STATE_CLIENT_FC_INIT_HPP

#include <ara/core/initialization.h>
#include <iostream>

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result);

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result);

#endif