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

/// @file		stil_rid01.cpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks

#include "stil_routine.hpp"

// Services
class sid02 : public StilService{

#pragma pack(push, 1)
    struct sid02_req_t{};
    struct sid02_res_t{};
#pragma pack(pop)

    void processing(const StilRequest* req, StilResponse* res) override{

        sid02_req_t reqParams;
        sid02_res_t resParams;
        buffer reqRawDataBuf;
        buffer resRawDataBuf;

        pr_slog2_info("Service 0x02 called with request parameter length: %d", req->params.len);

        // get request parameters
        if(getReqParams<sid02_req_t>(&reqParams, req, &reqRawDataBuf)){

            // process the request and prepare response parameters
            resRawDataBuf = reqRawDataBuf;

            // set response parameters
            if(!setResParams<sid02_res_t>(&resParams, res, &resRawDataBuf)) {
                res->setStatusCode(STIL_GLOBAL_ERROR_INVALID_LENGTH);
            } 
            pr_slog2_info("Service 0x02 executed with response parameter length: %d", res->params.len);
            res->setStatusCode(STIL_GLOBAL_OK);
        }
        else{
            pr_slog2_err("Service 0x02 request parsing error! Return with 0x%02X", STIL_GLOBAL_ERROR_INVALID_LENGTH);
            res->setStatusCode(STIL_GLOBAL_ERROR_INVALID_LENGTH);
        }  
    }
};

// The program's entry point
int main(int argc, char *argv[]) {

    StilRoutine newRoutine;
    newRoutine.id = 0x01;
    newRoutine.name = "Test routine";
    newRoutine.version = {1, 0, 0, "6789abcdef", ROUTINE_COMP_DATE, ROUTINE_COMP_TIME};
    newRoutine.variant = {"1BB1____", "J6B_"};
    sid02 service02;
    service02.id = 0x02;
    newRoutine.services.push_back(&service02);
    return newRoutine.run(argc, argv);
}
