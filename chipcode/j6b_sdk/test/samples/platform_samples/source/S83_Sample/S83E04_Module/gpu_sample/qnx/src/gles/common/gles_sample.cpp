/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "gles_sample.hpp"
namespace gpus
{

namespace glesc
{

GLESSample::GLESSample(int32_t argc, char* argv[], bool sample_utils_initialize)
	: m_utils(argc, const_cast<const char**>(argv), sample_utils_initialize)
	, m_winsys_(m_utils)
{}

GLESSample::~GLESSample()
{
	deInit();
	m_winsys_.deInit();
}

GLESSample::Status GLESSample::init()
{
	if (m_winsys_.init() != gpus::glesc::EGLScreenWinsys::Status::SUCCESS) {
		SAMPLE_LOG_ERROR("Winsys initialization failed");
		return Status::INITIALIZATION_FAILED;
	}

	if (initMem() != SUCCESS) {
		SAMPLE_LOG_ERROR("Mem initialization failed");
		return Status::INITIALIZATION_FAILED;
	}

	if (initGLES() != SUCCESS) {
		SAMPLE_LOG_ERROR("GLES initialization failed");
		return Status::INITIALIZATION_FAILED;
	}

	return Status::SUCCESS;
}

void GLESSample::deInit()
{}

GLESSample::Status GLESSample::run()
{
	m_utils.wait();

	if (preDraw() != SUCCESS) {
		return Status::PRE_DRAW_FAILED;
	}

	if (onDraw() != SUCCESS) {
		return Status::ON_DRAW_FAILED;
	}

	++m_utils.m_total_frames;

	if (PostDraw() != SUCCESS) {
		return Status::POST_DRAW_FAILED;
	}

	return Status::SUCCESS;
}

GLESSample::Status GLESSample::preDraw()
{
	m_winsys_.m_swapchain->preSwap();

	return Status::SUCCESS;
}

GLESSample::Status GLESSample::PostDraw()
{
	m_winsys_.m_swapchain->swap();

	return Status::SUCCESS;
}

}
}

int main(int argc, char* argv[])
{
	std::unique_ptr<gpus::glesc::GLESSample> sample = gpus::glesc::createSample(argc, argv);

	if (sample->init() != gpus::glesc::GLESSample::SUCCESS) {
		std::cerr << "Sample initialization failed." << std::endl;
		return EXIT_FAILURE;
	}

	do {
		if (sample->run() != gpus::glesc::GLESSample::SUCCESS) {
			std::cerr << "Sample run failed." << std::endl;
			return EXIT_FAILURE;
		}
	} while (!sample->m_utils.sampleShouldStop());

	return EXIT_SUCCESS;
}
