/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef GLES_SHADER_HPP
#define GLES_SHADER_HPP

#include <string>
#include <GLES3/gl32.h>

uint32_t create_program(const char* vertex_path, const char* fragment_path, const char* geometry_path = nullptr,
			const char* tess_control_path = nullptr, const char* tess_eval_path = nullptr,
			const char* compute_path = nullptr);

#endif
