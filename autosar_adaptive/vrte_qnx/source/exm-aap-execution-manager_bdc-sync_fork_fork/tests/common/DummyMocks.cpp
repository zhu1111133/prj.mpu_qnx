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
/// @file      DummyMocks.cpp
/// @brief     Dummy Mocks for checking successful definition of public mocks
/// @author    Christian Granzin
//====================================================================================

// COMMON MOCKS
#include "mocks/Mock_IExecutionClientExt.hpp"

namespace exm
{
namespace testing
{

bosch::vrte::exm::Mock_IExecutionClientExt
        Dummy_Mock_IExecutionClientExt; // HINT: Wrong namespace, but changing this now would make other builds fail again

} // namespace testing
} // namespace exm
