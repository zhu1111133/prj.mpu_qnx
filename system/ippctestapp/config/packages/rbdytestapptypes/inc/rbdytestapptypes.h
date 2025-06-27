//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//===============================================================================
/// @swcomponent
/// @file  rbdytestapptypes.h
/// @brief header file
/// @brief
//==================================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author
//==================================================================================

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#ifndef RBDYTESTAPP_TYPES_H_
#define RBDYTESTAPP_TYPES_H_

#include <stdint.h>

#define RBDYMACSECIPC_REQUEST_BUFFER_CFG 100
// #define RBDYMACSECIPC_RESPONSE_BUFFER_CFG 200

//Request buffer
typedef struct
{
uint8_t testappBuffer_ast[RBDYMACSECIPC_REQUEST_BUFFER_CFG];
} rbdytestapp_buffer_tst;

// //Response Buffer
// typedef struct
// {
// uint8_t macsecIpcRespBuffer_ast[RBDYMACSECIPC_RESPONSE_BUFFER_CFG];
// } rbDyMacsecIpc_RespBuffer_tst;


#endif // RBDYTESTAPP_TYPES_H_
