/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <cstdio>
#include "gles_texture.hpp"

GLuint generate_texture(GLint internal_format, GLint format,
		GLenum type, int32_t width, int32_t height, void *buf)
{
	GLuint textureID = 0;

	glGenTextures(1, &textureID);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureID);
	glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width,
					height, 0, format, type, buf);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureID);

	return textureID;
}