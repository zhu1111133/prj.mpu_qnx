/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef GLES_SHADER_HPP
#define GLES_SHADER_HPP

#include <GLES2/gl2.h>
#include "common.hpp"

class shader_info {
        public:
        shader_info(GLenum type, const char *filename);
        GLenum type;
        const char *filename;
        GLuint shader;
};

GLuint create_program(shader_info *shaders);

#endif