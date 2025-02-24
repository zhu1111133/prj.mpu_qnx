/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gbm/gbm.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <hb_mem_mgr.h>
#include <vector>
#include <algorithm>
#include <climits>
#include <fcntl.h>

#include "common.hpp"
#include "gles_shader.hpp"

namespace extension_api_test
{

const char *hello_triangle_fshader =
	"precision mediump float;\n"
	"void main()\n"
	"{\n"
	"	gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);\n"
	"}\n";

const char *hello_triangle_vshader =
	"attribute vec4 vPosition;\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vPosition;\n"
	"}\n";

const char *instance_draw_fshader =
	"#version 310 es\n"
	"precision mediump float;\n"
	"in vec2 v_texCoord;\n"
	"layout(location = 0) out vec4 outColor;\n"
	"uniform sampler2D s_texture;\n"
	"void main()\n"
	"{\n"
	"	outColor = texture(s_texture, v_texCoord);\n"
	"}\n";

const char *instance_draw_vshader =
	"#version 310 es\n"
	"layout(location = 0) in vec3 a_position;\n"
	"layout(location = 1) in vec2 a_texCoord;\n"
	"\n"
	"out vec2 v_texCoord;\n"
	"\n"
	"uniform vec3 offsets[2];\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vec4(a_position + offsets[gl_InstanceID], 1.0f);\n"
	"	v_texCoord = a_texCoord;\n"
	"}\n";

const char *multisample_fshader =
	"#version 300 es\n"
	"precision mediump float;\n"
	"in vec3 fragmentColor;\n"
	"\n"
	"void main(){\n"
	"	gl_FragColor = vec4(fragmentColor, 1.0);\n"
	"}\n";

const char *multisample_vshader =
	"#version 300 es\n"
	"layout(location = 0) in vec3 vertexPosition_modelspace;\n"
	"layout(location = 1) in vec3 vertexColor;\n"
	"\n"
	"out vec3 fragmentColor;\n"
	"\n"
	"uniform mat4 MVP;\n"
	"\n"
	"void main(){	\n"
	"\n"
	"	// Output position of the vertex, in clip space : MVP * position\n"
	"	gl_Position =  MVP * vec4(vertexPosition_modelspace,1);\n"
	"\n"
	"	// The color of each vertex will be interpolated\n"
	"	// to produce the color of each fragment\n"
	"	fragmentColor = vertexColor;\n"
	"}\n";

const char *occlusion_query_fshader =
	"#version 320 es\n"
	"precision mediump float;\n"
	"in vec4 color_out;\n"
	"layout(location = 0) out vec4 outColor;\n"
	"void main()\n"
	"{\n"
	"	outColor = color_out;\n"
	"}\n";

const char *occlusion_query_vshader =
	"#version 320 es\n"
	"layout(location = 0) in vec4 vPosition;\n"
	"layout(location = 1) in vec4 color_in;\n"
	"out vec4 color_out;\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vPosition;\n"
	"        color_out = color_in;\n"
	"}\n";

const char *tbo_fshader =
	"#version 320 es\n"
	"precision mediump float;\n"
	"in vec4 tbo_color;\n"
	"layout(location = 0) out vec4 outColor;\n"
	"void main()\n"
	"{\n"
	"	outColor = tbo_color;\n"
	"}\n";

const char *tbo_vshader =
	"#version 320 es\n"
	"layout(location = 0) in vec3 a_position;\n"
	"// layout(location = 1) in int tbo_index;\n"
	"layout(location = 1) in float tbo_index;\n"
	"\n"
	"uniform highp samplerBuffer color_tbo;\n"
	"\n"
	"out vec4 tbo_color;\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vec4(a_position, 1.0f);\n"
	"	// tbo_color = texelFetch(color_tbo, tbo_index);\n"
	"        // if(tbo_index == 0){\n"
	"        //         tbo_color = vec4(1.0,   0,   0, 0);\n"
	"        // }else if(tbo_index == 1){\n"
	"        //         tbo_color = vec4(  0, 1.0,   0, 0);\n"
	"        // }else if(tbo_index == 2){\n"
	"        //         tbo_color = vec4(  0,   0, 1.0, 0);\n"
	"        // }else if(tbo_index == 3){\n"
	"        //         tbo_color = vec4(1.0, 1.0,   1, 0);\n"
	"        // }\n"
	"        if(tbo_index <= 0.3){\n"
	"                tbo_color = texelFetch(color_tbo, 0);\n"
	"        }else if(tbo_index > 0.3 && tbo_index <= 0.5){\n"
	"                tbo_color = texelFetch(color_tbo, 1);\n"
	"        }else if(tbo_index > 0.5 && tbo_index <= 0.7){\n"
	"                tbo_color = texelFetch(color_tbo, 2);\n"
	"        }else if(tbo_index > 0.7 && tbo_index <= 0.9){\n"
	"                tbo_color = texelFetch(color_tbo, 3);\n"
	"        }\n"
	"}\n";

const char *tessellation_eshader =
	"#version 310 es\n"
	"#extension GL_EXT_tessellation_shader : require\n"
	"layout (quads, equal_spacing, ccw) in;\n"
	"\n"
	"uniform mat4  MV;\n"
	"uniform mat4  P;\n"
	"\n"
	"#define M_PI		3.14159265358979323846\n"
	"\n"
	"//----------------------------------------------------------------------------\n"
	"\n"
	"float Hanning( vec2 p )\n"
	"{\n"
	"    p -= 0.5; // map unit square to [-.5, .5]\n"
	"\n"
	"    float r = length( p );\n"
	"\n"
	"    r = cos( M_PI * r / 2.0 );\n"
	"    r *= r;\n"
	"\n"
	"    return r;\n"
	"}\n"
	"\n"
	"//----------------------------------------------------------------------------\n"
	"\n"
	"void main()\n"
	"{\n"
	"    float u = gl_TessCoord.x;\n"
	"    float v = gl_TessCoord.y;\n"
	"    vec4 p0 = 1. * gl_in[0].gl_Position;\n"
	"    vec4 p1 = 1. * gl_in[1].gl_Position;\n"
	"    vec4 p2 = 1. * gl_in[2].gl_Position;\n"
	"    vec4 p3 = 1. * gl_in[3].gl_Position;\n"
	"\n"
	"    vec4 pos = v * (u * p0 + (1.0 - u) * p1) + (1.0 - v) * (u * p3 + (1.0 - u) * p2);\n"
	"    pos.z = Hanning(gl_TessCoord.xy);\n"
	"    \n"
	"    gl_Position = P * MV * pos;\n"
	"}\n";

const char *tessellation_cshader =
	"#version 310 es\n"
	"\n"
	"#extension GL_EXT_tessellation_shader : require\n"
	"layout (vertices = 4) out;\n"
	"\n"
	"void main()\n"
	"{\n"
	"    gl_TessLevelInner[0] = 8.0;\n"
	"    gl_TessLevelInner[1] = 8.0;\n"
	"    gl_TessLevelOuter[0] = 4.0;\n"
	"    gl_TessLevelOuter[1] = 4.0;\n"
	"    gl_TessLevelOuter[2] = 4.0;\n"
	"    gl_TessLevelOuter[3] = 4.0;\n"
	"\n"
	"    gl_out[gl_InvocationID].gl_Position = gl_in[gl_InvocationID].gl_Position;\n"
	"}\n";

const char *tessellation_fshader =
	"#version 310 es\n"
	"precision mediump float;\n"
	"out vec4 fColor;\n"
	"\n"
	"void main()\n"
	"{\n"
	"    fColor = (1.0 - gl_FragCoord.z) * vec4( 1.0, 0.0, 1.0, 1.0 );\n"
	"}\n";

const char *tessellation_vshader =
	"#version 310 es\n"
	"precision mediump float;\n"
	"in vec4 vPosition;\n"
	"\n"
	"void main()\n"
	"{\n"
	"    gl_Position = vPosition;\n"
	"}\n";

const char *texture_fshader =
	"#version 300 es\n"
	"precision mediump float;\n"
	"in vec2 v_texCoord;\n"
	"layout(location = 0) out vec4 outColor;\n"
	"uniform sampler2D s_texture;\n"
	"void main()\n"
	"{\n"
	"	outColor = texture(s_texture, v_texCoord);\n"
	"	// outColor = vec4(1.0, 1.0, 1.0, 1.0);\n"
	"}\n";

const char *texture_vshader =
	"#version 300 es\n"
	"layout(location = 0) in vec3 a_position;\n"
	"layout(location = 1) in vec2 a_texCoord;\n"
	"out vec2 v_texCoord;\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vec4(a_position, 1.0f);\n"
	"	v_texCoord = a_texCoord;\n"
	"}\n";

const char *texture_3d_fshader =
	"#version 320 es\n"
	"precision mediump float;\n"
	"in vec3 v_texCoord;\n"
	"layout(location = 0) out vec4 outColor;\n"
	"uniform highp sampler3D s_texture;\n"
	"void main()\n"
	"{\n"
	"	outColor = texture(s_texture, v_texCoord);\n"
	"	// outColor = vec4(1.0, 1.0, 1.0, 1.0);\n"
	"	// outColor = vec4(v_texCoord, 1.0);\n"
	"}\n";

const char *texture_3d_vshader =
	"#version 320 es\n"
	"layout(location = 0) in vec3 a_position;\n"
	"layout(location = 1) in vec3 a_texCoord;\n"
	"out vec3 v_texCoord;\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vec4(a_position, 1.0f);\n"
	"	v_texCoord = a_texCoord;\n"
	"}\n";

class egl_init {
public:
	enum {
		INIT_SUCCESS,
		INIT_FAILED,
		DEFAULT_WINSYS_WIDTH = 10,
		DEFAULT_WINSYS_HEIGHT = 10
	};

	egl_init(int32_t win_w, int32_t win_h);

	virtual int32_t init(void) = 0;
	virtual void de_init(void) = 0;

	bool check_egl_ext_string(std::string extension);

	int32_t win_w;
	int32_t win_h;
	EGLDisplay egl_display;
	EGLConfig egl_config;
	EGLNativeWindowType egl_window;
	EGLContext egl_context;
	EGLSurface egl_surface;
	std::vector<std::string> egl_ext_str;
};

egl_init::egl_init(int32_t win_w, int32_t win_h)
	: win_w			(win_w)
	, win_h			(win_h)
	, egl_display		(EGL_NO_DISPLAY)
	, egl_config		(NULL)
	, egl_window		(NULL)
	, egl_context		(EGL_NO_CONTEXT)
	, egl_surface		(nullptr)
	{}

bool egl_init::check_egl_ext_string(std::string extension)
{
	bool ret = false;

	if (std::find(egl_ext_str.begin(), egl_ext_str.end(), extension) != egl_ext_str.end()) {
		ret = true;
	}

	return ret;
}

class egl_gbm_init : public egl_init {
public:
	//ERROR NUM used by egl_gbm_init
	enum {
		DRM_ERROR,
	};

	egl_gbm_init(int32_t win_w = DEFAULT_WINSYS_WIDTH, int32_t win_h = DEFAULT_WINSYS_HEIGHT);
	~egl_gbm_init(void);
	int32_t init(void);
	void de_init(void);
	int32_t gbm_device_create(void);
	int32_t egl_create_window(void);

	struct gbm_device *gbm_device;
	int32_t drm_fd;
};

egl_gbm_init::egl_gbm_init(int32_t win_w, int32_t win_h)
	: egl_init		(win_w, win_h)
	, gbm_device		(nullptr)
	, drm_fd		(-1)
{
}

egl_gbm_init::~egl_gbm_init(void)
{
}

int32_t egl_gbm_init::init()
{
	int32_t ret = INIT_SUCCESS;
	EGLBoolean res;
	EGLint num_configs;
	std::string extension;

	const EGLint window_config_attribs[] =
	{
		EGL_SURFACE_TYPE,              EGL_WINDOW_BIT,
		EGL_RENDERABLE_TYPE,           EGL_OPENGL_ES2_BIT,
		EGL_COLOR_BUFFER_TYPE,         EGL_YUV_BUFFER_EXT,
		EGL_YUV_SUBSAMPLE_EXT,         EGL_YUV_SUBSAMPLE_4_2_0_EXT,
		EGL_YUV_NUMBER_OF_PLANES_EXT,  2,
		EGL_YUV_ORDER_EXT,             EGL_YUV_ORDER_YVU_EXT,
		EGL_YUV_DEPTH_RANGE_EXT,       EGL_YUV_DEPTH_RANGE_FULL_EXT,
		EGL_YUV_PLANE_BPP_EXT,         EGL_YUV_PLANE_BPP_8_EXT,
		EGL_YUV_CSC_STANDARD_EXT,      EGL_YUV_CSC_STANDARD_709_EXT,
		EGL_NONE
	};

	const EGLint context_attribs[] =
	{
		EGL_CONTEXT_CLIENT_VERSION, 2,
		EGL_NONE
	};

	drm_fd = open(default_drm_device, O_RDWR);
	ASSERT_TRUE_WITH_RETURN_VAL(drm_fd >= 0, -DRM_ERROR);

	ret = gbm_device_create();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -INIT_FAILED);

	egl_display = eglGetPlatformDisplay(EGL_PLATFORM_GBM_KHR, (EGLNativeDisplayType)gbm_device, nullptr);
	ASSERT_TRUE_WITH_RETURN_VAL(egl_display != EGL_NO_DISPLAY, -INIT_FAILED);

	res = eglInitialize(egl_display, NULL, NULL);
	ASSERT_TRUE_WITH_RETURN_VAL(res == EGL_TRUE, -INIT_FAILED);

	res = eglChooseConfig(egl_display, window_config_attribs,
			&egl_config, 1, &num_configs);
	ASSERT_TRUE_WITH_RETURN_VAL(res == EGL_TRUE, -INIT_FAILED);
	ASSERT_TRUE_WITH_RETURN_VAL(num_configs == 1, -INIT_FAILED);

	ret = egl_create_window();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -INIT_FAILED);

	eglBindAPI(EGL_OPENGL_ES_API);
	ASSERT_TRUE_WITH_RETURN_VAL(eglGetError() == EGL_SUCCESS, -INIT_FAILED);
	egl_context = eglCreateContext(egl_display, egl_config,
		EGL_NO_CONTEXT, context_attribs);
	ASSERT_TRUE_WITH_RETURN_VAL(egl_context != EGL_NO_CONTEXT, -INIT_FAILED);

	egl_surface = eglCreateWindowSurface(egl_display,
			egl_config, egl_window, NULL);
	ASSERT_TRUE_WITH_RETURN_VAL(egl_surface != EGL_NO_SURFACE, -INIT_FAILED);

	std::istringstream extensions(std::string(eglQueryString(egl_display, EGL_EXTENSIONS)));
	while (std::getline(extensions, extension, ' ')) {
		egl_ext_str.emplace_back(extension);
	}

	ret = eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -INIT_FAILED);

	return INIT_SUCCESS;
}

void egl_gbm_init::de_init()
{
	EGLBoolean res;

	if (egl_display != EGL_NO_DISPLAY) {
		res = eglMakeCurrent(egl_display, EGL_NO_SURFACE,
					EGL_NO_SURFACE, EGL_NO_CONTEXT);
		CHECK(res == EGL_TRUE);
	}

	if (egl_display != EGL_NO_DISPLAY && egl_context != EGL_NO_CONTEXT) {
		res = eglDestroyContext(egl_display, egl_context);
		CHECK(res == EGL_TRUE);
	}

	if (egl_display != EGL_NO_DISPLAY && egl_surface != EGL_NO_SURFACE) {
		res = eglDestroySurface(egl_display, egl_surface);
		CHECK(res == EGL_TRUE);
	}

	if (egl_display != EGL_NO_DISPLAY) {
		res = eglTerminate(egl_display);
		CHECK(res == EGL_TRUE);
	}

	if (egl_window != NULL)
		gbm_surface_destroy((struct gbm_surface *)egl_window);

	res = eglReleaseThread();
	CHECK(res == EGL_TRUE);

	if (gbm_device) {
		gbm_device_destroy(gbm_device);
	}

	if (drm_fd >= 0) {
		close(drm_fd);
		drm_fd = -1;
	}
}

int32_t egl_gbm_init::gbm_device_create(void)
{
	gbm_device = gbm_create_device(drm_fd);
	ASSERT_TRUE_WITH_RETURN_VAL(gbm_device != nullptr, -INIT_FAILED);
	return INIT_SUCCESS;
}

int32_t egl_gbm_init::egl_create_window(void)
{
	EGLBoolean egl_res;
	EGLint egl_native_id;

	egl_res = eglGetConfigAttrib(egl_display, egl_config,
			EGL_NATIVE_VISUAL_ID, &egl_native_id);
	ASSERT_TRUE_WITH_RETURN_VAL(egl_res == EGL_TRUE, -INIT_FAILED);

	egl_window = (EGLNativeWindowType)gbm_surface_create
		(gbm_device, win_w, win_h, (uint32_t)egl_native_id,
				GBM_BO_USE_SCANOUT | GBM_BO_USE_RENDERING);
	ASSERT_TRUE_WITH_RETURN_VAL(egl_window != NULL, -INIT_FAILED);

	return INIT_SUCCESS;
}

class egl_wayland_init : public egl_init {
	public:
	egl_wayland_init(int32_t win_w = DEFAULT_WINSYS_WIDTH, int32_t win_h = DEFAULT_WINSYS_HEIGHT)
		: egl_init(win_w, win_h)
		{}
	int32_t init(void) {
		std::cout << "This is for wayland test, and has not been implemented. "
			  << "We will finish this in about 5 weeks."
			  << std::endl;
		return -1;
	}

	void de_init(void) {
		std::cout << "This is for wayland test, and has not been implemented. "
			  << "We will finish this in about 5 weeks."
			  << std::endl;
	}
};

namespace blend_test
{
class gles_oes_blend_api_test : public testing::Test, public egl_gbm_init {
	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
	}

	virtual void TearDown() {
		if (programID !=0) {
			glDeleteProgram(programID);
		}
		de_init();
	}
	public:
	GLuint programID = 0;
};

TEST_F(gles_oes_blend_api_test, glBlend_Equation_Func_SeparateiOES) {
	// clang-format off
	GLfloat vVertices[] = {
				0.0f, 0.5f, 0.1f,  0.0f, 1.0f, 0.0f, 0.5f,
				-0.5f, -0.5f, 0.1f,  0.0f, 1.0f, 0.0f, 0.5f,
				0.5f, -0.5f, 0.1f,  0.0f, 1.0f, 0.0f, 0.5f,

				0.0f, 0.8f, 0.0f,  1.0f, 0.0f, 0.0f, 0.5f,
				-0.25f, -0.25f, 0.0f,  1.0f, 0.0f, 0.0f, 0.5f,
				0.25f, -0.25f, 0.0f,  1.0f, 0.0f, 0.0f, 0.5f,
				};
	// clang-format on
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, occlusion_query_vshader},
		{GL_FRAGMENT_SHADER, occlusion_query_fshader},
		{GL_NONE, NULL}
	};
	PFNGLBLENDEQUATIONSEPARATEIOESPROC glBlendEquationSeparateiOES;
	PFNGLBLENDFUNCSEPARATEIOESPROC glBlendFuncSeparateiOES;

	programID = create_program(shaders);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBlendEquationSeparateiOES = (PFNGLBLENDEQUATIONSEPARATEIOESPROC)eglGetProcAddress("glBlendEquationSeparateiOES");
	ASSERT_NE(glBlendEquationSeparateiOES, nullptr);
	glBlendFuncSeparateiOES = (PFNGLBLENDFUNCSEPARATEIOESPROC)eglGetProcAddress("glBlendFuncSeparateiOES");
	ASSERT_NE(glBlendFuncSeparateiOES, nullptr);

	glClearColor(0.0f, 0.0f, 0.4f, 0.5f);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(GLfloat), vVertices);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(GLfloat), &vVertices[3]);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glDrawArrays(GL_TRIANGLES, 0, 3);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnable(GL_BLEND);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBlendEquationSeparateiOES(0, GL_MIN, GL_MIN);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBlendFuncSeparateiOES(0, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ZERO);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glDrawArrays(GL_TRIANGLES, 3, 3);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

TEST_F(gles_oes_blend_api_test, glBlend_Equation_Func_iOES) {
	// clang-format off
	GLfloat vVertices[] = {
				0.0f, 0.5f, 0.1f,  0.0f, 1.0f, 0.0f, 0.5f,
				-0.5f, -0.5f, 0.1f,  0.0f, 1.0f, 0.0f, 0.5f,
				0.5f, -0.5f, 0.1f,  0.0f, 1.0f, 0.0f, 0.5f,

				0.0f, 0.8f, 0.0f,  1.0f, 0.0f, 0.0f, 0.5f,
				-0.25f, -0.25f, 0.0f,  1.0f, 0.0f, 0.0f, 0.5f,
				0.25f, -0.25f, 0.0f,  1.0f, 0.0f, 0.0f, 0.5f,
				};
	// clang-format on
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, occlusion_query_vshader},
		{GL_FRAGMENT_SHADER, occlusion_query_fshader},
		{GL_NONE, NULL}
	};
	GLboolean blend_test_state = GL_FALSE;
	PFNGLISENABLEDIOESPROC glIsEnablediOES;
	PFNGLBLENDEQUATIONIOESPROC glBlendEquationiOES;
	PFNGLBLENDFUNCIOESPROC glBlendFunciOES;

	programID = create_program(shaders);
	glIsEnablediOES = (PFNGLISENABLEDIOESPROC)eglGetProcAddress("glIsEnablediOES");
	ASSERT_NE(glIsEnablediOES, nullptr);
	glBlendEquationiOES = (PFNGLBLENDEQUATIONIOESPROC)eglGetProcAddress("glBlendEquationiOES");
	ASSERT_NE(glBlendEquationiOES, nullptr);
	glBlendFunciOES = (PFNGLBLENDFUNCIOESPROC)eglGetProcAddress("glBlendFunciOES");
	ASSERT_NE(glBlendFunciOES, nullptr);
	glClearColor(0.0f, 0.0f, 0.4f, 0.5f);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(GLfloat), vVertices);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(GLfloat), &vVertices[3]);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glDrawArrays(GL_TRIANGLES, 0, 3);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	blend_test_state = glIsEnablediOES(GL_BLEND, 0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	EXPECT_EQ(blend_test_state, GL_FALSE);
	glEnable(GL_BLEND);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	blend_test_state = glIsEnablediOES(GL_BLEND, 0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	EXPECT_EQ(blend_test_state, GL_TRUE);

	glBlendEquationiOES(0, GL_MIN);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glBlendFunciOES(0, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glDrawArrays(GL_TRIANGLES, 3, 3);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

TEST_F(gles_oes_blend_api_test, gl_Enable_Disable_iOES) {
	PFNGLENABLEIOESPROC glEnableiOES = (PFNGLENABLEIOESPROC)eglGetProcAddress("glEnableiOES");
	PFNGLDISABLEIOESPROC glDisableiOES = (PFNGLDISABLEIOESPROC)eglGetProcAddress("glDisableiOES");

	ASSERT_NE(glEnableiOES, nullptr);
	ASSERT_NE(glDisableiOES, nullptr);

	glEnableiOES(GL_BLEND, 0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glDisableiOES(GL_BLEND, -1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_VALUE);

	glDisableiOES(GL_DITHER, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);

	glDisableiOES(GL_DITHER, -1);
	EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);

	glDisableiOES(GL_BLEND, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

TEST_F(gles_oes_blend_api_test, glIsEnablediOES) {
	PFNGLENABLEIOESPROC glEnableiOES = (PFNGLENABLEIOESPROC)eglGetProcAddress("glEnableiOES");
	PFNGLISENABLEDIOESPROC glIsEnablediOES = (PFNGLISENABLEDIOESPROC)eglGetProcAddress("glIsEnablediOES");
	GLboolean isenabled_result = glIsEnablediOES(GL_BLEND, 0);

	ASSERT_NE(glEnableiOES, nullptr);
	ASSERT_NE(glIsEnablediOES, nullptr);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	EXPECT_EQ(isenabled_result, GL_FALSE);

	isenabled_result = glIsEnablediOES(GL_BLEND, -1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_VALUE);

	isenabled_result = glIsEnablediOES(GL_DITHER, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);

	isenabled_result = glIsEnablediOES(GL_DITHER, -1);
	EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);

	glEnableiOES(GL_BLEND, 0);
	isenabled_result = glIsEnablediOES(GL_BLEND, 0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	EXPECT_EQ(isenabled_result, GL_TRUE);

	isenabled_result = glIsEnablediOES(GL_BLEND, -1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_VALUE);

	isenabled_result = glIsEnablediOES(GL_DITHER, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);

	isenabled_result = glIsEnablediOES(GL_DITHER, -1);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
}

class gles_oes_blend_api_2p_testp : public testing::TestWithParam<::std::tuple<int32_t, int32_t>>, public egl_gbm_init {
	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
	}

	virtual void TearDown() {
		de_init();
	}
};

INSTANTIATE_TEST_SUITE_P(step_for_enable_blend, gles_oes_blend_api_2p_testp,
			 testing::Combine(testing::Values(GL_BLEND, GL_DITHER),
			 testing::Values(0, GL_MAX_DRAW_BUFFERS_EXT)));
TEST_P(gles_oes_blend_api_2p_testp, glEnableiOES) {
	int32_t enabled_test, framebuffer;
	PFNGLENABLEIOESPROC glEnableiOES = (PFNGLENABLEIOESPROC)eglGetProcAddress("glEnableiOES");
	PFNGLDISABLEIOESPROC glDisableiOES = (PFNGLDISABLEIOESPROC)eglGetProcAddress("glDisableiOES");

	ASSERT_NE(glEnableiOES, nullptr);
	ASSERT_NE(glDisableiOES, nullptr);
	std::tie(enabled_test, framebuffer) = GetParam();
	glEnableiOES(enabled_test, framebuffer);
	if (GL_BLEND == enabled_test && 0 == framebuffer) {
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	} else if (GL_BLEND == enabled_test && GL_MAX_DRAW_BUFFERS_EXT <= framebuffer) {
		EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_VALUE);
	} else if (GL_BLEND != enabled_test) {
		EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
	}
}

class gles_oes_blend_api_3p_testp : public testing::TestWithParam<::std::tuple<GLuint, GLenum, GLenum>>, public egl_gbm_init {
	protected:
	void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
	}
	void TearDown() {
		de_init();
	}
};

INSTANTIATE_TEST_SUITE_P(step_for_blend_equation_func_set, gles_oes_blend_api_3p_testp,
			 testing::Combine(testing::Values(0, GL_MAX_DRAW_BUFFERS_EXT),
			 testing::Values(GL_MIN, GL_ACTIVE_PROGRAM_EXT),
			 testing::Values(GL_ONE_MINUS_SRC_ALPHA, GL_ACTIVE_PROGRAM_EXT)));
TEST_P(gles_oes_blend_api_3p_testp, glBlend_EquationSeparate_Equation_FuncSeparate_Func_iOES) {
	GLuint framebuffer = 0;
	GLenum blend_equation = 0;
	GLenum blend_func = 0;
	PFNGLBLENDEQUATIONSEPARATEIOESPROC glBlendEquationSeparateiOES =
		(PFNGLBLENDEQUATIONSEPARATEIOESPROC)eglGetProcAddress("glBlendEquationSeparateiOES");
	PFNGLBLENDEQUATIONIOESPROC glBlendEquationiOES =
		(PFNGLBLENDEQUATIONIOESPROC)eglGetProcAddress("glBlendEquationiOES");
	PFNGLBLENDFUNCSEPARATEIOESPROC glBlendFuncSeparateiOES =
		(PFNGLBLENDFUNCSEPARATEIOESPROC)eglGetProcAddress("glBlendFuncSeparateiOES");
	PFNGLBLENDFUNCIOESPROC glBlendFunciOES =
		(PFNGLBLENDFUNCIOESPROC)eglGetProcAddress("glBlendFunciOES");

	ASSERT_FALSE(nullptr == glBlendEquationSeparateiOES ||
		     nullptr == glBlendEquationiOES ||
		     nullptr == glBlendFuncSeparateiOES ||
		     nullptr == glBlendFunciOES);

	glEnable(GL_BLEND);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	std::tie(framebuffer, blend_equation, blend_func) = GetParam();
	glBlendEquationSeparateiOES(framebuffer, blend_equation, blend_equation);
	if (0 == framebuffer) {
		if (GL_MIN == blend_equation) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		} else {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
		}
	} else {
		if (GL_MIN == blend_equation) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_VALUE);
		} else {
			EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
		}
	}

	glBlendEquationiOES(framebuffer, blend_equation);
	if (0 == framebuffer) {
		if (GL_MIN == blend_equation) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		} else {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
		}
	} else {
		if (GL_MIN == blend_equation) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_VALUE);
		} else {
			EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
		}
	}

	glBlendFuncSeparateiOES(framebuffer, blend_func, blend_func, blend_func, blend_func);
	if (0 == framebuffer) {
		if (GL_ONE_MINUS_SRC_ALPHA == blend_func) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		} else {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
		}
	} else {
		if (GL_ONE_MINUS_SRC_ALPHA == blend_func) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_VALUE);
		} else {
			EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
		}
	}

	glBlendFunciOES(framebuffer, blend_func, blend_func);
	if (0 == framebuffer) {
		if (GL_ONE_MINUS_SRC_ALPHA == blend_func) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		} else {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
		}
	} else {
		if (GL_ONE_MINUS_SRC_ALPHA == blend_func) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_VALUE);
		} else {
			EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
		}
	}
}

} // namespace blend_test

namespace buffer_test
{

class gles_oes_buffer_api_test : public egl_gbm_init, public ::testing::Test {
	public:
	PFNGLMAPBUFFEROESPROC glMapBufferOES;
	PFNGLUNMAPBUFFEROESPROC glUnmapBufferOES;
	PFNGLGETBUFFERPOINTERVOESPROC glGetBufferPointervOES;

	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
		glMapBufferOES = (PFNGLMAPBUFFEROESPROC)eglGetProcAddress("glGenVertexArraysOES");
		glUnmapBufferOES = (PFNGLUNMAPBUFFEROESPROC)eglGetProcAddress("glIsVertexArrayOES");
		glGetBufferPointervOES = (PFNGLGETBUFFERPOINTERVOESPROC)eglGetProcAddress("glBindVertexArrayOES");
		ASSERT_NE(glMapBufferOES, nullptr);
		ASSERT_NE(glUnmapBufferOES, nullptr);
		ASSERT_NE(glGetBufferPointervOES, nullptr);
	}
	virtual void TearDown() {
		de_init();
	}
};

TEST_F(gles_oes_buffer_api_test, glUnmapBufferOES) {
	GLfloat *user_buffer;
	GLfloat *tmp_point;
	GLfloat t_vVertices[] = {0.0f, 0.5f, 0.0f};
	GLuint array_length = sizeof(t_vVertices) / sizeof(GLfloat);
	GLuint buffer_test;

	glGenBuffers(1, &buffer_test);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindBuffer(GL_ARRAY_BUFFER, buffer_test);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBufferData(GL_ARRAY_BUFFER, sizeof(t_vVertices), t_vVertices, GL_DYNAMIC_DRAW);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	tmp_point = (GLfloat *)glMapBufferRange(GL_ARRAY_BUFFER, 0, sizeof(t_vVertices), GL_MAP_READ_BIT);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	EXPECT_NE(tmp_point, nullptr);

	user_buffer = new GLfloat[array_length];
	ASSERT_NE(user_buffer, nullptr);
	memcpy(user_buffer, tmp_point, sizeof(t_vVertices));
	for (uint32_t i = 0; i < array_length; ++i) {
		EXPECT_EQ(t_vVertices[i], user_buffer[i]);
	}

	delete[] user_buffer;
	user_buffer = nullptr;
	glGetBufferPointerv(GL_ARRAY_BUFFER, GL_BUFFER_MAP_POINTER_OES, (void **)(&user_buffer));
	EXPECT_NE(user_buffer, nullptr);
	for (uint32_t i = 0; i < array_length; ++i) {
		EXPECT_EQ(t_vVertices[i], user_buffer[i]);
	}
	glUnmapBufferOES(GL_ARRAY_BUFFER);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

class gles_oes_image_copy_api_test : public egl_gbm_init, public testing::Test {
	public:
	GLuint programID = 0;
	GLuint textureId = 0;
	GLuint texture_copy = 0;
	PFNGLCOPYIMAGESUBDATAOESPROC glCopyImageSubDataOES;
	PFNGLCOPYTEXSUBIMAGE3DOESPROC glCopyTexSubImage3DOES;

	protected:
	virtual void SetUp() {
		shader_info shaders[] = {
			{GL_VERTEX_SHADER, texture_vshader},
			{GL_FRAGMENT_SHADER, texture_fshader},
			{GL_NONE, NULL}
		};

		ASSERT_EQ(init(), INIT_SUCCESS);
		glCopyImageSubDataOES = (PFNGLCOPYIMAGESUBDATAOESPROC)eglGetProcAddress("glCopyImageSubDataOES");
		glCopyTexSubImage3DOES = (PFNGLCOPYTEXSUBIMAGE3DOESPROC)eglGetProcAddress("glCopyTexSubImage3DOES");
		programID = create_program(shaders);
		ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		ASSERT_NE(glCopyImageSubDataOES, nullptr);
		ASSERT_NE(glCopyTexSubImage3DOES, nullptr);
	}
	virtual void TearDown() {
		if (programID != 0) {
			glDeleteProgram(programID);
		}
		if (textureId != 0) {
			glDeleteTextures(1, &textureId);
		}
		if (texture_copy != 0) {
			glDeleteTextures(1, &texture_copy);
		}
		de_init();
	}
};

TEST_F(gles_oes_image_copy_api_test, glCopyImageSubDataOES) {
	// 2x2 Image, 3 bytes per pixel (R, G, B)
	GLubyte pixels[4 * 3] =
		{
			255, 0, 0,  // Red
			0, 255, 0,  // Green
			0, 0, 255,  // Blue
			255, 255, 0 // Yellow
		};
	GLfloat borderColor[4] = {0.5f, 0.5f, 0.5f, 0.5f};
	GLfloat vVertices[] = {
		-0.5f, 0.5f, 0.0f, 0.0f, 1.5f,  // Position 0 TexCoord 0
		-0.7f, -0.7f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
		0.5f, -0.5f, 0.0f, 1.5f, 0.0f,  // Position 2 TexCoord 2
		0.7f, 0.7f, 0.0f, 1.5f, 1.5f    // Position4 TexCoord 3
	};
	GLushort indices[] = {0, 1, 2, 0, 2, 3};
	GLint samplerLoc;

	// Use tightly packed data
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	// Generate a texture object
	glGenTextures(1, &textureId);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	// Bind the texture object
	glBindTexture(GL_TEXTURE_2D, textureId);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	// Load the texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	// Set the filtering mode//GL_NEAREST//GL_LINEAR
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glGenTextures(1, &texture_copy);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D, texture_copy);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glCopyImageSubDataOES(textureId, GL_TEXTURE_2D, 0, 0, 0, 0,
			      texture_copy, GL_TEXTURE_2D, 0, 0, 0, 0,
			      2, 2, 1);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR_OES, borderColor);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glClear(GL_COLOR_BUFFER_BIT);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), vVertices);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), &vVertices[3]);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glActiveTexture(GL_TEXTURE0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D, texture_copy);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	samplerLoc = glGetUniformLocation(programID, "s_texture");
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} //namespace buffer_test

namespace color_mask_test
{
class gles_oes_cmask_api_test : public egl_gbm_init, public ::testing::Test {
	public:
	GLuint programID;
	PFNGLCOLORMASKIOESPROC glColorMaskiOES;

	protected:
	virtual void SetUp() {
		shader_info shaders[] = {
			{GL_VERTEX_SHADER, hello_triangle_vshader},
			{GL_FRAGMENT_SHADER, hello_triangle_fshader},
			{GL_NONE, NULL}
		};

		ASSERT_EQ(init(), INIT_SUCCESS);
		glColorMaskiOES = (PFNGLCOLORMASKIOESPROC)eglGetProcAddress("glColorMaskiOES");
		ASSERT_NE(glColorMaskiOES, nullptr);
		programID = create_program(shaders);
		ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	}

	virtual void TearDown() {
		if (programID != 0) {
			glDeleteProgram(programID);
		}
		de_init();
	}
};

TEST_F(gles_oes_cmask_api_test, glColorMaskiOES) {
	glColorMaskiOES(0, GL_TRUE, GL_TRUE, GL_FALSE, GL_FALSE);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(0.4f, 0.4f, 0.4f, 0.0f);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace color_mask_test

namespace compressed_texture_test
{
typedef struct compressed_formats_info {
	GLenum format;
	bool has_srgb;
	bool has_alpha;
	GLubyte const *data;
	GLubyte color[4];
	float epsilon;
} compressed_formats_info;

static const GLubyte r11_eac_2x2_data[] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
static const GLubyte r11_eac_2x2x2_data[] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
					     0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
compressed_formats_info r11_eac = {
	GL_COMPRESSED_R11_EAC,
	false,
	false,
	r11_eac_2x2_data,
	{0x4C, 0x00, 0x00, 0xFF},
	1.0e-5f,
};

class gles_oes_compressed_tex_api : public egl_gbm_init, public ::testing::Test {
	public:
	GLuint programID = 0;
	GLuint textureID = 0;
	GLuint tex_3d = 0;
	PFNGLCOMPRESSEDTEXIMAGE3DOESPROC glCompressedTexImage3DOES;
	PFNGLCOMPRESSEDTEXSUBIMAGE3DOESPROC glCompressedTexSubImage3DOES;
	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
		glCompressedTexImage3DOES =
			(PFNGLCOMPRESSEDTEXIMAGE3DOESPROC)eglGetProcAddress("glCompressedTexImage3DOES");
		ASSERT_NE(glCompressedTexImage3DOES, nullptr);
		glCompressedTexSubImage3DOES =
			(PFNGLCOMPRESSEDTEXSUBIMAGE3DOESPROC)eglGetProcAddress("glCompressedTexSubImage3DOES");
		ASSERT_NE(glCompressedTexSubImage3DOES, nullptr);
	}

	virtual void TearDown() {
		if (programID != 0) {
			glDeleteProgram(programID);
		}
		if (textureID != 0) {
			glDeleteTextures(1, &textureID);
		}
		if (tex_3d != 0) {
			glDeleteTextures(1, &tex_3d);
		}
		de_init();
	}
};

TEST_F(gles_oes_compressed_tex_api, glCompressedTexImage2D) {
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, texture_vshader},
		{GL_FRAGMENT_SHADER, texture_fshader},
		{GL_NONE, NULL}
	};
	GLint samplerLoc = -1;
	GLsizei width = 2;
	GLsizei height = 2;
	GLfloat vVertices[] = {
		-0.5f, 0.5f, 0.0f, 0.0f, 1.5f,  // Position 0 TexCoord 0
		-0.7f, -0.7f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
		0.5f, -0.5f, 0.0f, 1.5f, 0.0f,  // Position 2 TexCoord 2
		0.7f, 0.7f, 0.0f, 1.5f, 1.5f    // Position4 TexCoord 3
	};
	GLuint quad_vb;

	glUseProgram(programID);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	programID = create_program(shaders);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	ASSERT_TRUE(samplerLoc >= 0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenTextures(1, &textureID);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D, textureID);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glCompressedTexImage2D(GL_TEXTURE_2D, 0, r11_eac.format, width, height, 0, 8, r11_eac.data);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenBuffers(1, &quad_vb);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindBuffer(GL_ARRAY_BUFFER, quad_vb);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vVertices), vVertices, GL_STATIC_DRAW);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), 0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void *)(3 * sizeof(GLfloat)));
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(0.4f, 0.4f, 0.4f, 0.0f);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

TEST_F(gles_oes_compressed_tex_api, glCompressedTexImage3DOES) {
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, texture_3d_vshader},
		{GL_FRAGMENT_SHADER, texture_3d_fshader},
		{GL_NONE, NULL}
	};
	GLfloat vVertices[] = {
		-0.75f, -0.35f, 0.0f, 0.0f, 1.5f, 0.0f,
		-1.00f, -1.00f, 0.0f, 0.0f, 0.0f, 0.0f,
		-0.35f, -0.75f, 0.0f, 1.5f, 0.0f, 0.0f,
		0.00f, 0.00f, 0.0f, 1.5f, 1.5f, 0.0f,

		0.35f, 0.75f, 0.0f, 0.0f, 1.5f, 0.5f,
		0.00f, 0.00f, 0.0f, 0.0f, 0.0f, 0.5f,
		0.75f, 0.35f, 0.0f, 1.5f, 0.0f, 0.5f,
		1.00f, 1.00f, 0.0f, 1.5f, 1.5f, 0.5f};
	GLint samplerLoc = -1;

	programID = create_program(shaders);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	ASSERT_TRUE(samplerLoc >= 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenTextures(1, &tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D_ARRAY, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glCompressedTexImage3DOES(GL_TEXTURE_2D_ARRAY, 0, r11_eac.format, 2, 2, 2, 0, 16, r11_eac_2x2x2_data);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);

	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), vVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), &vVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D_ARRAY, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glClearColor(0.4f, 0.4f, 0.4f, 0.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

TEST_F(gles_oes_compressed_tex_api, glCompressedTex_Image_SubImage_3DOES) {
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, texture_3d_vshader},
		{GL_FRAGMENT_SHADER, texture_3d_fshader},
		{GL_NONE, NULL}
	};
	GLfloat vVertices[] = {
		-0.75f, -0.35f, 0.0f, 0.0f, 1.5f, 0.0f,
		-1.00f, -1.00f, 0.0f, 0.0f, 0.0f, 0.0f,
		-0.35f, -0.75f, 0.0f, 1.5f, 0.0f, 0.0f,
		0.00f, 0.00f, 0.0f, 1.5f, 1.5f, 0.0f,

		0.35f, 0.75f, 0.0f, 0.0f, 1.5f, 0.5f,
		0.00f, 0.00f, 0.0f, 0.0f, 0.0f, 0.5f,
		0.75f, 0.35f, 0.0f, 1.5f, 0.0f, 0.5f,
		1.00f, 1.00f, 0.0f, 1.5f, 1.5f, 0.5f};
	GLint samplerLoc;
	GLushort indices[] = {0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7};

	programID = create_program(shaders);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenTextures(1, &tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D_ARRAY, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glCompressedTexImage3DOES(GL_TEXTURE_2D_ARRAY, 0, r11_eac.format, 2, 2, 2, 0, 16, nullptr);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
	glCompressedTexSubImage3DOES(GL_TEXTURE_2D_ARRAY, 0, 0, 0, 0, 2, 2, 1, r11_eac.format, 8, r11_eac_2x2_data);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), vVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), &vVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D_ARRAY, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glClearColor(0.4f, 0.4f, 0.4f, 0.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace compressed_texture_test

namespace draw_elements_test
{
class gles_oes_draw_fun : public egl_gbm_init, public ::testing::Test{
	public:
	enum {
		SUCCESS,
		INIT_FAILED,
		RUN_FAILED
	};

	int32_t CreateTexture2D(void) {
		// 2x2 Image, 3 bytes per pixel (R, G, B)
		GLubyte pixels[4 * 3] =
			{
				255, 0, 0,  // Red
				0, 255, 0,  // Green
				0, 0, 255,  // Blue
				255, 255, 0 // Yellow
			};

		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
		glGenTextures(1, &textureId);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
		glBindTexture(GL_TEXTURE_2D, textureId);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);

		return SUCCESS;
	}

	protected:
	virtual void SetUp() {
		mvVertices = nullptr;
		mindices = nullptr;
		ASSERT_EQ(init(), INIT_SUCCESS);
		glDrawElementsBaseVertexOES = (PFNGLDRAWELEMENTSBASEVERTEXOESPROC)eglGetProcAddress("glDrawElementsBaseVertexOES");
		ASSERT_FALSE(nullptr == glDrawElementsBaseVertexOES);
		glDrawRangeElementsBaseVertexOES = (PFNGLDRAWRANGEELEMENTSBASEVERTEXOESPROC)eglGetProcAddress("glDrawRangeElementsBaseVertexOES");
		ASSERT_FALSE(nullptr == glDrawRangeElementsBaseVertexOES);
		glDrawElementsInstancedBaseVertexOES = (PFNGLDRAWELEMENTSINSTANCEDBASEVERTEXOESPROC)eglGetProcAddress("glDrawElementsInstancedBaseVertexOES");
		ASSERT_FALSE(nullptr == glDrawElementsInstancedBaseVertexOES);
	}
	virtual void TearDown() {
		if (programID != 0) {
			glDeleteProgram(programID);
		}
		if (textureId != 0) {
			glDeleteTextures(1, &textureId);
		}
		if (mvVertices) {
			delete[] mvVertices;
		}
		if (mindices) {
			delete[] mindices;
		}
		de_init();
	}

	GLfloat *mvVertices;
	GLushort *mindices;
	GLuint programID = 0;
	GLuint textureId = 0;

	PFNGLDRAWELEMENTSBASEVERTEXOESPROC glDrawElementsBaseVertexOES;
	PFNGLDRAWRANGEELEMENTSBASEVERTEXOESPROC glDrawRangeElementsBaseVertexOES;
	PFNGLDRAWELEMENTSINSTANCEDBASEVERTEXOESPROC glDrawElementsInstancedBaseVertexOES;

	std::string vshader_location;
	std::string fshader_location;
};

TEST_F(gles_oes_draw_fun, glDrawElementsBaseVertexOES) {
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, texture_vshader},
		{GL_FRAGMENT_SHADER, texture_fshader},
		{GL_NONE, NULL}
	};
	GLint samplerLoc;
	GLfloat vVertices[] = {
		-0.50f, 0.50f, 0.0f, -0.5f, -0.5f, // Position 0, TexCoord 0
		-0.50f, 0.25f, 0.0f, -0.5f, 1.5f,  // Position 1, TexCoord 1
		-0.25f, 0.25f, 0.0f, 1.5f, 1.5f,   // Position 2, TexCoord 2
		-0.25f, 0.50f, 0.0f, 1.5f, -0.5f,  // Position 3, TexCoord 3

		0.25f, -0.25f, 0.0f, -0.5f, -0.5f, // Position 4, TexCoord 4
		0.25f, -0.50f, 0.0f, -0.5f, 1.5f,  // Position 5, TexCoord 5
		0.50f, -0.50f, 0.0f, 1.5f, 1.5f,   // Position 6, TexCoord 6
		0.50f, -0.25f, 0.0f, 1.5f, -0.5f   // Position 7, TexCoord 7
	};
	GLushort indices[] = {0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7};

	programID = create_program(shaders);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	mvVertices = new GLfloat[sizeof(vVertices) / sizeof(GLfloat)];
	ASSERT_NE(mvVertices, nullptr);
	memcpy(mvVertices, vVertices, sizeof(vVertices));
	mindices = new GLushort[sizeof(indices) / sizeof(GLushort)];
	ASSERT_NE(mvVertices, nullptr);
	memcpy(mindices, indices, sizeof(indices));
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), mvVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), &mvVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(CreateTexture2D(), SUCCESS);

	glBindTexture(GL_TEXTURE_2D, textureId);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glDrawElementsBaseVertexOES(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, mindices, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace draw_elements_test

namespace egl_dma_test
{
class egl_dma_ext_api_test : public egl_gbm_init, public ::testing::Test {
	public:
	egl_dma_ext_api_test(void) :
		eglQueryDmaBufFormatsEXT(nullptr),
		eglQueryDmaBufModifiersEXT(nullptr)
		{}

	protected:
	virtual void SetUp() {
		init();
		eglQueryDmaBufFormatsEXT = (PFNEGLQUERYDMABUFFORMATSEXTPROC)eglGetProcAddress("eglQueryDmaBufFormatsEXT");
		eglQueryDmaBufModifiersEXT = (PFNEGLQUERYDMABUFMODIFIERSEXTPROC)eglGetProcAddress("eglQueryDmaBufModifiersEXT");
		ASSERT_NE(eglQueryDmaBufFormatsEXT, nullptr);
		ASSERT_NE(eglQueryDmaBufModifiersEXT, nullptr);
	}
	virtual void TearDown() {
		de_init();
	}

	public:
	PFNEGLQUERYDMABUFFORMATSEXTPROC eglQueryDmaBufFormatsEXT;
	PFNEGLQUERYDMABUFMODIFIERSEXTPROC eglQueryDmaBufModifiersEXT;
};

TEST_F(egl_dma_ext_api_test, eglQueryDmaBuf_Formats_Modifiers_EXT) {
	EGLint num_formats = 0;
	eglQueryDmaBufFormatsEXT(egl_display, 0, nullptr, &num_formats);
	EXPECT_EQ(eglGetError(), EGL_SUCCESS);
	EXPECT_GT(num_formats, 0);

	std::unique_ptr<EGLint *> formats = std::make_unique<EGLint *>(new EGLint[num_formats]);
	EXPECT_EQ((const int32_t)eglQueryDmaBufFormatsEXT(egl_display, num_formats, *(formats.get()), &num_formats), EGL_TRUE);
	EXPECT_EQ((const int32_t)eglGetError(), EGL_SUCCESS);
	EXPECT_GT(num_formats, 0);
}
} // namespace egl_dma_test

namespace egl_swap_with_damage_test
{
class egl_swap_with_damage_ext_api_test : public egl_wayland_init, public ::testing::Test {
	public:
	egl_swap_with_damage_ext_api_test(void) :
		eglSwapBuffersWithDamageEXT(nullptr)
		{}

	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
		EXPECT_EQ(check_egl_ext_string("EGL_EXT_swap_buffers_with_damage"), true);
		eglSwapBuffersWithDamageEXT =
			(PFNEGLSWAPBUFFERSWITHDAMAGEEXTPROC)eglGetProcAddress("eglSwapBuffersWithDamageEXT");
		ASSERT_NE(eglSwapBuffersWithDamageEXT, nullptr);
	}
	virtual void TearDown() {
		de_init();
	}

	public:
	PFNEGLSWAPBUFFERSWITHDAMAGEEXTPROC eglSwapBuffersWithDamageEXT;
};

TEST_F(egl_swap_with_damage_ext_api_test, eglSwapBuffersWithDamageEXT) {
	std::vector<EGLint> damage_region = {0, 0, 100, 100, 200, 200, 200, 200};
	glClearColor(0.4f, 0.4f, 0.4f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(eglSwapBuffersWithDamageEXT(egl_display, egl_surface, nullptr, 0), (const uint32_t)EGL_TRUE);
	EXPECT_EQ(eglGetError(), (const int32_t)EGL_SUCCESS);

	glClearColor(0.4f, 1.0f, 0.4f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	EXPECT_EQ(eglSwapBuffersWithDamageEXT(egl_display, egl_surface, &damage_region[0],
		  (EGLint)damage_region.size() / 4),
		  (const uint32_t)EGL_TRUE);
	EXPECT_EQ(eglGetError(), (const int32_t)EGL_SUCCESS);
}
} // namespace egl_swap_with_damage_test

namespace ftexture_test
{
class gles_oes_framebuffer_tex_api : public egl_gbm_init, public ::testing::Test {
	public:
	GLuint scene_programID = 0;
	GLuint screan_programID = 0;
	GLuint scene_vao = 0;
	GLuint screan_vao = 0;
	GLuint tri_vb = 0;
	GLuint quad_vb = 0;
	GLuint framebuffer = 0;
	GLuint texColorBuffer = 0;
	GLuint test_texture = 0;
	PFNGLFRAMEBUFFERTEXTUREOESPROC glFramebufferTextureOES;

	GLuint get_program_id(GLboolean scene) {
		shader_info scene_shaders[] = {
			{GL_VERTEX_SHADER, hello_triangle_vshader},
			{GL_FRAGMENT_SHADER, hello_triangle_fshader},
			{GL_NONE, NULL}
		};
		shader_info screan_shaders[] = {
			{GL_VERTEX_SHADER, texture_vshader},
			{GL_FRAGMENT_SHADER, texture_fshader},
			{GL_NONE, NULL}
		};
		GLuint program_id;

		if (GL_TRUE == scene) {
			if (0 == scene_programID) {
				scene_programID = create_program(scene_shaders);
			}
			program_id = scene_programID;
		} else {
			if (0 == screan_programID) {
				screan_programID = create_program(screan_shaders);
			}
			program_id = screan_programID;
		}
		return program_id;
	}

	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
		glFramebufferTextureOES =
			(PFNGLFRAMEBUFFERTEXTUREOESPROC)eglGetProcAddress("glFramebufferTextureOES");
	}
	virtual void TearDown() {
		if (scene_programID != 0) {
			glDeleteProgram(scene_programID);
		}
		if (screan_programID != 0) {
			glDeleteProgram(screan_programID);
		}
		if (scene_vao != 0) {
			glDeleteVertexArrays(1, &scene_vao);
		}
		if (screan_vao != 0) {
			glDeleteVertexArrays(1, &screan_vao);
		}
		if (tri_vb != 0) {
			glDeleteBuffers(1, &tri_vb);
		}
		if (quad_vb != 0) {
			glDeleteBuffers(1, &quad_vb);
		}
		if (framebuffer != 0) {
			glDeleteFramebuffers(1, &framebuffer);
		}
		if (texColorBuffer != 0) {
			glDeleteTextures(1, &texColorBuffer);
		}
		if (test_texture != 0) {
			glDeleteTextures(1, &test_texture);
		}
		de_init();
	}
};

TEST_F(gles_oes_framebuffer_tex_api, glFramebufferTextureOES) {
	GLuint scene_pid = get_program_id(GL_TRUE);
	GLuint screan_pid = get_program_id(GL_FALSE);
	GLfloat t_vVertices[] = {
	        0.0f, 0.5f, 0.0f,
	        -0.5f, -0.5f, 0.0f,
	        0.5f, -0.5f, 0.0f};
	GLfloat vVertices[] = {
	        -0.5f, 0.5f, 0.0f, 0.0f, 1.5f,  // Position 0 TexCoord 0
	        -0.7f, -0.7f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
	        0.5f, -0.5f, 0.0f, 1.5f, 0.0f,  // Position 2 TexCoord 2
	        0.7f, 0.7f, 0.0f, 1.5f, 1.5f    // Position4 TexCoord 3
	};
	GLubyte pixels[4 * 3] =
	        {
	                255, 0, 0,  // Red
	                0, 255, 0,  // Green
	                0, 0, 255,  // Blue
	                255, 255, 0 // Yellow
	        };
	GLint samplerLoc;
	GLushort indices[] = {0, 1, 2, 0, 2, 3};

	glGenVertexArrays(1, &scene_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenVertexArrays(1, &screan_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glBindVertexArray(scene_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenBuffers(1, &tri_vb);
	glBindBuffer(GL_ARRAY_BUFFER, tri_vb);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBufferData(GL_ARRAY_BUFFER, sizeof(t_vVertices), t_vVertices, GL_STATIC_DRAW);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glBindVertexArray(screan_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenBuffers(1, &quad_vb);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindBuffer(GL_ARRAY_BUFFER, quad_vb);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vVertices), vVertices, GL_STATIC_DRAW);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void *)(3 * sizeof(GLfloat)));
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	//initialize offscream framebuffer
	glGenFramebuffers(1, &framebuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glGenTextures(1, &texColorBuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D, texColorBuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, win_w, win_h, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glFramebufferTextureOES(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, texColorBuffer, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	EXPECT_EQ(glCheckFramebufferStatus(GL_FRAMEBUFFER), (const uint32_t)GL_FRAMEBUFFER_COMPLETE);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	//draw triangle texture
	glBindVertexArray(scene_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(scene_pid);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glDrawArrays(GL_TRIANGLES, 0, 3);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glBindVertexArray(screan_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(0.4f, 0.4f, 0.4f, 0.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenTextures(1, &test_texture);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D, test_texture);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glUseProgram(screan_pid);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D, texColorBuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(screan_pid, "s_texture");
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace ftexture_test

namespace multi_sampled_test
{
class gles_oes_multi_sample_api_test : public egl_gbm_init, public ::testing::Test {
	public:
	GLuint program_id = 0;
	GLuint framebuffer = 0;
	GLuint tex_3d = 0;
	PFNGLMINSAMPLESHADINGOESPROC glMinSampleShadingOES;
	PFNGLTEXSTORAGE3DMULTISAMPLEOESPROC glTexStorage3DMultisampleOES;

	protected:
	virtual void SetUp() {
		shader_info shaders[] = {
			{GL_VERTEX_SHADER, texture_3d_vshader},
			{GL_FRAGMENT_SHADER, texture_3d_fshader},
			{GL_NONE, NULL}
		};

		ASSERT_EQ(init(), INIT_SUCCESS);
		glMinSampleShadingOES =
			(PFNGLMINSAMPLESHADINGOESPROC)eglGetProcAddress("glMinSampleShadingOES");
		ASSERT_NE(glMinSampleShadingOES, nullptr);
		glTexStorage3DMultisampleOES =
			(PFNGLTEXSTORAGE3DMULTISAMPLEOESPROC)eglGetProcAddress("glTexStorage3DMultisampleOES");
		ASSERT_NE(glTexStorage3DMultisampleOES, nullptr);
		program_id = create_program(shaders);
	}
	virtual void TearDown() {
		if (program_id != 0) {
			glDeleteProgram(program_id);
		}
		if (tex_3d != 0) {
			glDeleteTextures(1, &tex_3d);
		}
		if (framebuffer != 0) {
			glDeleteFramebuffers(1, &framebuffer);
		}
		de_init();
	}
};
TEST_F(gles_oes_multi_sample_api_test, glTexStorage3DMultisampleOES) {
	std::string extension;
	bool supported = false;

	glGenFramebuffers(1, &framebuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glGenTextures(1, &tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D_MULTISAMPLE_ARRAY_OES, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexStorage3DMultisampleOES(GL_TEXTURE_2D_MULTISAMPLE_ARRAY_OES, 4, GL_RGBA8, win_w, win_h, 2, GL_FALSE);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, tex_3d, 0, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	EXPECT_EQ(glCheckFramebufferStatus(GL_FRAMEBUFFER), (const uint32_t)GL_FRAMEBUFFER_COMPLETE);
	glClearColor(0.4f, 0.4f, 0.0f, 0.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	std::istringstream extensions(std::string((char *)glGetString(GL_EXTENSIONS)));
	while (std::getline(extensions, extension, ' ')) {
		if (extension == "GL_OES_sample_shading") {
			supported = true;
		}
	}
	EXPECT_TRUE(supported);
}
} // namespace multi_sampled_test

namespace program_test
{
class gles_oes_program_api_test : public egl_gbm_init, public ::testing::Test {
	PFNGLGETPROGRAMBINARYOESPROC glGetProgramBinaryOES = nullptr;
	PFNGLPROGRAMBINARYOESPROC glProgramBinaryOES = nullptr;
	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
		glGetProgramBinaryOES = (PFNGLGETPROGRAMBINARYOESPROC)eglGetProcAddress("glGetProgramBinaryOES");
		glProgramBinaryOES = (PFNGLPROGRAMBINARYOESPROC)eglGetProcAddress("glProgramBinaryOES");
		ASSERT_NE(glGetProgramBinaryOES, nullptr);
		ASSERT_NE(glProgramBinaryOES, nullptr);
	}
	virtual void TearDown() {
		de_init();
	}
};

TEST_F(gles_oes_program_api_test, gl_GetProgram_Program_BinaryOES) {
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace program_test

namespace sampler_test
{
class gles_oes_sampler_api_test : public egl_gbm_init, public ::testing::Test {
	public:
	GLuint programID;
	GLuint sampler_id;
	GLuint textureId;
	GLfloat borderColor[4] = {0.5f, 0.5f, 0.5f, 0.5f};
	PFNGLTEXPARAMETERIIVOESPROC glTexParameterIivOES;
	PFNGLTEXPARAMETERIUIVEXTPROC glTexParameterIuivOES;
	PFNGLGETTEXPARAMETERIIVOESPROC glGetTexParameterIivOES;
	PFNGLGETTEXPARAMETERIUIVOESPROC glGetTexParameterIuivOES;

	PFNGLSAMPLERPARAMETERIIVOESPROC glSamplerParameterIivOES;
	PFNGLSAMPLERPARAMETERIUIVOESPROC glSamplerParameterIuivOES;
	PFNGLGETSAMPLERPARAMETERIIVOESPROC glGetSamplerParameterIivOES;
	PFNGLGETSAMPLERPARAMETERIUIVOESPROC glGetSamplerParameterIuivOES;

	GLuint CreateSimpleTexture2D(void) {
		GLuint textureId;
		GLubyte pixels[4 * 3] =
		        {
		                255, 0, 0,  // Red
		                0, 255, 0,  // Green
		                0, 0, 255,  // Blue
		                255, 255, 0 // Yellow
		        };
		// GLint texparameter = GL_CLAMP_TO_BORDER_OES;

		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		glGenTextures(1, &textureId);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		glBindTexture(GL_TEXTURE_2D, textureId);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		glGenSamplers(1, &sampler_id);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		glBindSampler(0, sampler_id);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		// Set the filtering mode//GL_NEAREST//GL_LINEAR
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		//glSamplerParameterIivOES(sampler_id, GL_TEXTURE_WRAP_T, &texparameter);
		glSamplerParameteri(sampler_id, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		//glSamplerParameterIivOES(sampler_id, GL_TEXTURE_WRAP_S, &texparameter);
		glSamplerParameteri(sampler_id, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		glSamplerParameteri(sampler_id, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		glSamplerParameteri(sampler_id, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		glSamplerParameterfv(sampler_id, GL_TEXTURE_BORDER_COLOR_OES, borderColor);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		return textureId;
	}

	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);

		glTexParameterIivOES =
			(PFNGLTEXPARAMETERIIVOESPROC)eglGetProcAddress("glTexParameterIivOES");
		ASSERT_FALSE(nullptr == glTexParameterIivOES);
		glTexParameterIuivOES =
			(PFNGLTEXPARAMETERIUIVEXTPROC)eglGetProcAddress("glTexParameterIuivOES");
		ASSERT_FALSE(nullptr == glTexParameterIuivOES);
		glGetTexParameterIivOES =
			(PFNGLGETTEXPARAMETERIIVOESPROC)eglGetProcAddress("glGetTexParameterIivOES");
		ASSERT_FALSE(nullptr == glGetTexParameterIivOES);
		glGetTexParameterIuivOES =
			(PFNGLGETTEXPARAMETERIUIVOESPROC)eglGetProcAddress("glGetTexParameterIuivOES");
		ASSERT_FALSE(nullptr == glGetTexParameterIuivOES);

		glSamplerParameterIivOES =
			(PFNGLSAMPLERPARAMETERIIVEXTPROC)eglGetProcAddress("glSamplerParameterIivEXT");
		ASSERT_FALSE(nullptr == glSamplerParameterIivOES);
		glSamplerParameterIuivOES =
			(PFNGLSAMPLERPARAMETERIUIVOESPROC)eglGetProcAddress("glSamplerParameterIuivOES");
		ASSERT_FALSE(nullptr == glSamplerParameterIuivOES);
		glGetSamplerParameterIivOES =
			(PFNGLGETSAMPLERPARAMETERIIVOESPROC)eglGetProcAddress("glGetSamplerParameterIivOES");
		ASSERT_FALSE(nullptr == glGetSamplerParameterIivOES);
		glGetSamplerParameterIuivOES =
			(PFNGLGETSAMPLERPARAMETERIUIVOESPROC)eglGetProcAddress("glGetSamplerParameterIuivOES");
		ASSERT_FALSE(nullptr == glGetSamplerParameterIuivOES);
	}
	virtual void TearDown() {
		if (programID != 0) {
			glDeleteProgram(programID);
		}
		if (sampler_id != 0) {
			glDeleteSamplers(1, &sampler_id);
		}
		if (textureId != 0) {
			glDeleteTextures(1, &textureId);
		}
		de_init();
	}
};

TEST_F(gles_oes_sampler_api_test, glSamplerParameterIivOES) {
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, texture_vshader},
		{GL_FRAGMENT_SHADER, texture_fshader},
		{GL_NONE, NULL}
	};
	programID = create_program(shaders);
	GLint samplerLoc = glGetUniformLocation(programID, "s_texture");
	GLfloat vVertices[] = {
	        -0.5f, 0.5f, 0.0f,  // Position 0
	        -0.5f, -0.5f,       // TexCoord 0
	        -0.5f, -0.5f, 0.0f, // Position 1
	        -0.5f, 1.5f,        // TexCoord 1
	        0.5f, -0.5f, 0.0f,  // Position 2
	        1.5f, 1.5f,         // TexCoord 2
	        0.5f, 0.5f, 0.0f,   // Position 3
	        1.5f, -0.5f         // TexCoord 3
	};
	GLushort indices[] = {0, 1, 2, 0, 2, 3};
	GLfloat borderColor_c[] = {0, 0, 0, 0};

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

	// Clear the color buffer
	glClear(GL_COLOR_BUFFER_BIT);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	// Use the program object
	glUseProgram(programID);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	// Load the vertex position
	glVertexAttribPointer(0, 3, GL_FLOAT,
	                      GL_FALSE, 5 * sizeof(GLfloat), vVertices);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	// Load the texture coordinate
	glVertexAttribPointer(1, 2, GL_FLOAT,
	                      GL_FALSE, 5 * sizeof(GLfloat), &vVertices[3]);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glEnableVertexAttribArray(0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	// Bind the texture
	glActiveTexture(GL_TEXTURE0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	textureId = CreateSimpleTexture2D();
	EXPECT_NE(textureId, (const uint32_t)0);

	// Set the sampler texture unit to 0
	glUniform1i(samplerLoc, 0);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGetSamplerParameterfv(sampler_id, GL_TEXTURE_BORDER_COLOR_OES, borderColor_c);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	for (uint32_t i = 0; i < sizeof(borderColor_c) / sizeof(borderColor_c[0]); i++) {
		EXPECT_EQ(borderColor_c[i], borderColor[i]);
	}
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace sampler_test

namespace tessellation_test
{
class gles_oes_tessellation_api_test : public egl_gbm_init, public ::testing::Test {
        public:
        PFNGLPATCHPARAMETERIOESPROC glPatchParameteriOES;
        PFNGLPRIMITIVEBOUNDINGBOXOESPROC glPrimitiveBoundingBoxOES;

	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
                glPatchParameteriOES =
			(PFNGLPATCHPARAMETERIOESPROC)eglGetProcAddress("glPatchParameteriOES");
                glPrimitiveBoundingBoxOES =
			(PFNGLPRIMITIVEBOUNDINGBOXOESPROC)eglGetProcAddress("glPrimitiveBoundingBoxOES");
                ASSERT_NE(glPatchParameteriOES, nullptr);
                ASSERT_NE(glPrimitiveBoundingBoxOES, nullptr);
        }
	virtual void TearDown() {
		de_init();
	}
};
TEST_F(gles_oes_tessellation_api_test, gl_PatchParameteri_PrimitiveBoundingBox_OES){
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace tessellation_test

namespace texture_3d_test
{
class gles_oes_3d_tex_api_test : public egl_gbm_init, public ::testing::Test {
	public:
	GLuint programID = 0;
	GLuint tex_3d = 0;
	GLuint tex_3d_2 = 0;
	GLuint framebuffer = 0;
	PFNGLTEXIMAGE3DOESPROC glTexImage3DOES;
	PFNGLTEXSUBIMAGE3DOESPROC glTexSubImage3DOES;
	PFNGLCOPYTEXSUBIMAGE3DOESPROC glCopyTexSubImage3DOES;
	PFNGLFRAMEBUFFERTEXTURE3DOESPROC glFramebufferTexture3DOES;

	protected:
	virtual void SetUp() {
		shader_info shaders[] = {
			{GL_VERTEX_SHADER, texture_3d_vshader},
			{GL_FRAGMENT_SHADER, texture_3d_fshader},
			{GL_NONE, NULL}
		};

		ASSERT_EQ(init(), INIT_SUCCESS);
		programID = create_program(shaders);
		glTexImage3DOES =
			(PFNGLTEXIMAGE3DOESPROC)eglGetProcAddress("glTexImage3DOES");
		glTexSubImage3DOES =
			(PFNGLTEXSUBIMAGE3DOESPROC)eglGetProcAddress("glTexSubImage3DOES");
		glCopyTexSubImage3DOES =
			(PFNGLCOPYTEXSUBIMAGE3DOESPROC)eglGetProcAddress("glCopyTexSubImage3DOES");
		glFramebufferTexture3DOES =
			(PFNGLFRAMEBUFFERTEXTURE3DOESPROC)eglGetProcAddress("glFramebufferTexture3DOES");
		ASSERT_NE(glTexImage3DOES, nullptr);
		ASSERT_NE(glTexSubImage3DOES, nullptr);
		ASSERT_NE(glCopyTexSubImage3DOES, nullptr);
		ASSERT_NE(glFramebufferTexture3DOES, nullptr);
	}
	virtual void TearDown() {
		if (programID != 0) {
			glDeleteProgram(programID);
		}
		if (tex_3d != 0) {
			glDeleteTextures(1, &tex_3d);
		}
		if (tex_3d_2 != 0) {
			glDeleteTextures(1, &tex_3d_2);
		}
		if (framebuffer != 0) {
			glDeleteFramebuffers(1, &framebuffer);
		}
		de_init();
	}
};

TEST_F(gles_oes_3d_tex_api_test, glTexImage3DOES) {
	GLfloat vVertices[] = {
			-0.75f, -0.35f, 0.0f, 0.0f, 1.5f, 0.0f,
			-1.00f, -1.00f, 0.0f, 0.0f, 0.0f, 0.0f,
			-0.35f, -0.75f, 0.0f, 1.5f, 0.0f, 0.0f,
			0.00f, 0.00f, 0.0f, 1.5f, 1.5f, 0.0f,

			0.35f, 0.75f, 0.0f, 0.0f, 1.5f, 0.5f,
			0.00f, 0.00f, 0.0f, 0.0f, 0.0f, 0.5f,
			0.75f, 0.35f, 0.0f, 1.5f, 0.0f, 0.5f,
			1.00f, 1.00f, 0.0f, 1.5f, 1.5f, 0.5f
		};
	GLfloat pixels[4 * 4 * 2] = {
			1.0, 0.0, 0.0, 0,
			0.0, 1.0, 0.0, 0,
			0.0, 0.0, 1.0, 0,
			1.0, 1.0, 0.0, 0,
			0.5, 1.0, 0.0, 0,
			1.0, 0.5, 0.0, 0,
			0.0, 0.5, 1.0, 0,
			0.0, 1.0, 0.5, 0
		};
	GLushort indices[] = {0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7};
	GLint samplerLoc;
	glGenTextures(1, &tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexImage3DOES(GL_TEXTURE_3D, 0, GL_RGBA, 2, 2, 2, 0, GL_RGBA, GL_FLOAT, pixels);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_OPERATION);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), vVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), &vVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(0.4f, 0.4f, 0.4f, 0.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_SHORT, indices);
}

TEST_F(gles_oes_3d_tex_api_test, gl_Copy__TexSubImage3DOES) {
	GLfloat vVertices[] = {
	        -0.75f, -0.35f, 0.0f, 0.0f, 1.5f, 0.0f,
	        -1.00f, -1.00f, 0.0f, 0.0f, 0.0f, 0.0f,
	        -0.35f, -0.75f, 0.0f, 1.5f, 0.0f, 0.0f,
	        0.00f, 0.00f, 0.0f, 1.5f, 1.5f, 0.0f,

	        0.35f, 0.75f, 0.0f, 0.0f, 1.5f, 0.5f,
	        0.00f, 0.00f, 0.0f, 0.0f, 0.0f, 0.5f,
	        0.75f, 0.35f, 0.0f, 1.5f, 0.0f, 0.5f,
	        1.00f, 1.00f, 0.0f, 1.5f, 1.5f, 0.5f};

	GLfloat pixels[4 * 4 * 2] = {
	        1.0, 0.0, 0.0, 0,
	        0.0, 1.0, 0.0, 0,
	        0.0, 0.0, 1.0, 0,
	        1.0, 1.0, 0.0, 0,
	        0.5, 1.0, 0.0, 0,
	        1.0, 0.5, 0.0, 0,
	        0.0, 0.5, 1.0, 0,
	        0.0, 1.0, 0.5, 0};
	GLushort indices[] = {0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7};
	GLint samplerLoc;

	glGenTextures(1, &tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexImage3DOES(GL_TEXTURE_3D, 0, GL_RGBA, 2, 2, 2, 0, GL_RGBA, GL_FLOAT, NULL);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_OPERATION);
	glTexSubImage3DOES(GL_TEXTURE_3D, 0, 0, 0, 0, 2, 2, 2, GL_RGBA, GL_FLOAT, pixels);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_OPERATION);

	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glGenTextures(1, &tex_3d_2);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d_2);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexImage3DOES(GL_TEXTURE_3D, 0, GL_RGBA, 2, 2, 2, 0, GL_RGBA, GL_FLOAT, NULL);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_OPERATION);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glUseProgram(programID);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), vVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), &vVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(0.4f, 0.4f, 0.4f, 0.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d_2);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glCopyTexSubImage3DOES(GL_TEXTURE_3D, 0, 0, 0, 0, 2, 2, 2, 2);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_OPERATION);
	glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

TEST_F(gles_oes_3d_tex_api_test, glFramebufferTexture3DOES) {
	GLfloat vVertices[] = {
	        -0.75f, -0.35f, 0.0f, 0.0f, 1.5f, 0.0f,
	        -1.00f, -1.00f, 0.0f, 0.0f, 0.0f, 0.0f,
	        -0.35f, -0.75f, 0.0f, 1.5f, 0.0f, 0.0f,
	        0.00f, 0.00f, 0.0f, 1.5f, 1.5f, 0.0f,

	        0.35f, 0.75f, 0.0f, 0.0f, 1.5f, 0.5f,
	        0.00f, 0.00f, 0.0f, 0.0f, 0.0f, 0.5f,
	        0.75f, 0.35f, 0.0f, 1.5f, 0.0f, 0.5f,
	        1.00f, 1.00f, 0.0f, 1.5f, 1.5f, 0.5f};
	GLfloat pixels[4 * 4 * 2] = {
	        1.0, 0.0, 0.0, 0,
	        0.0, 1.0, 0.0, 0,
	        0.0, 0.0, 1.0, 0,
	        1.0, 1.0, 0.0, 0,
	        0.5, 1.0, 0.0, 0,
	        1.0, 0.5, 0.0, 0,
	        0.0, 0.5, 1.0, 0,
	        0.0, 1.0, 0.5, 0};
	GLushort indices[] = {0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7};
	GLint samplerLoc;
	glGenTextures(1, &tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexImage3DOES(GL_TEXTURE_3D, 0, GL_RGBA, 2, 2, 2, 0, GL_RGBA, GL_FLOAT, NULL);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_OPERATION);
	glTexSubImage3DOES(GL_TEXTURE_3D, 0, 0, 0, 0, 2, 2, 2, GL_RGBA, GL_FLOAT, pixels);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_OPERATION);

	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glGenTextures(1, &tex_3d_2);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d_2);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexImage3DOES(GL_TEXTURE_3D, 0, GL_RGBA, 2, 2, 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER_OES);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glGenFramebuffers(1, &framebuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glFramebufferTexture3DOES(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_3D, tex_3d_2, 0, 1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), vVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), &vVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(0.4f, 0.4f, 0.4f, 0.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(0.6f, 0.6f, 0.6f, 0.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_3D, tex_3d_2);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace texture_3d_test

namespace texture_test
{
class gles_oes_2d_tex_api_test : public egl_gbm_init, public ::testing::Test {
	public:
	enum {
		SUCCESS,
		INIT_FAILED,
		FUN_FAILED
	};
	GLuint CreateSimpleTexture2DIiv(void) {
		GLuint textureId = 0;
		GLubyte pixels[4 * 3] =
		        {
		                255, 0, 0,  // Red
		                0, 255, 0,  // Green
		                0, 0, 255,  // Blue
		                255, 255, 0 // Yellow
		        };
		int32_t texparameter = GL_CLAMP_TO_BORDER_OES;

		// Use tightly packed data
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glGenTextures(1, &textureId);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glBindTexture(GL_TEXTURE_2D, textureId);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);

		// Set the filtering mode//GL_NEAREST//GL_LINEAR
		glTexParameterIivOES(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, &texparameter);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glTexParameterIivOES(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, &texparameter);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);

		return textureId;
	}

	GLuint CreateSimpleTexture2DIuiv(void) {
		GLuint textureId = 0;
		GLubyte pixels[4 * 3] =
		        {
		                255, 0, 0,  // Red
		                0, 255, 0,  // Green
		                0, 0, 255,  // Blue
		                255, 255, 0 // Yellow
		        };
		GLuint texparameter = GL_CLAMP_TO_BORDER_OES;

		// Use tightly packed data
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glGenTextures(1, &textureId);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glBindTexture(GL_TEXTURE_2D, textureId);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glTexParameterIuivOES(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, &texparameter);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glTexParameterIuivOES(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, &texparameter);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, textureId);

		return textureId;
	}

	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
		glTexParameterIivOES = (PFNGLTEXPARAMETERIIVOESPROC)eglGetProcAddress("glTexParameterIivOES");
		ASSERT_FALSE(nullptr == glTexParameterIivOES);
		glTexParameterIuivOES = (PFNGLTEXPARAMETERIUIVEXTPROC)eglGetProcAddress("glTexParameterIuivOES");
		ASSERT_FALSE(nullptr == glTexParameterIuivOES);
		glGetTexParameterIivOES = (PFNGLGETTEXPARAMETERIIVOESPROC)eglGetProcAddress("glGetTexParameterIivOES");
		ASSERT_FALSE(nullptr == glGetTexParameterIivOES);
		glGetTexParameterIuivOES = (PFNGLGETTEXPARAMETERIUIVOESPROC)eglGetProcAddress("glGetTexParameterIuivOES");
		ASSERT_FALSE(nullptr == glGetTexParameterIuivOES);
	}
	virtual void TearDown() {
		if (programID !=0) {
			glDeleteProgram(programID);
		}
		if (textureId != 0) {
			glDeleteTextures(1, &textureId);
		}
		de_init();
	}

	public:
	PFNGLTEXPARAMETERIIVOESPROC glTexParameterIivOES;
	PFNGLTEXPARAMETERIUIVEXTPROC glTexParameterIuivOES;
	PFNGLGETTEXPARAMETERIIVOESPROC glGetTexParameterIivOES;
	PFNGLGETTEXPARAMETERIUIVOESPROC glGetTexParameterIuivOES;
	GLuint programID = 0;
	GLuint textureId = 0;
};

TEST_F(gles_oes_2d_tex_api_test, glTexParameterIuivOES) {
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, texture_vshader},
		{GL_FRAGMENT_SHADER, texture_fshader},
		{GL_NONE, NULL}
	};
	GLint samplerLoc;
	GLfloat borderColor[4] = {0.5f, 0.5f, 0.5f, 0.5f};
	GLfloat vVertices[] = {
	        -0.5f, 0.5f, 0.0f,  // Position 0
	        -0.5f, -0.5f,       // TexCoord 0
	        -0.5f, -0.5f, 0.0f, // Position 1
	        -0.5f, 1.5f,        // TexCoord 1
	        0.5f, -0.5f, 0.0f,  // Position 2
	        1.5f, 1.5f,         // TexCoord 2
	        0.5f, 0.5f, 0.0f,   // Position 3
	        1.5f, -0.5f         // TexCoord 3
	};
	GLushort indices[] = {0, 1, 2, 0, 2, 3};
	GLfloat borderColor_c[] = {0, 0, 0, 0};

	programID = create_program(shaders);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	textureId = CreateSimpleTexture2DIuiv();
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR_OES, borderColor);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT,
	                      GL_FALSE, 5 * sizeof(GLfloat), vVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 2, GL_FLOAT,
	                      GL_FALSE, 5 * sizeof(GLfloat), &vVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D, textureId);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGetTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR_OES, borderColor_c);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	for (uint32_t i = 0; i < sizeof(borderColor_c) / sizeof(borderColor_c[0]); i++) {
		EXPECT_EQ(borderColor_c[i], borderColor[i]);
	}

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

TEST_F(gles_oes_2d_tex_api_test, gl_TexParameterIi_GetTexParameterIui_vOES) {
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, texture_vshader},
		{GL_FRAGMENT_SHADER, texture_fshader},
		{GL_NONE, NULL}
	};
	GLint samplerLoc;
	GLuint borderColor[4] = {UINT_MAX, UINT_MAX, UINT_MAX, UINT_MAX};
	GLfloat vVertices[] = {
	        -0.5f, 0.5f, 0.0f,  // Position 0
	        -0.5f, -0.5f,       // TexCoord 0
	        -0.5f, -0.5f, 0.0f, // Position 1
	        -0.5f, 1.5f,        // TexCoord 1
	        0.5f, -0.5f, 0.0f,  // Position 2
	        1.5f, 1.5f,         // TexCoord 2
	        0.5f, 0.5f, 0.0f,   // Position 3
	        1.5f, -0.5f         // TexCoord 3
	};
	GLushort indices[] = {0, 1, 2, 0, 2, 3};
	GLuint borderColor_c[] = {0, 0, 0, 0};

	programID = create_program(shaders);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	textureId = CreateSimpleTexture2DIiv();
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameterIuivOES(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR_OES, borderColor);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT,
	                      GL_FALSE, 5 * sizeof(GLfloat), vVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 2, GL_FLOAT,
	                      GL_FALSE, 5 * sizeof(GLfloat), &vVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D, textureId);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glGetTexParameterIuivOES(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR_OES, borderColor_c);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	for (uint32_t i = 0; i < sizeof(borderColor_c) / sizeof(borderColor_c[0]); i++) {
		EXPECT_EQ(borderColor_c[i], borderColor[i]);
	}

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

TEST_F(gles_oes_2d_tex_api_test, glGetTexParameterIivOES) {
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, texture_vshader},
		{GL_FRAGMENT_SHADER, texture_fshader},
		{GL_NONE, NULL}
	};
	GLint samplerLoc;
	GLint borderColor[4] = {65536, 65536, 65536, 65536};
	GLfloat vVertices[] = {
	        -0.5f, 0.5f, 0.0f,  // Position 0
	        -0.5f, -0.5f,       // TexCoord 0
	        -0.5f, -0.5f, 0.0f, // Position 1
	        -0.5f, 1.5f,        // TexCoord 1
	        0.5f, -0.5f, 0.0f,  // Position 2
	        1.5f, 1.5f,         // TexCoord 2
	        0.5f, 0.5f, 0.0f,   // Position 3
	        1.5f, -0.5f         // TexCoord 3
	};
	GLushort indices[] = {0, 1, 2, 0, 2, 3};
	GLint borderColor_c[] = {0, 0, 0, 0};

	programID = create_program(shaders);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	samplerLoc = glGetUniformLocation(programID, "s_texture");
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	textureId = CreateSimpleTexture2DIuiv();
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameterIivOES(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR_OES, borderColor);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUseProgram(programID);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT,
	                      GL_FALSE, 5 * sizeof(GLfloat), vVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 2, GL_FLOAT,
	                      GL_FALSE, 5 * sizeof(GLfloat), &vVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_2D, textureId);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glUniform1i(samplerLoc, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGetTexParameterIivOES(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR_OES, borderColor_c);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	for (uint32_t i = 0; i < sizeof(borderColor_c) / sizeof(borderColor_c[0]); i++) {
		EXPECT_EQ(borderColor_c[i], borderColor[i]);
	}

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

class gles_oes_2d_api_test : public egl_gbm_init, public ::testing::TestWithParam<::std::tuple<GLenum, GLenum, GLint>> {
	public:
	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
		glTexParameterIivOES = (PFNGLTEXPARAMETERIIVOESPROC)eglGetProcAddress("glTexParameterIivOES");
		ASSERT_FALSE(nullptr == glTexParameterIivOES);
		glTexParameterIuivOES = (PFNGLTEXPARAMETERIUIVEXTPROC)eglGetProcAddress("glTexParameterIuivOES");
		ASSERT_FALSE(nullptr == glTexParameterIuivOES);
		glGetTexParameterIivOES = (PFNGLGETTEXPARAMETERIIVOESPROC)eglGetProcAddress("glGetTexParameterIivOES");
		ASSERT_FALSE(nullptr == glGetTexParameterIivOES);
		glGetTexParameterIuivOES = (PFNGLGETTEXPARAMETERIUIVOESPROC)eglGetProcAddress("glGetTexParameterIuivOES");
		ASSERT_FALSE(nullptr == glGetTexParameterIuivOES);
	}
	virtual void TearDown() {
		de_init();
	}

	GLuint create_texture(void) {
		GLuint textureId;
		GLubyte pixels[4 * 3] =
		        {
		                255, 0, 0,  // Red
		                0, 255, 0,  // Green
		                0, 0, 255,  // Blue
		                255, 255, 0 // Yellow
		        };

		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		glGenTextures(1, &textureId);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		glBindTexture(GL_TEXTURE_2D, textureId);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
		EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

		return textureId;
	}

	public:
	PFNGLTEXPARAMETERIIVOESPROC glTexParameterIivOES;
	PFNGLTEXPARAMETERIUIVEXTPROC glTexParameterIuivOES;
	PFNGLGETTEXPARAMETERIIVOESPROC glGetTexParameterIivOES;
	PFNGLGETTEXPARAMETERIUIVOESPROC glGetTexParameterIuivOES;
};

INSTANTIATE_TEST_SUITE_P(step_for_invalid_texture_test, gles_oes_2d_api_test,
                         ::testing::Combine(::testing::Values(GL_TEXTURE_2D, GL_TRUE),
			 ::testing::Values(GL_TEXTURE_WRAP_T, GL_TRUE),
			 ::testing::Values(GL_CLAMP_TO_BORDER_OES, GL_TRUE)));
TEST_P(gles_oes_2d_api_test, glTexParameter_Iiv_Iuiv_OES) {
	GLenum target;
	GLenum func;
	GLint param;
	GLuint uparam;

	::std::tie(target, func, param) = GetParam();
	uparam = ::std::get<2>(GetParam());
	glTexParameterIivOES(target, func, &param);
	if (GL_TEXTURE_2D == target) {
		if (GL_TEXTURE_WRAP_T == func) {
			if (GL_CLAMP_TO_BORDER_OES == param) {
				EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
			} else {
				EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
			}
		} else {
			if (GL_CLAMP_TO_BORDER_OES == param) {
				EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
			} else {
				EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
			}
		}
	} else {
		if (GL_TEXTURE_WRAP_T == func) {
			if (GL_CLAMP_TO_BORDER_OES == param) {
				EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
			} else {
				EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
			}
		} else {
			EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
		}
	}

	glTexParameterIuivOES(target, func, &uparam);
	if (GL_TEXTURE_2D == target) {
		if (GL_TEXTURE_WRAP_T == func) {
			if (GL_CLAMP_TO_BORDER_OES == param) {
				EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
			} else {
				EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
			}
		} else {
			if (GL_CLAMP_TO_BORDER_OES == param) {
				EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
			} else {
				EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
			}
		}
	} else {
		if (GL_TEXTURE_WRAP_T == func) {
			if (GL_CLAMP_TO_BORDER_OES == param) {
				EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
			} else {
				EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
			}
		} else {
			EXPECT_NE(glGetError(), (const uint32_t)GL_NO_ERROR);
		}
	}
}

class gles_oes_2d_with_oes_param_api_test : public gles_oes_2d_api_test {};
INSTANTIATE_TEST_SUITE_P(step_for_invalid_texture_get_test, gles_oes_2d_with_oes_param_api_test,
                         ::testing::Combine(::testing::Values(GL_TEXTURE_2D, GL_TRUE),
			 ::testing::Values(GL_TEXTURE_BORDER_COLOR_OES, GL_TRUE),
			 ::testing::Values(1)));
TEST_P(gles_oes_2d_with_oes_param_api_test, gl_TexParameterIuiv_GetTexParameterIiv_GetTexParameterIuiv_OES) {
	GLenum target;
	GLenum param;
	GLint tmpint;
	GLint glint_array[4] = {-1, -1, -1, -1};
	GLuint gluint_array[4] = {1, 1, 1, 1};
	GLuint texparameter = GL_CLAMP_TO_BORDER_OES;

	::std::tie(target, param, tmpint) = GetParam();
	glTexParameterIuivOES(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, &texparameter);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexParameterIuivOES(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, &texparameter);
	ASSERT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glGetTexParameterIivOES(target, param, glint_array);
	if (GL_TEXTURE_2D == target) {
		if (GL_TEXTURE_BORDER_COLOR_OES == param) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		} else {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
		}
	} else {
		EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
	}

	glGetTexParameterIuivOES(target, param, gluint_array);
	if (GL_TEXTURE_2D == target) {
		if (GL_TEXTURE_BORDER_COLOR_OES == param) {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
		} else {
			EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
		}
	} else {
		EXPECT_EQ(glGetError(), (const uint32_t)GL_INVALID_ENUM);
	}
}

class gles_oes_tex_buffer_api_test : public egl_gbm_init, public ::testing::Test {
	public:
	GLuint programID = 0;
	GLuint tbo_tex = 0;
	GLuint tbo_buffer = 0;
	PFNGLTEXBUFFEROESPROC glTexBufferOES;
	PFNGLTEXBUFFERRANGEOESPROC glTexBufferRangeOES;

	protected:
	virtual void SetUp() {
		shader_info shaders[] = {
			{GL_VERTEX_SHADER, tbo_vshader},
			{GL_FRAGMENT_SHADER, tbo_fshader},
			{GL_NONE, NULL}
		};

		ASSERT_EQ(init(), INIT_SUCCESS);
		glTexBufferOES = (PFNGLTEXBUFFEROESPROC)eglGetProcAddress("glTexBufferOES");
		glTexBufferRangeOES = (PFNGLTEXBUFFERRANGEOESPROC)eglGetProcAddress("glTexBufferRangeOES");
		ASSERT_NE(glTexBufferOES, nullptr);
		ASSERT_NE(glTexBufferRangeOES, nullptr);
		programID = create_program(shaders);
	}
	virtual void TearDown() {
		if (programID != 0) {
			glDeleteProgram(programID);
		}
		if (tbo_tex != 0) {
			glDeleteTextures(1, &tbo_tex);
		}
		if (tbo_buffer != 0) {
			glDeleteBuffers(1, &tbo_buffer);
		}
		de_init();
	}
};

TEST_F(gles_oes_tex_buffer_api_test, glTexBufferOES) {
	GLfloat pixels[4 * 4] =
	        {
	                1, 0, 0, 1, // Red
	                0, 1, 0, 1, // Green
	                0, 0, 1, 1, // Blue
	                1, 1, 0, 1  // Yellow
	        };
	glGenTextures(1, &tbo_tex);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_BUFFER, tbo_tex);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenBuffers(1, &tbo_buffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindBuffer(GL_TEXTURE_BUFFER, tbo_buffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBufferData(GL_TEXTURE_BUFFER, sizeof(pixels), pixels, GL_STATIC_DRAW);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexBufferOES(GL_TEXTURE_BUFFER, GL_RGBA32F, tbo_buffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}

TEST_F(gles_oes_tex_buffer_api_test, glTexBufferRangeOES) {
	GLfloat pixels[4 * 4] =
	        {
	                1, 0, 0, 1, // Red
	                0, 1, 0, 1, // Green
	                0, 0, 1, 1, // Blue
	                1, 1, 0, 1  // Yellow
	        };
	GLfloat vVertices[] = {
	        -0.5f, 0.5f, 0.0f, 0.2f,  // Position 0
	        -0.5f, -0.5f, 0.0f, 0.4f, // Position 1
	        0.5f, -0.5f, 0.0f, 0.6f,  // Position 2
	        0.5f, 0.5f, 0.0f, 0.8f    // Position 3
	};
	GLushort indices[] = {0, 1, 2, 0, 2, 3};
	glGenTextures(1, &tbo_tex);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindTexture(GL_TEXTURE_BUFFER, tbo_tex);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glGenBuffers(1, &tbo_buffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindBuffer(GL_TEXTURE_BUFFER, tbo_buffer);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBufferData(GL_TEXTURE_BUFFER, sizeof(pixels), pixels, GL_STATIC_DRAW);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glTexBufferRangeOES(GL_TEXTURE_BUFFER, GL_RGBA32F, tbo_buffer, 0, sizeof(pixels));
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glActiveTexture(GL_TEXTURE0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glUseProgram(programID);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), vVertices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), &vVertices[3]);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(1);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glClearColor(0.4f, 0.4f, 0.4f, 0.4f);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glClear(GL_COLOR_BUFFER_BIT);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace texture_test

namespace vao_test
{
class gles_oes_vao_api_test : public egl_gbm_init, public ::testing::Test {
	public:
	GLuint scene_vao = 0;
	GLuint tri_vb = 0;
	PFNGLGENVERTEXARRAYSOESPROC glGenVertexArraysOES;
	PFNGLISVERTEXARRAYOESPROC glIsVertexArrayOES;
	PFNGLBINDVERTEXARRAYOESPROC glBindVertexArrayOES;
	PFNGLDELETEVERTEXARRAYSOESPROC glDeleteVertexArraysOES;

	protected:
	virtual void SetUp() {
		ASSERT_EQ(init(), INIT_SUCCESS);
		glGenVertexArraysOES = (PFNGLGENVERTEXARRAYSOESPROC)eglGetProcAddress("glGenVertexArraysOES");
		glIsVertexArrayOES = (PFNGLISVERTEXARRAYOESPROC)eglGetProcAddress("glIsVertexArrayOES");
		glBindVertexArrayOES = (PFNGLBINDVERTEXARRAYOESPROC)eglGetProcAddress("glBindVertexArrayOES");
		glDeleteVertexArraysOES = (PFNGLDELETEVERTEXARRAYSOESPROC)eglGetProcAddress("glDeleteVertexArrays");
		ASSERT_NE(glGenVertexArraysOES, nullptr);
		ASSERT_NE(glIsVertexArrayOES, nullptr);
		ASSERT_NE(glBindVertexArrayOES, nullptr);
		ASSERT_NE(glDeleteVertexArraysOES, nullptr);
	}
	virtual void TearDown() {
		if (scene_vao != 0) {
			glDeleteVertexArrays(1, &scene_vao);
		}
		if (tri_vb != 0) {
			glDeleteBuffers(1, &tri_vb);
		}
		de_init();
	}
};

TEST_F(gles_oes_vao_api_test, gl_Gen_Is_Bind_Delete_VertexArray__sOES) {
	GLfloat t_vVertices[] = {
	        0.0f, 0.5f, 0.0f,
	        -0.5f, -0.5f, 0.0f,
	        0.5f, -0.5f, 0.0f};
	GLboolean is_vao;

	glGenVertexArraysOES(1, &scene_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindVertexArrayOES(scene_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	is_vao = glIsVertexArrayOES(scene_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	EXPECT_EQ(is_vao, GL_TRUE);
	glGenBuffers(1, &tri_vb);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBindBuffer(GL_ARRAY_BUFFER, tri_vb);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glBufferData(GL_ARRAY_BUFFER, sizeof(t_vVertices), t_vVertices, GL_STATIC_DRAW);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glEnableVertexAttribArray(0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);

	glDeleteVertexArraysOES(1, &scene_vao);
	EXPECT_EQ(glGetError(), (const uint32_t)GL_NO_ERROR);
}
} // namespace vao_test
} // namespace extension_api_test