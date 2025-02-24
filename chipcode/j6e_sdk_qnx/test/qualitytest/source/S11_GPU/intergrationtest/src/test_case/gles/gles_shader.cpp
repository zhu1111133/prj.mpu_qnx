/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <sstream>
#include <stdlib.h>
#include <string.h>

#include "gles_shader.hpp"

static std::string get_shader_source_string(const char *ssource_fp)
{
	std::string shader_source;
	std::ifstream shader_source_stream(ssource_fp, std::ios::in);

	if (shader_source_stream.is_open()) {
		std::stringstream sstr;
		sstr << shader_source_stream.rdbuf();
		shader_source = sstr.str();
		shader_source_stream.close();
	} else {
		std::cout << "Failed to open " << ssource_fp <<
			'.' <<"Are you in the right directory?" <<
						std::endl << std::flush;
	}
	return shader_source;
}

shader_info::shader_info(GLenum type, const char *filename)
{
	this -> type = type;
	this -> filename = filename;
	this -> shader = 0;
}

GLuint create_program(shader_info *shaders)
{
	shader_info *entry = shaders;
	const char *source_string;
	GLuint program_id = 0;
	std::string shader_source;
	GLuint shader;
	GLint linked = 0;
	GLsizei log_length = 0;

	if (entry == nullptr) {
		printf("entry == nullptr\n");
		return program_id;
	}

	program_id = glCreateProgram();
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
	if (program_id == 0){
		std::cout << "Could not create program" << std::endl;
		return program_id;
	}
	while (entry -> type != GL_NONE) {
		shader = glCreateShader(entry -> type);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
		entry -> shader = shader;
		shader_source = strlen(entry ->filename) > 40 ?
			entry ->filename : get_shader_source_string
							(entry ->filename);
		if (shader_source.length() <= 0) {
			for (entry = shaders;
				entry -> type != GL_NONE; ++entry) {
				glDeleteShader(entry -> shader);
				entry -> shader = 0;
				ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
			}
			std::cout << "No string in shader file" << std::endl;
			return program_id;
		}
		source_string = shader_source.c_str();
		glShaderSource(shader, 1, &source_string, NULL);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
		glCompileShader(shader);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
		GLint compiled = 0;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
		if (!compiled) {
			glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);
			ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
			std::cout << shader_source << std::endl;
			std::vector<char> shader_compile_log_info(log_length + 1);
			glGetShaderInfoLog(shader, log_length, NULL,
						&shader_compile_log_info[0]);
			printf("%s\n", &shader_compile_log_info[0]);
			ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
		}
		glAttachShader(program_id, shader);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);

		++entry;
	}

	glLinkProgram(program_id);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
	glGetProgramiv(program_id, GL_LINK_STATUS, &linked);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
	if (!linked) {
		glGetProgramiv(program_id, GL_INFO_LOG_LENGTH, &log_length);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
		std::vector<char> program_compile_log_info(log_length + 1);
		glGetProgramInfoLog(program_id, log_length, NULL,
						&program_compile_log_info[0]);
		printf("%s\n", &program_compile_log_info[0]);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, program_id);
	}

	return program_id;
}
