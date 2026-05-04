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

/// @file		stil_routine.hpp
/// @brief		STIL routine
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks

#ifndef STIL_ROUTINE_HPP
#define STIL_ROUTINE_HPP

#include "stil_global.hpp"
#include "stil_global_errors.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cerrno> // For ETIMEDOUT, EOK
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>

#define DEFAULT_ROUTINE_TIMEOUT_MS  5000
#define DEFAULT_ROUTINE_ID          0x01
#define DEFAULT_ROUTINE_NAME        "routine_name"
#define DEFAULT_ROUTINE_VER_MAJOR   0x00
#define DEFAULT_ROUTINE_VER_MINOR   0x00
#define DEFAULT_ROUTINE_VER_PATCH   0x00
#define DEFAULT_ROUTINE_COMMIT_ID   "0123456789"
#define DEFAULT_ROUTINE_VAR_HW      "xBBy____"
#define DEFAULT_ROUTINE_VAR_SOC     "J6B_"
#define ROUTINE_COMP_DATE           __DATE__
#define ROUTINE_COMP_TIME           __TIME__

#define DEFAULT_REQ_FILENAME        "stil_req"
#define DEFAULT_RES_FILENAME        "stil_res"

class StilRequest {
public:
    StilRequest();
    void init(uint8_t* buffer, uint32_t buffer_len = DEFAULT_SHM_BUFFER_SIZE); 
    uint8_t     serviceId;
    buffer      params;
private:
    uint8_t*    rawData;
    uint32_t    rawDataLen;
};

class StilResponse {
public:
    StilResponse();
    void init(uint8_t* buffer, uint32_t buffer_len = DEFAULT_SHM_BUFFER_SIZE);    
    void setStatusCode(StilGlobalErrors code);
    void appendParams(buffer newParams);
    StilGlobalErrors statusCode;
    buffer      params;
private:
    uint8_t*    rawData;
    uint32_t    rawDataLen;
    uint32_t    rawDataMaxLen;
};

// Service object
class StilService {
public:
    StilService();
    uint8_t id;   
    std::string description;
    StilGlobalErrors statusCode;
    virtual void processing(const StilRequest* req, StilResponse* res);

    // Sidxx req/res structs implementation
#pragma pack(push, 1)
    struct sidxx_req_t{};
    struct sidxx_res_t{};
#pragma pack(pop)

    // template functions
    template <typename reqType>
    bool getReqParams(reqType* reqParams, const StilRequest* req, buffer* rawData = nullptr) {
        
        if(req == nullptr) {
            pr_slog2_err("Request is null!");
            return false;
        }

        if(req->params.len < (std::is_empty_v<reqType> ? 0 : sizeof(reqType))){
            pr_slog2_err("Invalid request parameters length!");
            return false;
        }

        // Get parameters if request struct not empty
        if(!std::is_empty_v<reqType>)
        {
            // Ensure that reqParams is a standard layout type for safe use with memcpy
            static_assert(std::is_standard_layout<reqType>::value, "ReqParams must be a standard layout type to work correctly.");
            // Copy the fixed-size parameters from the request buffer to the reqParams structure
            memcpy(reqParams, req->params.data, sizeof(reqType));
        }
        
        // Get remained data if any
        if(rawData != nullptr) {
            rawData->data = req->params.data + (std::is_empty_v<reqType> ? 0 : sizeof(reqType));
            rawData->len = req->params.len - (std::is_empty_v<reqType> ? 0 : sizeof(reqType));
        }
        return true;
    }

    template <typename resType>
    bool setResParams(resType* resParams, StilResponse* res, buffer* rawData = nullptr) {

        if(res == nullptr) {
            pr_slog2_err("Response is null!");
            return false;
        }

        // Set parameters if response struct not empty
        if(!std::is_empty_v<resType>)
        {
            // Ensure that resParams is a standard layout type for safe use with memcpy
            static_assert(std::is_standard_layout<resType>::value, "ResParams must be a standard layout type for memcpy to work correctly.");
            // Copy the fixed-size parameters from the resParams structure to the response buffer
            res->appendParams({(uint8_t*)resParams, sizeof(resType)});
        }
        
        // Set remained data if any
        if(rawData != nullptr) {
            res->appendParams({rawData->data, rawData->len}); // update response length to include extended data
        }
        return true;
    }
};              

// StilRoutine class
class StilRoutine {
public:
    struct thread_args {
        StilService* servicePtr;
        StilRequest* request;
        StilResponse* response;
    };

    StilRoutine();
    int run(int argc, char* argv[]);
    std::vector<StilService*> services;

    // Parameters
    std::string name = DEFAULT_ROUTINE_NAME;
    uint8_t id = DEFAULT_ROUTINE_ID;
    version_info version = {DEFAULT_ROUTINE_VER_MAJOR, DEFAULT_ROUTINE_VER_MINOR, DEFAULT_ROUTINE_VER_PATCH, DEFAULT_ROUTINE_COMMIT_ID, ROUTINE_COMP_DATE};
    variant_info variant = {DEFAULT_ROUTINE_VAR_HW, DEFAULT_ROUTINE_VAR_SOC};
    uint32_t timeout_ms = DEFAULT_ROUTINE_TIMEOUT_MS;

private:
    // Base methods
    void printUsage();
    void printVersionInfo();
    bool parseOptions(int32_t argc, char *argv[]);
    void versionInfoService(StilResponse* res);
    bool readReq2Buff(uint8_t* buff);
    bool writeBuff2Res(uint8_t* buff);
    // Static callback methods
    static void signalHandler(int signum);
    static void* serviceWrapper(void* arg);

    // Variables
    StilRequest request;
    StilResponse response;
    const char* req_file_name = DEFAULT_REQ_FILENAME;
    const char* res_file_name = DEFAULT_RES_FILENAME;
    uint8_t service_id;
    
    char dir_service_id = 0x00;
    uint8_t* dir_service_req_pars = nullptr;
    uint8_t dir_service_res_pars[128];

    static volatile bool keep_running;
    static StilRoutine* routine_instance;
};

#endif // STIL_ROUTINE_HPP