/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <errno.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <stdio.h>
#include <string.h>
#include <gbm/gbm.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>

#define CL_USE_DEPRECATED_OPENCL_2_2_APIS
#define CL_TARGET_OPENCL_VERSION 220
#include <CL/cl.h>
#include <CL/cl_ext.h>

#include "common.hpp"
#include "call_sys_ioctl.hpp"

namespace gpuDriverTest {

enum gpu_driver_test_magic_num {
	INVALID_FD = -1,
	SYS_COMMAND_BUFFER_SIZE = 1024,
};

const char *LINUX_MALI_GPU_DEVICE_NAME = "/dev/mali0";

class gpu_driver_test : public ::testing::Test {
	public:
	void do_gpu_driver_sysfs_command(const char *command, const char *sys_node)
	{
		const char * driver_sysfs_path = "/sys/class/misc/mali0/device/";
		size_t sys_command_buffer_size = 0;
		const size_t extra_space = 2; //1 byte for space, 1 byte for '\0'
		char *sys_command = nullptr;
		int32_t ret = 0;

		sys_command_ret_buffer_len = SYS_COMMAND_BUFFER_SIZE;

		sys_command_buffer_size = strlen(driver_sysfs_path) +
			strlen(sys_node) + strlen(command) + extra_space;
		sys_command = (char *)malloc(sys_command_buffer_size);
		ASSERT_NE(sys_command, nullptr);

		memset(sys_command, '\0', sys_command_buffer_size);
		ret = snprintf(sys_command, sys_command_buffer_size, "%s %s%s", command, driver_sysfs_path, sys_node);
		ASSERT_EQ((uint32_t)ret, strlen(command) + strlen(driver_sysfs_path) + strlen(sys_node) + 1u);

		memset(sys_command_ret_buffer, '\0', sys_command_ret_buffer_len);
		do_sys_command(sys_command, sys_command_ret_buffer, sys_command_ret_buffer_len);
		free(sys_command);
	}

	void do_gpu_driver_debugfs_command(const char *command, const char *sys_node)
	{
		const char * driver_debugfs_path = "/sys/kernel/debug/mali0/";
		size_t sys_command_buffer_size = 0;
		char *sys_command = nullptr;
		int32_t ret = 0;

		sys_command_ret_buffer_len = SYS_COMMAND_BUFFER_SIZE;

		sys_command_buffer_size = strlen(driver_debugfs_path) +
					strlen(sys_node) + strlen(command) + 1;
		sys_command = (char *)malloc(sys_command_buffer_size);
		ASSERT_NE(sys_command, nullptr);

		memset(sys_command, '\0', sys_command_buffer_size);
		ret = snprintf(sys_command, sys_command_buffer_size, "%s %s%s", command, driver_debugfs_path, sys_node);
		ASSERT_EQ((uint32_t)ret, strlen(command) + strlen(driver_debugfs_path) + strlen(sys_node) + 1u);

		memset(sys_command_ret_buffer, '\0', sys_command_ret_buffer_len);
		do_sys_command(sys_command, sys_command_ret_buffer, sys_command_ret_buffer_len);
		free(sys_command);
	}

	int32_t gpu_fd;
	int32_t drm_fd;
	char *sys_command_ret_buffer;
	size_t sys_command_ret_buffer_len;

	private:
	void SetUp(void) override
	{
		struct stat filestat;

		gpu_fd = open(LINUX_MALI_GPU_DEVICE_NAME, O_RDWR | O_CLOEXEC | O_NONBLOCK);
		ASSERT_GT(gpu_fd, INVALID_FD);
		if (gpu_fd < 0) {
			return; //This is added for fixing coverity error
		}

		drm_fd = open(default_drm_device, O_RDWR);
		ASSERT_GT(drm_fd, INVALID_FD);
		if (drm_fd < 0) {
			return; //This is added for fixing coverity error
		}

		ASSERT_EQ(fstat(gpu_fd, &filestat), 0);
		ASSERT_NE(S_ISCHR(filestat.st_mode), 0);

		sys_command_ret_buffer = (char *)malloc(SYS_COMMAND_BUFFER_SIZE);
		ASSERT_NE(sys_command_ret_buffer, nullptr);
	}
	void TearDown(void) override
	{
		if (gpu_fd >= 0) {
			close(gpu_fd);
		}
		if (drm_fd > INVALID_FD) {
			close(drm_fd);
			drm_fd = INVALID_FD;
		}
		if (nullptr != sys_command_ret_buffer) {
			free(sys_command_ret_buffer);
		}
	}
};

namespace power_policy_get_set {
void get_cur_power_policy_str(char *power_policy_strs)
{
	char *cur_power_policy[10] = {nullptr};
	uint32_t str_num = 10;
	int32_t pwoer_policy_index = 0;

	if (power_policy_strs[0] != '[') {
		//if power policy choise is more than 2, you can use "for loop" to get the right index
		pwoer_policy_index = pwoer_policy_index + 1;
	}
	split_str(power_policy_strs, " []", cur_power_policy, str_num);
	strncpy(power_policy_strs, cur_power_policy[pwoer_policy_index],
				strlen(cur_power_policy[pwoer_policy_index]));
	power_policy_strs[strlen(cur_power_policy[pwoer_policy_index])] = '\0';

	//free the space malloced by split_str
	for (uint32_t i = 0; i < str_num; ++i) {
		free(cur_power_policy[i]);
	}
}

TEST_F(gpu_driver_test, power_policy_get_set) {
	char sys_node[] = "power_policy";
	char power_policy_echo_str[100] = {'\0'};
	const char *power_policy_list[] = {
		"coarse_demand",
		"always_on"
	};
	int32_t ret = 0;

	/* 1. save the default power policy */
	do_gpu_driver_sysfs_command("cat", sys_node);
	get_cur_power_policy_str(sys_command_ret_buffer);
	int32_t default_power_policy_str_length = strlen(sys_command_ret_buffer);
	char *default_power_policy_str = (char *)malloc(default_power_policy_str_length + 1);
	if (nullptr == default_power_policy_str) {
		printf("Failed to alloc space for default power policy str\n");
		ASSERT_TRUE(false);
		return;
	}
	strncpy(default_power_policy_str, sys_command_ret_buffer, default_power_policy_str_length);
	default_power_policy_str[default_power_policy_str_length] = '\0';

	/* 2. start power policy check */
	for (int32_t i = 0; i < 2; ++i) {
		ret = snprintf(power_policy_echo_str, sizeof(power_policy_echo_str), "echo \"%s\" >", power_policy_list[i]);
		if ((uint32_t)ret != strlen(power_policy_list[i]) + strlen("echo \"\" >")) {
			EXPECT_TRUE(false);
			break;
		}
		do_gpu_driver_sysfs_command(power_policy_echo_str, sys_node);
		do_gpu_driver_sysfs_command("cat", sys_node);
		get_cur_power_policy_str(sys_command_ret_buffer);
		EXPECT_EQ(strncmp(sys_command_ret_buffer, power_policy_list[i], strlen(power_policy_list[i])), 0);
	}

	/* 3. restore default power policy */
	ret = snprintf(power_policy_echo_str, sizeof(power_policy_echo_str), "echo \"%s\" >", default_power_policy_str);
	if ((uint32_t)ret != strlen(default_power_policy_str) + strlen("echo \"\" >")) {
		GTEST_LOG_(WARNING) << "something wrong with function \"snprintf\", set powerpolicy to default value: "
				    << "coarse_demand"
				    << std::endl;
		do_gpu_driver_sysfs_command("echo coarse_demand >", sys_node);
		free(default_power_policy_str);
		EXPECT_TRUE(false);
	} else {
		do_gpu_driver_sysfs_command(power_policy_echo_str, sys_node);
		do_gpu_driver_sysfs_command("cat", sys_node);
		get_cur_power_policy_str(sys_command_ret_buffer);
		EXPECT_EQ(strncmp(sys_command_ret_buffer, default_power_policy_str, strlen(default_power_policy_str)), 0);
		free(default_power_policy_str);
	}
}
} // power_policy_get_set

TEST_F(gpu_driver_test, mempool_sysfs_get_set) {
#define MEMPOOL_INFO_ARRAY_LENGTH 16
	const uint32_t mempool_info_initial = 1024; // mempool max size is set to this value by default
	uint32_t mempool_info_before[MEMPOOL_INFO_ARRAY_LENGTH] = {0};
	uint32_t mempool_info_after[MEMPOOL_INFO_ARRAY_LENGTH] = {0};
	uint32_t mempool_info_set[MEMPOOL_INFO_ARRAY_LENGTH] = {0};
	char mempool_size_info_set_by_user[100] = {'\0'};
	char mempool_command_before[] = "echo 64 64 64 64 64 64 64 64 64 64 64 64 64 64 64 64 >";
	char mempool_command_after[] = "echo 1024 1024 1024 1024 1024 1024 1024 1024 "
					"1024 1024 1024 1024 1024 1024 1024 1024 >";
	char tmp_buffer[SYS_COMMAND_BUFFER_SIZE] = {'\0'};
	const char *mempool_max_size_node = "mem_pool_max_size";
	uint16_t tmp_index = 0;
	int32_t ret = 0;

	/* First of all, we should check that the mempool size max size is set to the deafult value */
	tmp_index = 0;
	do_gpu_driver_sysfs_command("cat", mempool_max_size_node);
	for (char *after_parse = sys_command_ret_buffer; *after_parse != '\0' &&
	     tmp_index < MEMPOOL_INFO_ARRAY_LENGTH; ++tmp_index)
	{
		if (strtoul(after_parse, &after_parse, 10) != mempool_info_initial) {
			GTEST_LOG_(WARNING) << "mem pool " << tmp_index
					    << "size is not set to the deafault value: " << mempool_info_initial
					    << std::endl;
		}
	}

	/* 1. Get and save the current mempool max size value */
	do_gpu_driver_sysfs_command("cat", mempool_max_size_node);
	memcpy(mempool_size_info_set_by_user, sys_command_ret_buffer, strlen(sys_command_ret_buffer));

	/* 2. Set the mempool max size to mempool_info_before */
	tmp_index = 0;
	do_gpu_driver_sysfs_command(mempool_command_before, mempool_max_size_node);
	do_gpu_driver_sysfs_command("cat", mempool_max_size_node);
	for (char *after_parse = sys_command_ret_buffer; *after_parse != '\0' &&
		tmp_index < MEMPOOL_INFO_ARRAY_LENGTH; ++tmp_index) {
		mempool_info_before[tmp_index] = strtoul(after_parse, &after_parse, 10);
	}

	/* 3. Set the mempool max size to mempool_command_after */
	do_gpu_driver_sysfs_command(mempool_command_after, mempool_max_size_node);
	do_gpu_driver_sysfs_command("cat", mempool_max_size_node);
	tmp_index = 0;
	for (char *after_parse = sys_command_ret_buffer; *after_parse != '\0' &&
		tmp_index < MEMPOOL_INFO_ARRAY_LENGTH; ++tmp_index) {
		mempool_info_after[tmp_index] = strtoul(after_parse, &after_parse, 10);
	}

	/* 4. Check mempool max size is changed within this test*/
	tmp_index = 0;
	for (char *after_parse = &mempool_command_after[5]; *after_parse != '\0' &&
		tmp_index < MEMPOOL_INFO_ARRAY_LENGTH; ++tmp_index) {
		mempool_info_set[tmp_index] = strtoul(after_parse, &after_parse, 10);
	}

	for (tmp_index = 0; tmp_index < MEMPOOL_INFO_ARRAY_LENGTH; ++tmp_index) {
		EXPECT_NE(mempool_info_before[tmp_index], mempool_info_after[tmp_index]);
		EXPECT_EQ(mempool_info_set[tmp_index], mempool_info_after[tmp_index]);
	}

	/* 5. Set the mempool max size to the user value */
	ret = snprintf(tmp_buffer, sizeof(tmp_buffer), "echo %s >", mempool_size_info_set_by_user);
	if ((uint32_t)ret != strlen("echo  >") + strlen(mempool_size_info_set_by_user)) {
		GTEST_LOG_(WARNING) << "something wrong with function \"snprintf\", set mempool max size to default value: "
				    << "1024 1024 1024 1024 1024 1024 1024 1024 " "1024 1024 1024 1024 1024 1024 1024 1024"
				    << std::endl;
		do_gpu_driver_sysfs_command("echo " "1024 1024 1024 1024 1024 1024 1024 1024 "
					    "1024 1024 1024 1024 1024 1024 1024 1024" " >", mempool_max_size_node);
		ASSERT_TRUE(false);
	}
	do_gpu_driver_sysfs_command(tmp_buffer, mempool_max_size_node);
	do_gpu_driver_sysfs_command("cat", mempool_max_size_node);
	ASSERT_TRUE(strcmp(sys_command_ret_buffer, mempool_size_info_set_by_user) == 0);

#undef MEMPOOL_INFO_ARRAY_LENGTH
}

namespace job_status_check_debugfs {
class shared_thread_context {
public:
	int32_t max_concurrent_thread_num = 4;
	int32_t max_test_time_sec = 10;
	bool submit = true;
	bool success_flag = false;
};

class threads_status_info {
public:
	threads_status_info(bool created = false, bool finished = false)
		: thread_id((pthread_t)NULL) // This is for fix coverity error
		, created(created)
		, finished(finished)
	{}

	pthread_t thread_id;
	bool created;
	bool finished;
};

static void opencl_job_submit(void *arg)
{
	class threads_status_info *threads_status_info = (class threads_status_info *)arg;

	static const char* kernel_function_fill_buffer =
		R"(__kernel void fill_buffer( __global unsigned char *buffer, const unsigned int buffer_size )
		{
		        /* Obtain the ID for this work item - we will use this to locate the corresponding */
		        /* position in the buffer. */
		        size_t id = get_global_id(0);

		        /* The kernel may be invoked on data points which are outside the buffer (in order to honour
		           global and local work space alignments for a particular device. Simply return in these cases. */
		        if( id < buffer_size )
		        {
				float a = 1.;
				float b = 1.;
				for (uint i = 0; i < 10000; i++)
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
				buffer[id] = b;
			}
		})";

	cl_device_id device_id = NULL;
	cl_int err = clGetDeviceIDs(NULL, CL_DEVICE_TYPE_GPU, 1, &device_id, 0);
	int32_t BUFFER_SIZE = 3000;
	size_t global_work_size = BUFFER_SIZE;

	CHECK(CL_SUCCESS == err);
	CHECK(nullptr != device_id);

	cl_context context = clCreateContext(NULL, 1, &device_id, NULL, NULL, &err);
	CHECK(CL_SUCCESS == err);
	CHECK(nullptr != context);

	cl_queue_properties properties[] = {CL_QUEUE_PRIORITY_KHR, CL_QUEUE_PRIORITY_HIGH_KHR, 0};
	cl_command_queue queue =
		clCreateCommandQueueWithProperties(context, device_id, properties, &err);
	CHECK(CL_SUCCESS == err);

	cl_program program = clCreateProgramWithSource(context, 1, &kernel_function_fill_buffer, NULL, &err);
	CHECK(CL_SUCCESS == err);
	CHECK(nullptr != program);

	err = clBuildProgram(program, 1, &device_id, "", NULL, NULL);
	CHECK(CL_SUCCESS == err);

	/* Create a kernel object representing the compiled source of our kernel function */
	cl_kernel kernel = clCreateKernel(program, "fill_buffer", &err);
	CHECK(CL_SUCCESS == err);
	CHECK(nullptr != kernel);

	cl_uint buffer_size = BUFFER_SIZE;
	unsigned char* local_buffer = (unsigned char*)malloc(buffer_size);
	CHECK(nullptr != local_buffer);
	memset(local_buffer, 0, buffer_size);
	cl_mem buffer =
	        clCreateBuffer(context, CL_MEM_READ_WRITE | CL_MEM_COPY_HOST_PTR, buffer_size, local_buffer, &err);
	CHECK(CL_SUCCESS == err);
	CHECK(nullptr != buffer);
	err = clSetKernelArg(kernel, 0, sizeof(buffer), &buffer);
	CHECK(CL_SUCCESS == err);
	err = clSetKernelArg(kernel, 1, sizeof(buffer_size), &buffer_size);
	CHECK(CL_SUCCESS == err);
	err = clEnqueueNDRangeKernel(queue, kernel, 1, NULL, &global_work_size, NULL, 0, NULL, NULL);
	CHECK(CL_SUCCESS == err);
	err = clEnqueueReadBuffer(queue, buffer, CL_NON_BLOCKING, 0, buffer_size, local_buffer, 0, NULL, NULL);
	CHECK(CL_SUCCESS == err);
	err = clFinish(queue);
	CHECK(CL_SUCCESS == err);
	err = clReleaseMemObject(buffer);
	CHECK(CL_SUCCESS == err);
	err = clReleaseKernel(kernel);
	CHECK(CL_SUCCESS == err);
	err = clReleaseProgram(program);
	CHECK(CL_SUCCESS == err);
	err = clReleaseCommandQueue(queue);
	CHECK(CL_SUCCESS == err);
	err = clReleaseContext(context);
	CHECK(CL_SUCCESS == err);
	free(local_buffer);

	threads_status_info->finished  = true;
}

static void *submit_opencl_jobs_to_gpu(void* arg)
{
	class shared_thread_context *ctx = (class shared_thread_context *)arg;
	class threads_status_info *threads_info = nullptr;
	struct timespec start_time, cur_time;
	int32_t ret = -1;

	ret = clock_gettime(CLOCK_MONOTONIC, &start_time);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, nullptr);
	cur_time = start_time;

	threads_info = new class threads_status_info[ctx->max_concurrent_thread_num];
	ASSERT_TRUE_WITH_RETURN_VAL(threads_info != nullptr, nullptr);

	for (int32_t index = 0;
	     cur_time.tv_sec - start_time.tv_sec < ctx->max_test_time_sec && ctx->submit;
	     index = (index + 1) % ctx->max_concurrent_thread_num) {
		ret = clock_gettime(CLOCK_MONOTONIC, &cur_time);
		if (ret != 0) {
			std::cout << "[ERR]: Something wrong when calling clock_gettime func, exiting..." << std::endl;
			delete [] threads_info;
			pthread_exit(nullptr);
		}

		if (threads_info[index].created && threads_info[index].finished) {
			pthread_join(threads_info[index].thread_id, nullptr);
			threads_info[index].created = false;
			threads_info[index].finished = false;
		}
		if (!threads_info[index].created) {
			threads_info[index].created = true;
			threads_info[index].finished = false;
			pthread_create(&threads_info[index].thread_id,
				       nullptr,
				       (void *(*)(void *))opencl_job_submit,
				       (void *)&threads_info[index]);
		}
	}

	for (int32_t index = 0; index < ctx->max_concurrent_thread_num; ++index) {
		if (threads_info[index].created) {
			pthread_join(threads_info[index].thread_id, nullptr);
		}
	}

	delete [] threads_info;

	return nullptr;
}

static void *check_job_status(void *arg)
{
	class shared_thread_context *ctx = (class shared_thread_context *)arg;
	const char read_back_sys_command[] = "ls /sys/kernel/debug/mali0/ctx";
	char sys_command_ret_buffer[1000] = {'\0'};
	size_t ret_str_len = 1000;
	struct timespec start_time, cur_time;
	int32_t ret = -1;

	ret = clock_gettime(CLOCK_MONOTONIC, &start_time);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, nullptr);
	cur_time = start_time;

	while (cur_time.tv_sec - start_time.tv_sec < ctx->max_test_time_sec) {
		ret = clock_gettime(CLOCK_MONOTONIC, &cur_time);
		if (ret != 0) {
			std::cout << "[ERR]: Something wrong when calling clock_gettime func, exiting..." << std::endl;
			pthread_exit(nullptr);
		}

		do_sys_command(read_back_sys_command, sys_command_ret_buffer, ret_str_len);
		if (ret_str_len > 10) {
			ctx->success_flag = true;
			break;
		}
	}
	ctx->submit = false;

	return nullptr;
}

TEST_F(gpu_driver_test, job_status_check_debugfs) {
	enum THREAD_INDEX {
		THREAD_SUBMIT_JOB,
		THREAD_CHECK_JOB_STATUS,
		THREAD_NUM
	};
	pthread_t thread_ids[THREAD_NUM];

	/* Repeat this test */
	if (repeat_times > 1) {
		GTEST_LOG_(INFO) << "This test has been set to repeat for " << repeat_times << " times, internally.";
	}
	for (int32_t i = 0; i < repeat_times; ++i) {
		class shared_thread_context *shared_thread_context = new class shared_thread_context;

		/* 1. Submit job to GPU */
		shared_thread_context->max_test_time_sec = 1;
		pthread_create(&thread_ids[THREAD_SUBMIT_JOB],
			nullptr,
			submit_opencl_jobs_to_gpu,
			(void *)shared_thread_context);
		pthread_join(thread_ids[THREAD_SUBMIT_JOB], nullptr);
		/* Submit twice in case of no libmali.so load failed */
		shared_thread_context->max_test_time_sec = 10;
		pthread_create(&thread_ids[THREAD_SUBMIT_JOB],
			nullptr,
			submit_opencl_jobs_to_gpu,
			(void *)shared_thread_context);

		/* 2. Run check debug fs node */
		pthread_create(&thread_ids[THREAD_CHECK_JOB_STATUS],
			nullptr,
			check_job_status,
			(void *)shared_thread_context);

		/* 3. Release thread resources */
		pthread_join(thread_ids[THREAD_CHECK_JOB_STATUS], nullptr);
		pthread_join(thread_ids[THREAD_SUBMIT_JOB], nullptr);

		/* 4. Check result */
		EXPECT_TRUE(shared_thread_context->success_flag);
		delete shared_thread_context;
	}
}
} // job_status_check_debugfs

namespace js_ctx_scheduling_mode {

struct job_status_context {
	enum job_status {
		NO_JOB_FINISHED,
		LOW_PRIORITY_JOB_FINISHED,
		HIGH_PRIORITY_JOB_FINISHED
	};
	pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
	job_status job_finish_flag = NO_JOB_FINISHED;
} job_status_context;

struct job_context {
	bool high_priority;
	int32_t drm_fd;
};

class egl_gles_job {
public:
	struct gbm_device * gbm_device = nullptr;
	int32_t drm_fd = INVALID_FD;
	EGLDisplay egl_display = EGL_NO_DISPLAY;
	EGLBoolean res = EGL_FALSE;
	EGLint num_configs = 0;
	EGLConfig cfg = NULL;

	int32_t win_w = 1920;
	int32_t win_h = 1080;
	EGLint egl_native_id = EGL_FALSE;
	EGLBoolean egl_res = EGL_FALSE;
	EGLNativeWindowType native_win = NULL;
	EGLContext egl_context = EGL_NO_CONTEXT;
	EGLSurface surf = EGL_NO_SURFACE;

	int32_t init(int32_t opened_drm_fd) {
		const EGLint window_config_attribs[] =
		{
			EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
			EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
			EGL_NONE
		};

		drm_fd = opened_drm_fd;
		ASSERT_TRUE_WITH_RETURN_VAL(drm_fd > INVALID_FD, -1);
		gbm_device = gbm_create_device(drm_fd);
		ASSERT_TRUE_WITH_RETURN_VAL(gbm_device != nullptr, -1);
		egl_display = eglGetPlatformDisplay(EGL_PLATFORM_GBM_KHR, (EGLNativeDisplayType)gbm_device, nullptr);
		ASSERT_TRUE_WITH_RETURN_VAL(egl_display != EGL_NO_DISPLAY, -1);
		res = eglInitialize(egl_display, NULL, NULL);
		ASSERT_TRUE_WITH_RETURN_VAL(res == (EGLBoolean)EGL_TRUE, -1);
		res = eglChooseConfig(egl_display, window_config_attribs, &cfg, 1, &num_configs);
		ASSERT_TRUE_WITH_RETURN_VAL(res == (EGLBoolean)EGL_TRUE, -1);
		ASSERT_TRUE_WITH_RETURN_VAL(num_configs == 1, -1);

		egl_res = eglGetConfigAttrib(egl_display, cfg, EGL_NATIVE_VISUAL_ID, &egl_native_id);
		ASSERT_TRUE_WITH_RETURN_VAL(egl_res == (EGLBoolean)EGL_TRUE, -1);
		native_win = (EGLNativeWindowType)gbm_surface_create(gbm_device, win_w, win_h, egl_native_id,
			GBM_BO_USE_SCANOUT | GBM_BO_USE_RENDERING);
		ASSERT_TRUE_WITH_RETURN_VAL(native_win != NULL, -1);
		eglBindAPI(EGL_OPENGL_ES_API);

		return 0;
	}
	int32_t run(bool ctx_high_priority) {
		const EGLint low_context_attribs[] =
		{
			EGL_CONTEXT_CLIENT_VERSION, 2,
			EGL_CONTEXT_PRIORITY_LEVEL_IMG, EGL_CONTEXT_PRIORITY_LOW_IMG,
			EGL_NONE
		};

		const EGLint high_context_attribs[] =
		{
			EGL_CONTEXT_CLIENT_VERSION, 2,
			EGL_CONTEXT_PRIORITY_LEVEL_IMG, EGL_CONTEXT_PRIORITY_HIGH_IMG,
			EGL_NONE
		};

		if (false == ctx_high_priority) {
			egl_context = eglCreateContext(egl_display, cfg, EGL_NO_CONTEXT, low_context_attribs);
			ASSERT_TRUE_WITH_RETURN_VAL(egl_context != EGL_NO_CONTEXT, -1);
		} else {
			egl_context = eglCreateContext(egl_display, cfg, EGL_NO_CONTEXT, high_context_attribs);
			ASSERT_TRUE_WITH_RETURN_VAL(egl_context != EGL_NO_CONTEXT, -1);
		}

		surf = eglCreateWindowSurface(egl_display, cfg, native_win, NULL);
		ASSERT_TRUE_WITH_RETURN_VAL(surf != EGL_NO_SURFACE, -1);

		res = eglMakeCurrent(egl_display, surf, surf, egl_context);
		ASSERT_TRUE_WITH_RETURN_VAL(res == (EGLBoolean)EGL_TRUE, -1);

		for (int32_t i = 0; i < 120; ++i) {
			glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);
			res = eglSwapBuffers(egl_display, surf);
			ASSERT_TRUE_WITH_RETURN_VAL(res == EGL_TRUE, -1);

			glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);
			res = eglSwapBuffers(egl_display, surf);
			ASSERT_TRUE_WITH_RETURN_VAL(res == EGL_TRUE, -1);
		}

		pthread_mutex_lock(&job_status_context.mutex);
		if (job_status_context.job_finish_flag == job_status_context::NO_JOB_FINISHED && !ctx_high_priority) {
			job_status_context.job_finish_flag = job_status_context::LOW_PRIORITY_JOB_FINISHED;
		} else if (job_status_context.job_finish_flag == job_status_context::NO_JOB_FINISHED && ctx_high_priority) {
			job_status_context.job_finish_flag = job_status_context::HIGH_PRIORITY_JOB_FINISHED;
		}
		pthread_mutex_unlock(&job_status_context.mutex);

		return 0;
	}
	void de_init(void) {
		if (egl_display != EGL_NO_DISPLAY) {
			res = eglMakeCurrent(egl_display, EGL_NO_SURFACE,
						EGL_NO_SURFACE, EGL_NO_CONTEXT);
			CHECK(res == EGL_TRUE);
		}

		if (egl_display != EGL_NO_DISPLAY && egl_context != EGL_NO_CONTEXT) {
			res = eglDestroyContext(egl_display, egl_context);
			CHECK(res == EGL_TRUE);
		}

		if (egl_display != EGL_NO_DISPLAY && surf != EGL_NO_SURFACE) {
			res = eglDestroySurface(egl_display, surf);
			CHECK(res == EGL_TRUE);
		}

		if (egl_display != EGL_NO_DISPLAY) {
			res = eglTerminate(egl_display);
			CHECK(res == EGL_TRUE);
		}

		if (native_win != NULL)
			gbm_surface_destroy((struct gbm_surface *)native_win);

		res = eglReleaseThread();
		CHECK(res == EGL_TRUE);

		if (gbm_device) {
			gbm_device_destroy(gbm_device);
		}
	}
};

static void egl_gles_job_submit(void *job_context)
{
	struct job_context egl_job_context = *(struct job_context *)job_context;
	egl_gles_job job_case;

	if (job_case.init(egl_job_context.drm_fd) == 0) {
		CHECK(job_case.run(egl_job_context.high_priority) == 0);
	}
	job_case.de_init();
}

static void submit_two_priorities_egl_jobs_to_gpu(void *arg)
{
	const int32_t threads_num = 4;
	pthread_t *thread_ids = nullptr;
	int32_t drm_fd = *((int32_t *)arg);
	struct job_context low_priority_context = {
		.high_priority = false,
		.drm_fd = drm_fd,
	};
	struct job_context hight_priority_context = {
		.high_priority = true,
		.drm_fd = drm_fd,
	};

	thread_ids = (pthread_t *)malloc(threads_num * sizeof(pthread_t));
	//submit job to GPU
	int32_t thread_index = 0;
	for(; thread_index < threads_num / 2; ++thread_index) {
		pthread_create(&thread_ids[thread_index], NULL, (void * (*)(void *))egl_gles_job_submit,
			(void *)&low_priority_context);
	}
	for(; thread_index < threads_num; ++thread_index) {
		pthread_create(&thread_ids[thread_index], NULL, (void * (*)(void *))egl_gles_job_submit,
			(void *)&hight_priority_context);
	}
	for (thread_index = 0; thread_index < threads_num; ++thread_index) {
		pthread_join(thread_ids[thread_index], nullptr);
	}

	free(thread_ids);
}

int32_t job_shedule_check(bool order_no_change, int32_t drm_fd)
{
	int32_t ret = 0;
	pthread_t thread_send_jobs;
	ret = pthread_mutex_init(&job_status_context.mutex, nullptr);
	assert(ret == 0);

	pthread_create(&thread_send_jobs, nullptr, (void *(*)(void *))submit_two_priorities_egl_jobs_to_gpu, (void *)&drm_fd);
	pthread_join(thread_send_jobs, nullptr);

	ret = pthread_mutex_destroy(&job_status_context.mutex);
	assert(ret == 0);

	if (order_no_change && job_status_context.job_finish_flag == job_status_context::HIGH_PRIORITY_JOB_FINISHED) {
		ret = 0;
	} else if (order_no_change && job_status_context.job_finish_flag != job_status_context::HIGH_PRIORITY_JOB_FINISHED) {
		ret = -1;
	}

	return ret;
}

TEST_F(gpu_driver_test, js_ctx_scheduling_mode) {
	const char sysfs_js_scheduling_period[] = "js_scheduling_period";
	const char sysfs_js_ctx_scheduling_mode[] = "js_ctx_scheduling_mode";
	const int32_t try_num = 10;
	const uint32_t job_schedule_str_length = 1;
	int32_t ret = 0;

	/* Repeat this test */
	if (repeat_times > 1) {
		GTEST_LOG_(INFO) << "This test has been set to repeat for " << repeat_times << " times, internally.";
	}
	for (int32_t i = 0; i < repeat_times; ++i) {
		char current_job_schedule_time[10] = {'\0'};
		char current_job_schedule_mode[2] = {'\0'};
		char tmp_buffer[100] = {'\0'};
		/* The default schedule mode is 0, which represents priotity algorithm, and 1 represents the round-robin algorithm */
		/* 1. First, get and save the current job schedule time and job schedule mode */
		do_gpu_driver_sysfs_command("cat", sysfs_js_scheduling_period);
		ASSERT_LE(--sys_command_ret_buffer_len, sizeof(current_job_schedule_time));
		strncpy(current_job_schedule_time,
			sys_command_ret_buffer,
			sys_command_ret_buffer_len < sizeof(current_job_schedule_time) ?
			sys_command_ret_buffer_len : sizeof(current_job_schedule_time));
		do_gpu_driver_sysfs_command("cat", sysfs_js_ctx_scheduling_mode);
		ASSERT_LE(sys_command_ret_buffer_len, sizeof(current_job_schedule_mode));
		strncpy(current_job_schedule_mode, sys_command_ret_buffer, job_schedule_str_length);

		/* 2. Prepare environment for testting round-robin algorithm:
		*    set the job schedule time big enough to finish the job(4s).
		*/
		do_gpu_driver_sysfs_command("echo 4000 >", sysfs_js_scheduling_period);
		do_gpu_driver_sysfs_command("cat", sysfs_js_scheduling_period);
		EXPECT_EQ(strncmp(sys_command_ret_buffer, "4000", strlen("4000")), 0);

		/* 3. Test round-robin algorithm */
		/* To make sure that the schedule mode can be set by sysfs node, set it to 0 first */
		do_gpu_driver_sysfs_command("echo 0 >", sysfs_js_ctx_scheduling_mode);
		do_gpu_driver_sysfs_command("cat", sysfs_js_ctx_scheduling_mode);
		EXPECT_EQ(sys_command_ret_buffer[0], '0');
		do_gpu_driver_sysfs_command("echo 1 >", sysfs_js_ctx_scheduling_mode);
		do_gpu_driver_sysfs_command("cat", sysfs_js_ctx_scheduling_mode);
		EXPECT_EQ(sys_command_ret_buffer[0], '1');
		for (int32_t tried_times = 0, success_times = 0; tried_times < try_num; ++tried_times) {
			if (job_shedule_check(false, drm_fd) == 0) {
				++success_times;
			}
			if (tried_times >= try_num) {
				EXPECT_GT(success_times, try_num / 2);
			}
		}

		/* 4. Test priotity algorithm */
		do_gpu_driver_sysfs_command("echo 0 >", sysfs_js_ctx_scheduling_mode);
		do_gpu_driver_sysfs_command("cat", sysfs_js_ctx_scheduling_mode);
		EXPECT_EQ(sys_command_ret_buffer[0], '0');
		for (int32_t tried_times = 0, success_times = 0; tried_times < try_num; ++tried_times) {
			if (job_shedule_check(true, drm_fd) == 0) {
				++success_times;
			}
			if (tried_times >= try_num) {
				EXPECT_GT(success_times, (try_num + 1) / 2);
			}
		}

		/* 5. Set job schedule time and mode to default value  */
		ret = snprintf(tmp_buffer, 100, "echo %s >", current_job_schedule_time);
		if ((uint32_t)ret != strlen("echo  >") + strlen(current_job_schedule_time)) {
			GTEST_LOG_(WARNING) << "something wrong with function \"snprintf\", set js_scheduling_period to default value: "
					    << "100"
					    << std::endl;
			do_gpu_driver_sysfs_command("echo 100 >", sysfs_js_scheduling_period);
		} else {
			do_gpu_driver_sysfs_command(tmp_buffer, sysfs_js_scheduling_period);
			do_gpu_driver_sysfs_command("cat", sysfs_js_scheduling_period);
			EXPECT_EQ(strncmp(sys_command_ret_buffer, current_job_schedule_time, strlen(current_job_schedule_time)), 0);
		}

		ret = snprintf(tmp_buffer, 100, "echo %s >", current_job_schedule_mode);
		if ((uint32_t)ret != strlen("echo  >") + strlen(current_job_schedule_mode)) {
			GTEST_LOG_(WARNING) << "something wrong with function \"snprintf\", set js_ctx_scheduling_mode to default value: "
					    << "0"
					    << std::endl;
			do_gpu_driver_sysfs_command("echo 0 >", sysfs_js_ctx_scheduling_mode);
		} else {
			do_gpu_driver_sysfs_command(tmp_buffer, sysfs_js_ctx_scheduling_mode);
			do_gpu_driver_sysfs_command("cat", sysfs_js_ctx_scheduling_mode);
			EXPECT_EQ(strncmp(sys_command_ret_buffer, current_job_schedule_mode, strlen(current_job_schedule_mode)), 0);
		}
	}
}
} // js_ctx_scheduling_mode

TEST_F(gpu_driver_test, version_check) {
	int32_t ret;
	kbase_ioctl_version_check_t version_check = {
		.major = 0,
		.minor = 0,
	};

	ret = call_gpu_version_check(gpu_fd, &version_check);
	ASSERT_EQ(ret, 0);
	ASSERT_EQ(version_check.major, BASE_UK_VERSION_MAJOR);
	ASSERT_EQ(version_check.minor, BASE_UK_VERSION_MINOR);
}
} // gpuDriverTest