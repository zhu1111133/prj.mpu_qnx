/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef GPU_SAMPLE_UTILS_HPP
#define GPU_SAMPLE_UTILS_HPP

#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <string>
#include <string_view>
#include <thread>

#include "custom_option_parser.hpp"
#include "file_system.hpp"
#include "gpu_sample_log.hpp"

namespace gpus
{

namespace gpuc
{

class GPUSample
{
public:
	GPUSample(int32_t argc, const char** argv, bool parse_option = true);
	~GPUSample();

	void wait(void);
	bool sampleShouldStop(void);

	CustomOptionParser m_options;
	FileSystem m_filesystem;
	uint32_t m_total_frames;

private:
	void prepareFPSLimit(void);
	void fpsLimitThread(void);

	bool m_fps_thread_run_;
	int32_t m_count_;
	pthread_mutex_t m_fps_mutex_;
	pthread_cond_t m_fps_cond_;
	std::thread m_fps_thread_;
	uint64_t start_time_ms_;
	uint64_t cur_time_ms_;
};

}
}
#endif