/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <iostream>
#include <stdio.h>
#include <stdexcept>
#include "gpu_sample.hpp"

namespace gpus
{

namespace gpuc
{

GPUSample::GPUSample(int32_t argc, const char** argv, bool parse_option)
	: m_options(argc, argv)
	, m_fps_thread_run_(false)
	, m_total_frames(0)
	, m_initialized_(false)
	, m_count_(0)
{
	FileSystem::init(argv[0]);
	start_time_ms_ = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

	m_options.insertOption(
		CustomOptionParser::shared_data(
			new CustomOptionParser::Data("--help",
						     "--help, print help info",
						     CustomOptionParser::DATA_TYPE_NONE))
	);
	m_options.setExitOption("--help");

	m_options.insertOption(
		CustomOptionParser::shared_data(
			new CustomOptionParser::Data("--win_width",
						     "--win_width=<n>, you can set window width by this option, the default value is 1920",
						     CustomOptionParser::DATA_TYPE_INT,
						     1920))
	);
	m_options.insertOption(
		CustomOptionParser::shared_data(
			new CustomOptionParser::Data("--win_height",
						     "--win_height=<n>, you can set window height by this option, the default value is 1080",
						     CustomOptionParser::DATA_TYPE_INT,
						     1080))
	);
	m_options.insertOption(
		CustomOptionParser::shared_data(
			new CustomOptionParser::Data("--dump_image",
						     "--dump_image=[0,1,2],if you want to dump image to a file, set dump_image=1. "
						     "0: no_dump; 1: dump_to_file; 2: dump_to_idu",
						     CustomOptionParser::DATA_TYPE_INT,
						     static_cast<int32_t>(DumpType::DUMP_NO_DUMP)))
	);
	m_options.insertOption(
		CustomOptionParser::shared_data(
			new CustomOptionParser::Data("--benchmark",
						     "--benchmark=<n>, if you want to khow the fps and cpu information, "
						     "set --benchmark=10 for example, then this test will run for 10s, "
						     "information will be printed out after about 10s",
						     CustomOptionParser::DATA_TYPE_INT,
						     10))
	);
	m_options.insertOption(
		CustomOptionParser::shared_data(
			new CustomOptionParser::Data("--max_fps",
						     "--max_fps=<n>, max_fps is used with benchmark, you can set --max_fps=10 for example, "
						     "and the max fps will be limited to about 10, -1 means no limit. the default value is 60",
						     CustomOptionParser::DATA_TYPE_INT,
						     60))
	);
	m_options.insertOption(
		CustomOptionParser::shared_data(
			new CustomOptionParser::Data("--debug_context",
						     "--debug_context=[0,1], if you chose 1, debug context will be enabled.",
						     CustomOptionParser::DATA_TYPE_INT,
						     0))
	);
	m_options.insertOption(
		CustomOptionParser::shared_data(
			new CustomOptionParser::Data("--winsys_out_type",
						     "--winsys_out_type=[0,1],  you can set window sys out type by this option, 0: nv12, 1: rgba8888.",
						     CustomOptionParser::DATA_TYPE_INT,
						     static_cast<int32_t>(WinSysOutType::WIN_OUT_RGBA8888)))
	);

	if (parse_option) {
		m_options.parseOption();
		prepareFPSLimit();
		m_initialized_ = true;
	}
}

void GPUSample::init()
{
	if (!m_initialized_) {
		m_options.parseOption();
		prepareFPSLimit();
		m_initialized_ = true;
	}
}

GPUSample::~GPUSample()
{
	uint64_t execution_time_ms = cur_time_ms_ - start_time_ms_;
	std::ios_base::fmtflags old_fmt_flags;
	int32_t max_info_length = 0;
	struct BenchmarkInfo {
		enum BenchmarkInfoIndex {
			EXECUTION_TIMES,
			TOTAL_FRAMES,
			FPS,
			TOTAL_INFO
		};
		std::string description;
		double val;
	} benchmark_info[BenchmarkInfo::TOTAL_INFO] = {
		{
			"Execution time(s)",
			0.0,
		},
		{
			"Total frames",
			0.0,
		},
		{
			"Fps",
			0.0
		}
	};

	benchmark_info[BenchmarkInfo::EXECUTION_TIMES].val = execution_time_ms / 1000.;
	benchmark_info[BenchmarkInfo::TOTAL_FRAMES].val = m_total_frames;
	benchmark_info[BenchmarkInfo::FPS].val = m_total_frames * 1000. / execution_time_ms;

	for (auto info : benchmark_info) {
		if (max_info_length < info.description.length()) {
			max_info_length = info.description.length();
		}
	}

	old_fmt_flags = std::cerr.setf(std::ios_base::fixed | std::ios_base::right, std::ios_base::floatfield);
	std::cerr.precision(3);
	for (auto info : benchmark_info) {
		std::cerr.width(max_info_length);
		std::cerr << std::left << info.description << ": ";
		std::cerr.width(16);
		std::cerr << std::right << info.val << std::endl;
	}

	std::cerr.setf(std::ios_base::adjustfield, old_fmt_flags);

	if (m_fps_thread_.joinable()) {
		m_fps_thread_run_ = false;

		m_fps_thread_.join();

		pthread_mutex_destroy(&m_fps_mutex_);

		pthread_cond_destroy(&m_fps_cond_);
	}
}

void GPUSample::prepareFPSLimit()
{
	int32_t ret;
	pthread_condattr_t attr;

	if (std::get<std::int32_t>(m_options.getOptionValue("--max_fps").value()) <=0) {
		return;
	}

	m_fps_thread_run_ = true;

	ret = pthread_condattr_init(&attr);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("pthread_condattr_init failed.");
		return;
	}

	ret = pthread_cond_init(&m_fps_cond_, &attr);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("pthread_condattr_setclock failed.");
		return;
	}

	ret = pthread_condattr_destroy(&attr);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("pthread_condattr_setclock failed.");
		return;
	}

	ret = pthread_mutex_init(&m_fps_mutex_, nullptr);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("pthread_condattr_setclock failed.");
		return;
	}

	m_fps_thread_ = std::thread(&GPUSample::fpsLimitThread, this);

}

void GPUSample::fpsLimitThread()
{
	int32_t one_thousand_milliseconds = 1000;

	while (m_fps_thread_run_) {

		std::this_thread::sleep_for(
			std::chrono::milliseconds(
				static_cast<int32_t>(one_thousand_milliseconds /
						     std::get<std::int32_t>(m_options.getOptionValue("--max_fps").value())
			)));

		pthread_mutex_lock(&m_fps_mutex_);

		++m_count_;

		pthread_cond_signal(&m_fps_cond_);

		pthread_mutex_unlock(&m_fps_mutex_);
	}
}

void GPUSample::wait()
{
	if (std::get<std::int32_t>(m_options.getOptionValue("--max_fps").value()) > 0) {
		pthread_mutex_lock(&m_fps_mutex_);

		if (m_count_ <= 0) {
			pthread_cond_wait(&m_fps_cond_, &m_fps_mutex_);
		}
		--m_count_;
		pthread_mutex_unlock(&m_fps_mutex_);
	}
}

bool GPUSample::sampleShouldStop()
{
	int32_t ret;

	if (std::get<std::int32_t>(m_options.getOptionValue("--benchmark").value()) < 0) {
		return false;
	}

	cur_time_ms_ = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

	if (cur_time_ms_ - start_time_ms_ < std::get<std::int32_t>(m_options.getOptionValue("--benchmark").value()) * 1000) {
		return false;
	}

	return true;
}

}
}
