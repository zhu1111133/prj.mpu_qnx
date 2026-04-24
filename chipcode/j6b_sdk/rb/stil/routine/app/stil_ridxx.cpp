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

/// @file		stil_ridxx.cpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks


#include "stil_routine.hpp"

#define ROUTINE_ID          0x00
#define ROUTINE_NAME        "Routine"
#define ROUTINE_VER_MAJOR   0x01
#define ROUTINE_VER_MINOR   0x00
#define ROUTINE_VER_PATCH   0x00
#define ROUTINE_COMMIT_ID   "0123456789"
#define ROUTINE_VAR_HW      "xBBy____"
#define ROUTINE_VAR_SOC     "J6B_"

// Services
class sidxx : public StilService{

#pragma pack(push, 1)
    struct sidxx_req_t{};
    struct sidxx_res_t{};
#pragma pack(pop)

    void processing(const StilRequest* req, StilResponse* res) override{

        sidxx_req_t reqParams;
        sidxx_res_t resParams;
        buffer reqRawDataBuf;
        buffer resRawDataBuf;

        pr_slog2_info("Service 0xXX called with request parameter length: %d", req->params.len);

        // get request parameters
        if(getReqParams<sidxx_req_t>(&reqParams, req, &reqRawDataBuf)){

            // process the request and prepare response parameters
            resRawDataBuf = reqRawDataBuf;

            // set response parameters
            if(!setResParams<sidxx_res_t>(&resParams, res, &resRawDataBuf)) {
                res->setStatusCode(STIL_GLOBAL_ERROR_INVALID_LENGTH);
            } 
            pr_slog2_info("Service 0xXX executed with response parameter length: %d", res->params.len);
            res->setStatusCode(STIL_GLOBAL_OK);
        }
        else{
            pr_slog2_err("Service 0xXX request parsing error! Return with 0x%02X", STIL_GLOBAL_ERROR_INVALID_LENGTH);
            res->setStatusCode(STIL_GLOBAL_ERROR_INVALID_LENGTH);
        }  
    }
};


// The program's entry point
int main(int argc, char *argv[]) {

    StilRoutine newRoutine;
    newRoutine.id = ROUTINE_ID;
    newRoutine.name = ROUTINE_NAME;
    newRoutine.version = {ROUTINE_VER_MAJOR, ROUTINE_VER_MINOR, ROUTINE_VER_PATCH, ROUTINE_COMMIT_ID, ROUTINE_COMP_DATE, ROUTINE_COMP_TIME};
    newRoutine.variant = {ROUTINE_VAR_HW, ROUTINE_VAR_SOC};
    
    sidxx serviceXX;
    serviceXX.id = 0x02;
    newRoutine.services.push_back(&serviceXX);
    return newRoutine.run(argc, argv);
};
