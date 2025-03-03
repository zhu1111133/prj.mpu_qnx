/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef GLES_TEXTURE_HPP
#define GLES_TEXTURE_HPP

#include <GLES2/gl2.h>
#include "common.hpp"

GLuint generate_texture(GLint internal_format, GLint format,
		GLenum type, int32_t width, int32_t height, void *buf);
#endif