/// @copyright (C) 2024 Robert Bosch GmbH.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or
/// design.
/// @file

#include <stdio.h>
#include <stdint.h>

#include "rbdytestapptypes.h"

int main(int argc, char** argv)
{
    (void)argc;
    (void)argv;

    rbDyMacsecIpc_ReqBuffer_tst  container1_ast = {0};

    container1_ast.macsecIpcReqBuffer_ast[0] = 5U;
    container1_ast.macsecIpcReqBuffer_ast[1] = 10U;

    printf("container_ast.macsecIpcReqBuffer_ast[0]: %d, container_ast.macsecIpcReqBuffer_ast[1]:%d \n",container1_ast.macsecIpcReqBuffer_ast[0], container1_ast.macsecIpcReqBuffer_ast[1]);

    rbDyMacsecIpc_RespBuffer_tst container2_ast = {0};

    container2_ast.macsecIpcRespBuffer_ast[0] = 15U;
    container2_ast.macsecIpcRespBuffer_ast[1] = 20U;

    printf("container_ast.macsecIpcRespBuffer_ast[0]: %d, container_ast.macsecIpcRespBuffer_ast[1]:%d \n",container2_ast.macsecIpcRespBuffer_ast[0], container2_ast.macsecIpcRespBuffer_ast[1]);
    return 0;
}
