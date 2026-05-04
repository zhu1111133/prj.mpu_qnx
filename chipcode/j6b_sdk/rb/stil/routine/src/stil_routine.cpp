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

/// @file		stil_rouitne.cpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp

#include "stil_routine.hpp"

StilRequest::StilRequest() {}

void StilRequest::init(uint8_t* buffer, uint32_t buffer_len) {    
    if(buffer != nullptr) {
        rawData = buffer;
        rawDataLen = *((uint32_t*)buffer); // first 4 bytes is length (memory aligned)
        if(rawDataLen >= 1) {
            serviceId = rawData[sizeof(uint32_t)];       
            params.len = rawDataLen - 1;
            if(params.len > 0) {
                params.data = rawData + sizeof(uint32_t) + sizeof(uint8_t);
            } else {
                params.data = nullptr;
            }   
        }
        else {
            pr_slog2_err("Invalid request buffer! Buffer length is too small.");
        }
    }
    else {
        pr_slog2_err("Invalid request buffer! Buffer is null.");
    }
}

StilResponse::StilResponse() {}

void StilResponse::init(uint8_t* buffer, uint32_t buffer_len) {
    if(buffer != nullptr && buffer_len >= sizeof(uint32_t) + sizeof(StilGlobalErrors)) {
        rawData = buffer;
        rawDataLen = 1; // reserve 1 byte for status code, the actual response data will be appended after the status code
        rawDataMaxLen = buffer_len;
        params.len = 0;
        params.data = rawData + sizeof(uint32_t);
    }
    else{
        pr_slog2_err("Invalid response buffer! Buffer is null or too small to initialize.");
    }
}

void StilResponse::setStatusCode(StilGlobalErrors statusCode){
    if(rawData != nullptr && rawDataMaxLen >= rawDataLen) {
        rawData[sizeof(uint32_t)] = (uint8_t)statusCode;    // set status code in the response buffer after the length field
        memcpy(rawData, &rawDataLen, sizeof(uint32_t));    // update the length in the first 4 bytes of the response buffer
    }
    else{
        pr_slog2_err("Invalid response buffer! Buffer is null or too small to set status code.");
    }
}

void StilResponse::appendParams(buffer newParams) {
    if(rawData != nullptr && rawDataMaxLen >= rawDataLen + newParams.len) {
        memcpy((rawData + (sizeof(uint32_t) + rawDataLen)), newParams.data, newParams.len); // copy the new parameters to the response buffer after the existing data
        rawDataLen += newParams.len;   // increase response length by the length of the added parameters
        params.len += newParams.len;
        memcpy(rawData, &rawDataLen, sizeof(uint32_t));    // update the length in the first 4 bytes of the response buffer
    }
    else{
        pr_slog2_err("Invalid response buffer! Buffer is null or too small to set params.");
    }
}

StilService::StilService() {}

// Sidxx implementation
void StilService::processing(const StilRequest* req, StilResponse* res) {

    sidxx_req_t reqParams;
    sidxx_res_t resParams;
    buffer reqRawDataBuf = {nullptr, 0};
    buffer resRawDataBuf = {nullptr, 0};

    pr_slog2_info("Service xx called with request parameter length: %d", req->params.len);

    // get request parameters
    if(getReqParams<sidxx_req_t>(&reqParams, req, &reqRawDataBuf)){

        // process the request and prepare response parameters
        resRawDataBuf = reqRawDataBuf;

        // set response parameters
        if(!setResParams<sidxx_res_t>(&resParams, res, &resRawDataBuf)) {
            pr_slog2_err("Service xx response preparation error! Return with 0x%02X.", STIL_GLOBAL_ERROR_INVALID_LENGTH);
            res->setStatusCode(STIL_GLOBAL_ERROR_INVALID_LENGTH);
        } 
        pr_slog2_info("Service xx executed with response parameter length: %d, Return with 0x%02X.", res->params.len, STIL_GLOBAL_OK);
        res->setStatusCode(STIL_GLOBAL_OK);
    }
    else{
        pr_slog2_err("Service xx request parsing error! Return with 0x%02X.", STIL_GLOBAL_ERROR_INVALID_LENGTH);
        res->setStatusCode(STIL_GLOBAL_ERROR_INVALID_LENGTH);
    }  
}

// Static variables init
volatile bool StilRoutine::keep_running = true;
StilRoutine* StilRoutine::routine_instance = nullptr;

// Constructor
StilRoutine::StilRoutine() {
    
    // Set the global instance pointer
    routine_instance = this; 
}

// Static signal handler
void StilRoutine::signalHandler(int signum) {
    std::cout << "Interrupt signal (" << signum << ") arrived. Shutting down..." << std::endl;
    keep_running = false;
}

// Helper functions implementation
void StilRoutine::printUsage() {
    pr_info("usage: %s [-R/-r/-L/-l/-s/-v/-h]\n", name.c_str());
    pr_info("\t-R\trequest bin file name (default: %s)\n", req_file_name);
    pr_info("\t-r\tresponse bin file name (default: %s)\n, ", res_file_name);
    pr_info("\t-s\trun service directly with parameters\n");
    pr_info("\t-v\tversion info\n");
    pr_info("\t-h\tthis help\n");
}

void StilRoutine::printVersionInfo() {
    pr_info("id:\t\t0x%02x\n", id);
    pr_info("version:\t\t%02d.%02d.%02d\n", version.major, version.minor, version.patch);
    pr_info("commit id:\t%s\n", version.commitId.c_str());
    pr_info("build date:\t%s\n", version.compDate.c_str());
}

bool StilRoutine::parseOptions(int32_t argc, char *argv[]) {
    
    int32_t cmd_ret;

    const char short_options[] =
		"R:"    // request buffer name
        "r:"    // response buffer name
        "s:"    // run service
        "v"     // version info
		"h";    // help
    
    while ((cmd_ret = getopt(argc, argv, short_options)) != -1) {
        switch (cmd_ret) {
            case 'R':
                if (sizeof(optarg) < 2 || optarg[0] == '#') {
                    pr_info("missing or invalid request file name! (%s)\n", optarg);	
                    return false;
                }
                req_file_name = optarg;
                break;

            case 'r':
                if (sizeof(optarg) < 2 || optarg[0] == '#') {
                    pr_info("missing or invalid response file name! (%s)\n", optarg);	
                    return false;
                }
                res_file_name = optarg;
                break;

            case 's':
                if (sizeof(optarg) < 2 || optarg[0] == '#') {
                    pr_info("missing or invalid direct service request! (%s)\n", optarg);	
                    return false;
                }
                dir_service_id = std::stoul(&optarg[8]);
                dir_service_req_pars = (uint8_t*)&optarg[10];
                break;

            case 'v':
                printVersionInfo();
                return false;

            case 'h':
            default:
                return false;
        }
    }
    return true;
}

void StilRoutine::versionInfoService(StilResponse* res){
    
    // id
    res->appendParams({&id, 1});
    // version
    res->appendParams({&version.major, 1});
    res->appendParams({&version.minor, 1});
    res->appendParams({&version.patch, 1});
    // commit id
    res->appendParams({(uint8_t*)version.commitId.c_str(), (uint32_t)version.commitId.length()});
    // compile date
    res->appendParams({(uint8_t*)version.compDate.c_str(), (uint32_t)version.compDate.length()});
    // compile date
    res->appendParams({(uint8_t*)version.compTime.c_str(), (uint32_t)version.compTime.length()});
    // variant
    res->appendParams({(uint8_t*)variant.hardware.c_str(), (uint32_t)variant.hardware.length()});
    res->appendParams({(uint8_t*)variant.soc.c_str(), (uint32_t)variant.soc.length()});
    // status code
    res->setStatusCode(STIL_GLOBAL_OK);
}

bool StilRoutine::readReq2Buff(uint8_t* buff){
    // buffer structure: uint32 size + byte[] payload 
    uint32_t size = 0;
    // read req file to the index 4
    if(readFile2Buffer(DEFAULT_REQ_FILENAME, buff+sizeof(uint32_t), (size_t*)&size)){
        // add buffer size to the index 0
        memcpy(buff, &size, sizeof(uint32_t));
        return true;
    }
    return false;
}

bool StilRoutine::writeBuff2Res(uint8_t* buff){
    // buffer structure: uint32 size + byte[] payload 
    uint32_t size = 0;
    // get buffer size form index 0
    memcpy(&size, buff, sizeof(uint32_t));
    // write res file
    if(writeBuffer2File(DEFAULT_RES_FILENAME, buff+sizeof(uint32_t), (size_t)size)){
        return true;
    }
    return false;
}

// Static service wrapper for pthread
void* StilRoutine::serviceWrapper(void* arg) {
    struct thread_args* args = static_cast<struct thread_args*>(arg);
    
    // Check if all pointers are valid
    if (args && args->servicePtr) {
        // Call the member function pointer on the correct instance
        (args->servicePtr->processing)(args->request, args->response);
    }
    return nullptr;
}

// The main run method
int StilRoutine::run(int argc, char *argv[]) {
    
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);

    // Init slog2
    slog2Init();

    // Parse arguments 
    if(!parseOptions(argc, argv)){
        return -1;
    }

    // Get shared memory pointers
    uint8_t* req = getShmBuff(DEFAULT_SHM_RES_BUFFER_NAME, DEFAULT_SHM_BUFFER_SIZE);
    uint8_t* res = getShmBuff(DEFAULT_SHM_REQ_BUFFER_NAME, DEFAULT_SHM_BUFFER_SIZE);

    if(dir_service_id == 0x00){
        // Read request from file system
        if(readReq2Buff(req)){
            // Init request from shared memory
            request.init(req);
            // Init response from shared memory
            response.init(res);
        }
        else{
            return -1;
        }
    }
    else{
        // ToDo
    }
        
    // Init service thread
    pthread_t service_thread;
    struct thread_args args;
    args.servicePtr = nullptr;
    args.request = &request;
    args.response = &response;
    
    // Select service
	switch(request.serviceId) {
		case 0x01:	// routine info service
            pr_slog2_info("Selected service: 0x%02X.", 0x01);
            // execute routine_info
            versionInfoService(&response);
			break;

		default:    // other services
			for(uint32_t i = 0; i < (uint32_t)services.size(); i++){
				if(services[i]->id == request.serviceId){
					args.servicePtr = services[i];
                    pr_slog2_info("Selected service: 0x%02X.", services[i]->id);
					break;
				}
			}

            if(args.servicePtr == nullptr){
                // if id does not match
                pr_slog2_warn("Service ID 0x%02X not found!", request.serviceId);
                
                // init response with error code and empty buffer
                response.setStatusCode(STIL_GLOBAL_ERROR_INVALID_SERVICE_ID);
            }
            else{
                // Create service thread
                if (pthread_create(&service_thread, NULL, serviceWrapper, &args) == EOK) {

                    // Wait for the service thread to complete or for a signal to interrupt.
                    timespec routine_timeout = getFutureTime(timeout_ms);
                    while (keep_running && routine_timeout.tv_sec > getTime().tv_sec) {

                        // check thread with timeout
                        timespec join_timeout = getFutureTime(10);
                        int join_result = pthread_timedjoin(service_thread, NULL, &join_timeout);
                        if (join_result == EOK) {
                            // Thread finished successfully
                            // Log success and set response status code
                            pr_slog2_info("Service thread completed successfully.");
                            break;
                        } 
                        else if (join_result == ETIMEDOUT) {
                            // Timeout, loop again to check keep_running
                            continue;
                        } else {
                            // Another error occurred during join
                            // Log the error and set response status code
                            pr_slog2_err("Error joining service thread: %d.", join_result);
                            response.setStatusCode(STIL_GLOBAL_ERROR_UNKNOWN);
                            break;
                        }
                    }
                }
            }
            break;
	}

    // Write response to filesystem
    if(!writeBuff2Res(res)){
        return -1;
    }
    return 0;
}
