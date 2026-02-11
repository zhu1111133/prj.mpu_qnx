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

/// @file		stil_lvds_rouitne.cpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp

// ==============================================================================
// Includes and global declarations
#include "stil_lvds_routine.hpp"
#include <future>
#include <iostream>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <sstream>
#include <sys/stat.h>
#include <unistd.h>
#include <array>
#include <pthread.h>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <iomanip>



// =============================================================================
// Function prototypes

// =============================================================================
// Locals

// =============================================================================
// Auxiliary functions

// usage
static void print_usage(void)
{
	pr_info("usage: %s [-r/-v/-h]\n", ROUTINE_NAME);
	pr_info("\t-r\trequest (-r <id><parameters>)\n");
	pr_info("\t-v\tversion info\n");
	pr_info("\t-h\tthis help\n");
}

static void print_version_info(void)
{
	pr_info("id:\t\t0x%02x\n", ROUTINE_ID);
	pr_info("version:\t%02d.%02d.%02d\n", ROUTINE_VERSION_MAJOR, ROUTINE_VERSION_MINOR, ROUTINE_VERSION_PATCH);
	pr_info("commit id:\t%s\n", ROUTINE_COMMIT_ID);
	pr_info("build date:\t%s %s\n", __DATE__, __TIME__);
}

// parse options
static void parse_options(int32_t argc, char *argv[])
{
	int32_t cmd_ret;
    std::string ser_id;

	const char short_options[] =
		"r:"
		"v"
		"h";
	
	if(argc == 0)
	{
		print_usage();
		exit(0);
	}

	while (1) {
		cmd_ret = getopt_long(argc, argv, short_options, NULL, NULL);
		if (cmd_ret == -1)
			break;
		
		switch (cmd_ret) {
			case 'r':
			 	ser_id = std::string(optarg).substr(0,2);
                if (strlen(optarg) == 0 || optarg[0] == '#')
                {
                    pr_info("response: missing request\n");	
					pr_resp("02\n");
                    exit(0);
				}
				else if(strlen(optarg)%2 != 0)
				{
					
					pr_info("invalid length of request\n");
					pr_resp("04\n");
					exit(0);
				}
				else if(std::stoi(ser_id, nullptr, 16) > services.back().id)
				{
					pr_info("invalid service id (%s) in request!\n", ser_id.c_str());
					pr_resp("12\n");
					exit(0);
				}
				else
				{
					request = optarg;
					request_len = strlen(optarg) / 2;	
					service_id = std::stoi(ser_id, nullptr, 16);
				}
				break;

			case 'v':
				print_version_info();
				exit(0);
				break;

			case 'h':
				print_usage();
				exit(0);
				break;
			
			default:
				print_usage();
				exit(0);
				break;
		}
	}
}


// Signal handler for graceful shutdown
void signal_handler(int signum) {
    std::cout << "Interupt signal (" << signum << ") arrived. Shutting down..." << std::endl;
    keep_running = false;
}

// Function to get future time for timeout
timespec get_future_time(uint32_t timeout_ms){
	timespec ts = {0, 0};
	if (clock_gettime(CLOCK_REALTIME, &ts) == -1) 
	{
		// Handle error, maybe break the loop
		return ts;			
	}
	ts.tv_nsec += timeout_ms * 1000; 	// add nanoseconds
	ts.tv_sec += timeout_ms / 1000; 	// add seconds
	return ts;
}

timespec get_time(){
	timespec ts = {0, 0};
	if (clock_gettime(CLOCK_REALTIME, &ts) == -1) 
	{
		// Handle error, maybe break the loop
		return ts;			
	}
	return ts;
}

// Thread arguments structure
struct thread_args {
	StilService* service_ptr;
	const char* request;
	uint32_t request_len;
	char* response;
	uint32_t response_len;
	bool result;
};

// Thread wrapper to call the service handler
void* service_wrapper(void* arg)
{
	// Cast the argument to the appropriate type
	struct thread_args* args = static_cast<struct thread_args*>(arg);
	// Call the service handler
	args->service_ptr->handler(args->request, args->request_len, args->response, &args->response_len, &args->result);
	return nullptr;
}

void service_0x01(const char* request, uint32_t request_len, char* response, uint32_t* response_len, bool* result) {
    pr_info("Service 0x01 called with request length %d\n", request_len);
    // Example processing: echo back the request
    memcpy(response, request, request_len*2);
    *response_len = request_len*2;
    *result = true;
}

// =============================================================================
// Main function
int main(int argc, char *argv[])
{
	// Signal handlers registration
	signal(SIGINT, signal_handler);
	signal(SIGTERM, signal_handler);

	bool result = false;

	// Parse command line options
	parse_options(argc, argv);

	// Print request
	pr_raw("request:%s\n", request);

	// Init thread
	pthread_t service_thread;
	struct thread_args args;
	// Pass arguments
	args.request = request;
	args.request_len = request_len;
	args.response = response;
	args.response_len = response_len;

	// Select service
	switch(service_id){
		case 0x01:	// Routine info
			args.service_ptr = &services[0];
			break;

		default:
			for(uint32_t i = 0; i < (uint32_t)services.size(); i++)
			{
				if(services[i].id == service_id)
				{
					args.service_ptr = &services[i];
					break;
				}
			}
			break;
	}

	// Create service thread
	if (pthread_create(&service_thread, NULL, service_wrapper, &args) == 0) {

		// Wait for the service thread to complete or for a signal to interrupt.
		timespec timeout = get_future_time(ROUTINE_TIMEOUT_MS);
		while (keep_running && timeout.tv_sec > get_time().tv_sec) {

			// check thread with timeout
			timespec timeout2 = get_future_time(10);
			int join_result = pthread_timedjoin(service_thread, NULL, &timeout2);
			if (join_result == EOK) {
				// Thread finished successfully
				break;
			} 
			else if (join_result == ETIMEDOUT) {
				// Timeout, loop again to check keep_running
				continue;
			} else {
				// Another error occurred during join
				break;
			}
		}
	}

	// Cleanup
	//pthread_abort(service_thread); // ensure thread is terminated

	pr_resp("%s%s\n", "01", response);
	return 0;
}