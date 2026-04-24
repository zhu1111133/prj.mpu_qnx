/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file		stil_rid02.cpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks

#include "stil_rid02.hpp"

// The program's entry point
int main(int argc, char *argv[]) {

    StilRoutine newRoutine;
    newRoutine.id = ROUTINE_ID;
    newRoutine.name = ROUTINE_NAME;
    newRoutine.version = {ROUTINE_VER_MAJOR, ROUTINE_VER_MINOR, ROUTINE_VER_PATCH, ROUTINE_COMMIT_ID, ROUTINE_COMP_DATE, ROUTINE_COMP_TIME};
    newRoutine.variant = {ROUTINE_VAR_HW, ROUTINE_VAR_SOC};
    newRoutine.timeout_ms = ROUTINE_TIMEOUT_MS;

    sid02 service02;
    service02.id = 0x02;
    newRoutine.services.push_back(&service02);
    return newRoutine.run(argc, argv);
};
