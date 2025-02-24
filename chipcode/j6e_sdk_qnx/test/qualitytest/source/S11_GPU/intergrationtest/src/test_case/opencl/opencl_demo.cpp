/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <cstdlib>
#include <cerrno>
#include <unistd.h>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <cmath>
#include <sstream>
#include <gtest/gtest.h>
#define CL_HPP_TARGET_OPENCL_VERSION 200
#include <CL/opencl.hpp>

#include "common.hpp"

class opencl_peak_flops_test {
public:
	int32_t run_case(int32_t argc, char* const*argv);
	float total_gflops = 0.0f;

private:
	void print_usage(char* name);
	void parse_options(int32_t          argc,
			   char* const* argv,
			   size_t       max_work_group_possible,
			   size_t&      total_work_groups,
			   cl_uint&     iters_per_work_item);
	void CHECK_CL_ERR(cl_int err, const char *fileName, int32_t lineNum);

	enum {
		CL_DEMO_ERROR = 1
	};

	const size_t   DEFAULT_TOTAL_WORK_GROUPS   = 10000;
	const cl_uint  DEFAULT_ITERS_PER_WORK_ITEM = 1000;
	const cl_float BUF_START_VAL               = 13.0f;
	const float KERNEL_UNROLLED_ELEMS = 8.0f;
	const float FLOAT_OPS_IN_FMA      = 2.0f;
	bool print_gflops		  = false;
	const std::string kernel_src = R"(
		__kernel void fma8(__global float *in, __global float *out, uint num_iters)
		{
			size_t id = get_global_id(0);
			float a = in[id];
			float b = out[id];
			for (uint i = 0; i < num_iters; i++)
			{
			b = fma(a, b, a);
			b = fma(a, b, a);
			b = fma(a, b, a);
			b = fma(a, b, a);
			b = fma(a, b, a);
			b = fma(a, b, a);
			b = fma(a, b, a);
			b = fma(a, b, a);
			}
			out[id] = b;
		})";
};

void opencl_peak_flops_test::print_usage(char* name)
{
	std::cout << "Usage: " << name << " [OPTION]..." << std::endl;
	std::cout << "Measure the peak FLOPS in a GPU." << std::endl;
	std::cout << std::endl;
	std::cout << "Options:" << std::endl;
	std::cout << "  -h                      Show help information." << std::endl;
	std::cout << "  -g TOTAL WORK GROUPS    Total work groups" << std::endl;
	std::cout << "  -i ITERS PER WORK ITEM  Iters per work item" << std::endl;
}

void opencl_peak_flops_test::parse_options(int32_t          argc,
                   char* const* argv,
                   size_t       max_work_group_possible,
                   size_t&      total_work_groups,
                   cl_uint&     iters_per_work_item)
{
	constexpr int32_t DECIMAL = 10;
	int32_t           tmp;
	while ((tmp = getopt(argc, argv, "hpg:i:")) != -1)
	{
		switch (tmp)
		{
			case 'h':
				print_usage(argv[0]);
				std::exit(EXIT_FAILURE);

			case 'g':
				total_work_groups = std::strtoul(optarg, NULL, DECIMAL);
				if (errno == ERANGE || max_work_group_possible < total_work_groups)
				{
					std::cerr << "Invalid total work groups argument. Default value is used. Max acceptable value: "
					          << max_work_group_possible << std::endl;
					total_work_groups = DEFAULT_TOTAL_WORK_GROUPS;
				}
				break;

			case 'i':
				iters_per_work_item = (cl_uint)std::strtoul(optarg, NULL, DECIMAL);
				if (errno == ERANGE)
				{
					std::cerr << "Invalid number of iters per work item argument. Default value is used." << std::endl;
					iters_per_work_item = DEFAULT_ITERS_PER_WORK_ITEM;
				}
				break;
			case 'p':
				print_gflops = true;
				std::cout << std::left << std::setw(25) << "Total Work Groups: " << total_work_groups << std::endl;
				std::cout << std::left << std::setw(25) << "Iters per work item: " << iters_per_work_item << std::endl;
				break;
			default:
				std::cout << "Try '" << argv[0] << " -h' for more information." << std::endl;
				std::exit(EXIT_FAILURE);
		}
	}
}

int32_t opencl_peak_flops_test::run_case(int32_t argc, char* const*argv)
{
	size_t  total_work_groups   = DEFAULT_TOTAL_WORK_GROUPS;
	cl_uint iters_per_work_item = DEFAULT_ITERS_PER_WORK_ITEM;
	std::vector<cl::Platform> platforms;
	std::vector<cl::Device> devices;
	cl_int err;
	cl::Device device;
	size_t     max_wgs;
	cl_uint max_comp_units;
	cl_ulong max_mem_alloc_size;
	size_t max_work_group_possible;
	cl_ulong gpu_total_execution_time = 0;
	cl::Event evt;
	size_t total_work_items;
	size_t buffer_size;

	/* Initial setup */
	err = cl::Platform::get(&platforms);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	err = platforms[0].getDevices(CL_DEVICE_TYPE_GPU, &devices);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	device  = devices[0];
	max_wgs = device.getInfo<CL_DEVICE_MAX_WORK_GROUP_SIZE>(&err);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	max_comp_units = device.getInfo<CL_DEVICE_MAX_COMPUTE_UNITS>(&err);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	max_mem_alloc_size = devices[0].getInfo<CL_DEVICE_MAX_MEM_ALLOC_SIZE>(&err);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}

	max_work_group_possible = max_mem_alloc_size / (max_wgs * sizeof(cl_float));

	/* Parse Command Line Arguments */
	parse_options(argc, argv, max_work_group_possible, total_work_groups, iters_per_work_item);

	/* Setup kernel */
	cl::Context      context(device);
	cl::CommandQueue queue(context, device, CL_QUEUE_PROFILING_ENABLE);
	cl::Program      program(context, kernel_src, false, &err);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}

	err = program.build({device});
	if (err != CL_SUCCESS)
	{
		std::cerr << "Build Status: " << program.getBuildInfo<CL_PROGRAM_BUILD_STATUS>(devices[0]) << std::endl;
		std::cerr << "Build Options:\t" << program.getBuildInfo<CL_PROGRAM_BUILD_OPTIONS>(devices[0])
		          << std::endl;
		std::cerr << "Build Log:\t " << program.getBuildInfo<CL_PROGRAM_BUILD_LOG>(devices[0]) << std::endl;
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}

	total_work_items = total_work_groups * max_wgs;
	buffer_size      = total_work_items * sizeof(cl_float);

	cl::Buffer buf_in(context, CL_MEM_READ_ONLY, buffer_size, nullptr, &err);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	cl::Buffer buf_out(context, CL_MEM_WRITE_ONLY, buffer_size, nullptr, &err);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}

	err = queue.enqueueFillBuffer(buf_in, BUF_START_VAL, 0, buffer_size);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	err = queue.enqueueFillBuffer(buf_out, BUF_START_VAL, 0, buffer_size);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	err = queue.finish();
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}

	cl::Kernel kernel(program, "fma8", &err);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	err = kernel.setArg(0, buf_in);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	err = kernel.setArg(1, buf_out);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	err = kernel.setArg(2, iters_per_work_item);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}

	/* Launch run */
	err = queue.enqueueNDRangeKernel(kernel,
	                                 cl::NullRange,
	                                 cl::NDRange(total_work_items),
	                                 cl::NDRange(max_wgs),
	                                 nullptr,
	                                 &evt);
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}
	err = queue.finish();
	if (err != CL_SUCCESS) {
		std::cout << "ERROR: In file" << __FILE__ << ":" << __LINE__;
		return -CL_DEMO_ERROR;
	}

	gpu_total_execution_time +=
		evt.getProfilingInfo<CL_PROFILING_COMMAND_END>() - evt.getProfilingInfo<CL_PROFILING_COMMAND_START>();
	total_gflops = (FLOAT_OPS_IN_FMA * total_work_items) * KERNEL_UNROLLED_ELEMS * iters_per_work_item /
		gpu_total_execution_time;

	if (print_gflops) {
		std::cout << std::fixed << std::setprecision(4) << std::endl
			<< "Total FLOPS (GFLOPS): " << total_gflops << std::endl
			<< "Number of Compute Units: " << max_comp_units << std::endl
			<< "GPU Time elapsed (ms): " << gpu_total_execution_time * 1e-6 << std::endl;
	}

	return 0;
}

TEST(opencl_peak_flops_demo, test_j6e_opencl_scene) {
	opencl_peak_flops_test opencl_demo;
	int32_t ret;
	const char * argv[] = {
		"this is for getopt function",
		"-p"
	};
	int32_t argc = 2;
	ret = opencl_demo.run_case(argc, (char* const*)argv);
	ASSERT_EQ(ret, 0);
}

TEST(opencl_peak_flops_demo, test_j6e_performance) {
	opencl_peak_flops_test opencl_demo;
	int32_t ret;
	struct timespec start_time, cur_time;
	float j6e_gflops = 90.;
	const int32_t SECEND_PER_MIN = 60;

	ret = clock_gettime(CLOCK_MONOTONIC, &start_time);
	ASSERT_EQ(ret, 0);

	do {
		ret = clock_gettime(CLOCK_MONOTONIC, &cur_time);
		ASSERT_EQ(ret, 0);
		ret = opencl_demo.run_case(0, nullptr);
		ASSERT_EQ(ret, 0);
		ASSERT_GT(opencl_demo.total_gflops, j6e_gflops);
	} while (cur_time.tv_sec - start_time.tv_sec < test_time * SECEND_PER_MIN);
}