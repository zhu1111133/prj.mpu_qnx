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


#pragma pack(push, 1)
    struct sid01_req_t{
        uint32_t dataLen;
        uint8_t data[1];
    };

    struct sid01_res_t{
        uint32_t dataLen;
        uint8_t data[1];
    };
#pragma pack(pop)



// Services
class sid01 : public StilService{

    void processing(const StilRequest* req, StilResponse* res) override{

        pr_slog2_info("Service 0x01 called with request parameter length: %d", req->params.len);

        sid01_req_t reqParams;
        sid01_res_t resParams;
        
        if(getReqParams<sid01_req_t>(&reqParams, req)){
            // process the request and prepare response parameters
            resParams.dataLen = reqParams.dataLen;
            resParams.data[0] = reqParams.data[0];
            // additional data
            uint8_t extData[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
            buffer extDataBuf = {extData, sizeof(extData)};
            if(!setResParams<sid01_res_t>(&resParams, res, &extDataBuf)) {
                res->set_status_code(STIL_GLOBAL_ERROR_INVALID_LENGTH);   
            } 
        }
        else{
            res->set_status_code(STIL_GLOBAL_ERROR_INVALID_LENGTH);
        }
        
        pr_slog2_info("Service 0x01 executed with response parameter length: %d", res->params.len);
        res->set_status_code(STIL_GLOBAL_OK);
    }
};



// The program's entry point
int main(int argc, char *argv[]) {

    StilRoutine newRoutine;
    
    newRoutine.name = "new_routine";
    newRoutine.id = 0x01;
    newRoutine.version.major = 1;
    newRoutine.version.minor = 0;
    newRoutine.version.patch = 0;
    newRoutine.version.commit_id = "abc123def";

    sid01 service01;
    service01.id = 0x01;
    service01.description = "temp";

    newRoutine.services.push_back(&service01); // Adding another service
    //newRoutine.services.push_back({0x03, "Shared Memory Service", sid0x03}); // Adding another service

    return newRoutine.run(argc, argv);
}
