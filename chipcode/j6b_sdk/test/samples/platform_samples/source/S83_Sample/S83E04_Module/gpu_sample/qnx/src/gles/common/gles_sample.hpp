/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#pragma once

#include <memory>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include "gles_winsys.hpp"
#include "gpu_sample.hpp"

namespace gpus
{

namespace glesc
{

class GLESSample
{
public:
	enum Status {
		SUCCESS,
		INITIALIZATION_FAILED,
		PRE_DRAW_FAILED,
		ON_DRAW_FAILED,
		POST_DRAW_FAILED,
	};

	GLESSample(int32_t argc, char* argv[], bool sample_utils_initialize = true);
	virtual ~GLESSample();

	virtual Status init();
	virtual void deInit();
	virtual Status preDraw();
	virtual Status onDraw() = 0;
	virtual Status PostDraw();
	virtual Status run();

	gpus::gpuc::GPUSample m_utils;

protected:
	gpus::glesc::EGLScreenWinsys m_winsys_;

private:
	virtual Status initMem() = 0;
	virtual Status initGLES() = 0;
};

std::unique_ptr<GLESSample> createSample(int32_t argc, char* argv[]);

}
}