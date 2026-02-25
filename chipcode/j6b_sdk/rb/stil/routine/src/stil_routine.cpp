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

void StilResponse::set_status_code(StilGlobalErrors statusCode){
    if(rawData != nullptr && rawDataMaxLen >= rawDataLen) {
        rawData[sizeof(uint32_t)] = (uint8_t)statusCode;    // set status code in the response buffer after the length field
        memcpy(rawData, &rawDataLen, sizeof(uint32_t));    // update the length in the first 4 bytes of the response buffer
    }
    else{
        pr_slog2_err("Invalid response buffer! Buffer is null or too small to set status code.");
    }
}

void StilResponse::append_params(buffer newParams) {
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

// template <typename reqType>
// bool StilService::getReqParams(reqType* reqParams, const StilRequest* req, buffer* rawData) {
//     if(req == nullptr) {
//         pr_slog2_err("Invalid request!");
//         return false;
//     }
//     if(req->params.len > sizeof(reqType)){
//         pr_slog2_err("Invalid request parameters! Length is too small.");
//         return false;
//     }
//     // Ensure that reqParams is a standard layout type for safe use with memcpy
//     static_assert(std::is_standard_layout<reqType>::value, "ReqParams must be a standard layout type for memcpy to work correctly.");
//     // Copy the fixed-size parameters from the request buffer to the reqParams structure
//     memcpy(reqParams, req->params.data, sizeof(reqType));
//     // Get remained data
//     if(rawData != nullptr) {
//         rawData->data = req->params.data + sizeof(reqType);
//         rawData->len = req->params.len - sizeof(reqType);
//     }
//     return true;
// }

// template <typename resType>
// bool StilService::setResParams(resType* resParams, StilResponse* res, buffer* rawData) {
//     if(res == nullptr) {
//         pr_slog2_err("Invalid response!");
//         return false;
//     }
//     // Ensure that resParams is a standard layout type for safe use with memcpy
//     static_assert(std::is_standard_layout<resType>::value, "ResParams must be a standard layout type for memcpy to work correctly.");
    
//     // Copy the fixed-size parameters from the resParams structure to the response buffer
//     res->append_params({(uint8_t*)resParams, sizeof(resType)});
    
//     if(rawData != nullptr && rawData->len > 0) {
//         res->append_params({rawData->data, rawData->len}); // update response length to include extended data
//     }
//     return true;
// }

#pragma pack(push, 1)
    struct sidxx_req_t{
        uint32_t dataLen;
        uint8_t data[1];
    };

    struct sidxx_res_t{
        uint32_t dataLen;
        uint8_t data[1];
    };
#pragma pack(pop)

// Sidxx implementation
void StilService::processing(const StilRequest* req, StilResponse* res) {
    pr_slog2_info("Service xx called with request parameter length: %d", req->params.len);

    sidxx_req_t reqParams;
    sidxx_res_t resParams;
    
    if(getReqParams<sidxx_req_t>(&reqParams, req)){
        // process the request and prepare response parameters
        resParams.dataLen = reqParams.dataLen;
        resParams.data[0] = reqParams.data[0];
        // additional data
        uint8_t extData[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
        buffer extDataBuf = {extData, sizeof(extData)};
        if(!setResParams<sidxx_res_t>(&resParams, res, &extDataBuf)) {
            res->set_status_code(STIL_GLOBAL_ERROR_INVALID_LENGTH);   
        } 
    }
    else{
        res->set_status_code(STIL_GLOBAL_ERROR_INVALID_LENGTH);
    }
    
    pr_slog2_info("Service xx executed with response parameter length: %d", res->params.len);
    res->set_status_code(STIL_GLOBAL_OK);
}

// Static variables init
volatile bool StilRoutine::keep_running = true;
StilRoutine* StilRoutine::routine_instance = nullptr;

// Constructor
StilRoutine::StilRoutine() {
    
    // Set the global instance pointer
    routine_instance = this; 
    
    // // Initialize services
    // StilService routine_info_service;
    // routine_info_service.id = 0x01;
    // routine_info_service.description = "Routine info service";

    // services.push_back(routine_info_service);
}

// Static signal handler
void StilRoutine::signal_handler(int signum) {
    std::cout << "Interrupt signal (" << signum << ") arrived. Shutting down..." << std::endl;
    keep_running = false;
}

// Helper functions implementation
void StilRoutine::print_usage() {
    pr_info("usage: %s [-R/-r/-L/-l/-v/-h]\n", name.c_str());
    pr_info("\t-R\trequest buffer name (default: %s)\n", req_buff_name);
    pr_info("\t-r\tresponse buffer name (default: %s)\n, ", res_buff_name);
    pr_info("\t-L\trequest length\n");
    pr_info("\t-l\tresponse max length\n");
    pr_info("\t-v\tversion info\n");
    pr_info("\t-h\tthis help\n");
}

void StilRoutine::print_version_info() {
    pr_info("id:\t\t0x%02x\n", id);
    pr_info("version:\t\t%02d.%02d.%02d\n", version.major, version.minor, version.patch);
    pr_info("commit id:\t%s\n", version.commit_id.c_str());
    pr_info("build date:\t%s %s\n", __DATE__, __TIME__);
}

bool StilRoutine::parse_options(int32_t argc, char *argv[]) {
    
    int32_t cmd_ret;

    const char short_options[] =
		"R:"    // request buffer name
        "r:"    // response buffer name
        "L:"    // request length
		"l:"    // response buffer length
        "v"     // version info
		"h";    // help
    
    while ((cmd_ret = getopt(argc, argv, short_options)) != -1) {
        switch (cmd_ret) {
            case 'R':
                if (sizeof(optarg) < 2 || optarg[0] == '#') {
                    pr_info("missing or invalid request buffer name! (%s)\n", optarg);	
                    return false;
                }
                req_buff_name = optarg;
                break;

            case 'r':
                if (sizeof(optarg) < 2 || optarg[0] == '#') {
                    pr_info("missing or invalid response buffer name! (%s)\n", optarg);	
                    return false;
                }
                res_buff_name = optarg;
                break;

            case 'L':
                // check if optarg is a valid number
                try {
                    req_buff_size = std::stoul(optarg);
                } catch (const std::exception& e) {
                    pr_info("invalid request buffer length! (%s)\n", optarg);
                    return false;
                }
                break;

            case 'l':
                // check if optarg is a valid number
                try {
                    res_buff_size = std::stoul(optarg);
                } catch (const std::exception& e) {
                    pr_info("invalid response buffer length! (%s)\n", optarg);
                    return false;
                }
                break;

            case 'v':
                print_version_info();
                return false;

            case 'h':
            default:
                return false;
        }
    }
    return true;
}

// Static service wrapper for pthread
void* StilRoutine::service_wrapper(void* arg) {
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
    
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    // Init slog2
    slog2_init();

    // Parse arguments 
    parse_options(argc, argv);

    // Init request from shared memory
    request.init(get_shm_buff(req_buff_name, req_buff_size));

    // Init response from shared memory
    response.init(get_shm_buff(res_buff_name, res_buff_size));

    // Init service thread
    pthread_t service_thread;
    struct thread_args args;
    args.servicePtr = nullptr;
    args.request = &request;
    args.response = &response;
    
    // Select service
	switch(request.serviceId) {
		case 0x01:	// routine info service
			args.servicePtr = services[0];
            pr_slog2_info("Selected service: 0x%02X.", services[0]->id);
			break;

		default:    // other services
			for(uint32_t i = 0; i < (uint32_t)services.size(); i++)
			{
				if(services[i]->id == request.serviceId)
				{
					args.servicePtr = services[i];
                    pr_slog2_info("Selected service: 0x%02X.", services[i]->id);
					break;
				}
			}

            if(args.servicePtr == nullptr)
            {
                // if id does not match
                pr_slog2_warn("Service ID 0x%02X not found!", request.serviceId);
                
                // init response with error code and empty buffer
                response.set_status_code(STIL_GLOBAL_ERROR_INVALID_SERVICE_ID);
                response.append_params({nullptr, 0});

                return 0;
            }       
	}
 
    // Create service thread
	if (pthread_create(&service_thread, NULL, service_wrapper, &args) == EOK) {

		// Wait for the service thread to complete or for a signal to interrupt.
		timespec routine_timeout = get_future_time(timeout_ms);
		while (keep_running && routine_timeout.tv_sec > get_time().tv_sec) {

			// check thread with timeout
			timespec join_timeout = get_future_time(10);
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
                response.set_status_code(STIL_GLOBAL_ERROR_UNKNOWN);
                response.append_params({nullptr, 0});
				break;
			}
		}
	}

    return 0;
}
