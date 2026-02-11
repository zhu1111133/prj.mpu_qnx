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


/// @brief Initialize the slogger2 buffer set for this routine
static void slog2_init()
{   
    slog2_buffer_set_config_t buffer_config;

    buffer_config.buffer_set_name = "stil_routine";
    buffer_config.num_buffers = 1;
    buffer_config.verbosity_level = SLOG2_DEBUG1;
    buffer_config.buffer_config[0].buffer_name = "debug_info";
    buffer_config.buffer_config[0].num_pages = 8;

    if (slog2_register(&buffer_config, &slog2_buff, 0) == -1) {
        pr_info("Error registering slogger2 buffer set!\n");
    }
}

timespec get_time() {
    timespec ts = {0, 0};
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts;
}

timespec get_future_time(uint32_t timeout_ms) {
    timespec ts = {0, 0};
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += timeout_ms / 1000;
    ts.tv_nsec += (timeout_ms % 1000) * 1000000;
    // Handle overflow
    ts.tv_sec += ts.tv_nsec / 1000000000;
    ts.tv_nsec %= 1000000000;
    return ts;
}

/// @brief Get the shared memory buffer address by name
/// @param name  The name of the shared memory buffer
/// @param size  The size of the shared memory buffer
/// @return  The pointer to the shared memory buffer, or nullptr if failed
uint8_t* get_shm_buff(const char* name, size_t size) {
    
    uint8_t* ptr = nullptr;
    // init shared memory with the given name and size
    SharedMemory shm(name, size);
    
    // open the shared memory
    if (!shm.open()) {
        pr_info("failed to open shared memory: %s\n", name);
        return nullptr;
    }
    ptr = (uint8_t*)shm.get_address();
    
    // Closed and unlinked by the creator of the shared memory, do not close or unlink here to keep the data available
    return ptr;
}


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

void StilResponse::append_params(buffer params) {
    if(rawData != nullptr && rawDataMaxLen >= rawDataLen + params.len) {
        memcpy((rawData + (sizeof(uint32_t) + rawDataLen)), params.data, params.len); // copy the new parameters to the response buffer after the existing data
        rawDataLen += params.len;   // increase response length by the length of the added parameters
        memcpy(rawData, &rawDataLen, sizeof(uint32_t));    // update the length in the first 4 bytes of the response buffer
    }
    else{
        pr_slog2_err("Invalid response buffer! Buffer is null or too small to set params.");
    }
}

// Static variables init
volatile bool StilRoutine::keep_running = true;
StilRoutine* StilRoutine::routine_instance = nullptr;

// Constructor
StilRoutine::StilRoutine() {
    
    // Set the global instance pointer
    routine_instance = this; 
    
    // Initialize services
    StilService routine_info_service = {
        .id = 0x01,
        .description = "Routine Info Service"
    };

    services.push_back(routine_info_service);
}

// Static signal handler
void StilRoutine::signal_handler(int signum) {
    std::cout << "Interrupt signal (" << signum << ") arrived. Shutting down..." << std::endl;
    keep_running = false;
}

// Static service wrapper for pthread
void* StilRoutine::service_wrapper(void* arg) {
    struct thread_args* args = static_cast<struct thread_args*>(arg);
    
    // Check if all pointers are valid
    if (args && args->service_ptr) {
        // Call the member function pointer on the correct instance
        (args->service_ptr->run)(args->req, args->res);
    }
    return nullptr;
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
    args.service_ptr = nullptr;
    args.req = &request;
    args.res = &response;
    
    // Select service
	switch(request.serviceId) {
		case 0x01:	// routine info service
			args.service_ptr = &services[0];
            pr_slog2_info("Selected service: 0x%02X.", services[0].id);
			break;

		default:    // other services
			for(uint32_t i = 0; i < (uint32_t)services.size(); i++)
			{
				if(services[i].id == request.serviceId)
				{
					args.service_ptr = &services[i];
                    pr_slog2_info("Selected service: 0x%02X.", services[i].id);
					break;
				}
			}

            if(args.service_ptr == nullptr)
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


// The program's entry point
 int main(int argc, char *argv[]) {

    StilRoutine newRoutine;
    
    newRoutine.name = "new_routine";
    newRoutine.id = 0x10;
    newRoutine.version.major = 1;
    newRoutine.version.minor = 0;
    newRoutine.version.patch = 0;
    newRoutine.version.commit_id = "abc123def";

    //newRoutine.services.push_back({0x02, "Another Service", sid0x02}); // Adding another service
    //newRoutine.services.push_back({0x03, "Shared Memory Service", sid0x03}); // Adding another service

    return newRoutine.run(argc, argv);
}


bool StilService::getReqParams(const StilRequest* req, buffer* rawData) {

    if(req == nullptr) {
        pr_slog2_err("Invalid request!");
        return false;
    }
    if(req->params.len < sizeof(reqParams)){
        pr_slog2_err("Invalid request parameters! Length is too small.");
        return false;
    }
    // Ensure that reqParams is a standard layout type for safe use with memcpy
    static_assert(std::is_standard_layout<reqParams_t>::value, "ReqParams must be a standard layout type for memcpy to work correctly.");

    // Copy the fixed-size parameters from the request buffer to the reqParams structure
    memcpy(&reqParams, req->params.data, sizeof(reqParams));

    // Get remained data
    if(rawData != nullptr) {
        rawData->data = req->params.data + sizeof(reqParams);
        rawData->len = req->params.len - sizeof(reqParams);
    }

    return true;
}

bool StilService::setResParams(StilResponse* res, buffer* rawData) {

    if(res == nullptr) {
        pr_slog2_err("Invalid response!");
        return false;
    }

    // Ensure that resParams is a standard layout type for safe use with memcpy
    static_assert(std::is_standard_layout<resParams_t>::value, "ResParams must be a standard layout type for memcpy to work correctly.");
    
    // Copy the fixed-size parameters from the resParams structure to the response buffer
    res->append_params({(uint8_t*)&resParams, sizeof(resParams)});
    
    if(rawData != nullptr && rawData->len > 0) {
        res->append_params({rawData->data, rawData->len}); // update response length to include extended data
    }
    return true;
}

// Sid01 implementation
void StilService::run(const StilRequest* req, StilResponse* res) {
    pr_slog2_info("Service 0xXX called with request parameter length: %d\n", req->params.len);

    if(getReqParams(req)){

        // process the request and prepare response parameters
        resParams.dataLen = reqParams.dataLen;
        resParams.data[0] = reqParams.data[0];

        // additional data
        uint8_t extData[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
        buffer extDataBuf = {extData, sizeof(extData)};

        if(!setResParams(res, &extDataBuf)) {
            res->set_status_code(STIL_GLOBAL_ERROR_INVALID_LENGTH);
        } 
    }
    else{
        res->set_status_code(STIL_GLOBAL_ERROR_INVALID_LENGTH);
    }
    
    pr_slog2_info("Service 0xXX executed with response parameter length: %d\n", res->params.len);
    res->set_status_code(STIL_GLOBAL_OK);
}


