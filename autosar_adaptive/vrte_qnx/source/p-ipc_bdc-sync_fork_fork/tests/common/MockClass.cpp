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

#include "MockClass.hpp"

size_t MockClass::ConstructorCnt;
size_t MockClass::CopyConstructorCnt;
size_t MockClass::MoveConstructorCnt;
size_t MockClass::DestructorCnt;

bool MockClass::throwExceptionConstructorFlag;
bool MockClass::throwExceptionCopyConstructorFlag;
bool MockClass::throwExceptionMoveConstructorFlag;
bool MockClass::throwExceptionCopyAssignmentFlag;
bool MockClass::throwExceptionMoveAssignmentFlag;
