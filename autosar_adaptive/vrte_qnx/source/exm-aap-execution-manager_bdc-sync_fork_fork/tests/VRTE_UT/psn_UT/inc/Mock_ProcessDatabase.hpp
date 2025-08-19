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
/// @file      Mock_ProcessDatabase.hpp
/// @brief     Mock for ProcessDatabase class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#ifndef _MOCK_PROCESS_DATABASE_H_INCLUDED
#define _MOCK_PROCESS_DATABASE_H_INCLUDED

#include "exm/psc/common.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_ProcessDatabase : public exm::psc::ProcessDatabase
{
public:
    MOCK_METHOD(bool, setProc, (uint32_t, exm::psc::ARPathStruct& ));

    MOCK_METHOD(bool, setState, (uint32_t, exm::psc::ARPathStruct& ));

};
} // namespace testing
} // namespace exm
#endif