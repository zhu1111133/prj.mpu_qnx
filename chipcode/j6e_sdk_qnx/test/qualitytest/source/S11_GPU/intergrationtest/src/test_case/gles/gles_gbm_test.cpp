/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <libdrm/drm_fourcc.h>
#include <time.h>
#include <limits.h>
#include <fcntl.h>
#include <mutex>

#include "gles_gbm_test.hpp"
#include "gles_shader.hpp"
#include "gles_texture.hpp"
#include "call_sys_ioctl.hpp"
#include "gpu_test_errno.hpp"

egl_gbm_init::egl_gbm_init(int32_t win_w, int32_t win_h)
	: win_w			(win_w)
	, win_h			(win_h)
	, gbm_device		(nullptr)
	, egl_display		(EGL_NO_DISPLAY)
	, egl_config		(NULL)
	, egl_window		(NULL)
	, egl_context		(EGL_NO_CONTEXT)
	, egl_surface		(nullptr)
	, drm_fd		(-1)
{
}

egl_gbm_init::~egl_gbm_init(void)
{
}

int32_t egl_gbm_init::init(bool rgba_winsys)
{
	int32_t ret = INIT_SUCCESS;
	EGLBoolean res;
	EGLint num_configs;

	const EGLint nv12_window_config_attribs[] =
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

	const EGLint rgba_window_config_attribs[] =
	{
		EGL_SURFACE_TYPE,		EGL_WINDOW_BIT,
		EGL_RENDERABLE_TYPE,		EGL_OPENGL_ES2_BIT,
		EGL_RED_SIZE,			8,
		EGL_GREEN_SIZE,			8,
		EGL_BLUE_SIZE,			8,
		EGL_ALPHA_SIZE,			8,
		EGL_NONE
	};

	const EGLint context_attribs[] =
	{
		EGL_CONTEXT_CLIENT_VERSION, 2,
		EGL_NONE
	};

	const EGLint *window_config_attribs = rgba_winsys ? rgba_window_config_attribs : nv12_window_config_attribs;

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

int32_t egl_gbm_init::flush_and_dump_gbm_buf()
{
	struct gbm_bo *front_bo;
	int32_t ret;
	char nv12_y_plane_filename[] = "nv12_file.yuv";
	uint64_t nv12_file_size[3] = {
		((uint64_t)win_w * (uint64_t)win_h),
		((uint64_t)win_w * (uint64_t)win_h / 2),
		((uint64_t)win_w * (uint64_t)win_h * 3 / 2)
	};
	uint8_t *buf[2];
	uint32_t image_fd[2];
	uint32_t offset;
	off_t page_offset;
	long page_size;
	uint32_t height;
	uint32_t stride;
	uint32_t size;
	dma_buf_sync_t start_args = { DMA_BUF_SYNC_START | DMA_BUF_SYNC_RW };
	dma_buf_sync_t end_args = { DMA_BUF_SYNC_END | DMA_BUF_SYNC_RW };

	eglWaitNative(EGL_CORE_NATIVE_ENGINE);

	front_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)egl_window);
	ASSERT_TRUE_WITH_RETURN_VAL(front_bo != nullptr, -INVALIDVAL);

	for (uint32_t plane = 0; plane < 2; ++plane)
	{
		image_fd[plane] = gbm_bo_get_fd_for_plane(front_bo, plane);
	}

	page_size = sysconf(_SC_PAGE_SIZE);
	for (uint32_t plane = 0; plane < 2; ++plane)
	{
		offset = gbm_bo_get_offset(front_bo, plane);
		page_offset = offset / page_size * page_size;
		offset -= page_offset;

		height = gbm_bo_get_height(front_bo);

		stride = gbm_bo_get_stride_for_plane(front_bo, plane);
		size = stride * height / (plane + 1) + offset;
		buf[plane] = (uint8_t *)mmap(NULL, size, PROT_READ, MAP_SHARED, image_fd[plane], page_offset);
		buf[plane] = buf[plane] + offset;
		if (buf[plane] == ((uint8_t *) MAP_FAILED)) {
			printf("MAP_FAILED, "
			       "errno: %d\n, size: %d, "
			       "image_fd: %d, offset: %d, "
			       "page_size: %ld, page_offset: %ld\n",
			       errno, size, image_fd[plane], offset, page_size, page_offset);
			return -DUMP_FILE_FAILED;
		}
	}

	for (uint32_t plane = 0; plane < 2; ++plane)
	{
		ret = call_sync_ioctl(image_fd[plane], start_args.flags);
	}

	ret = disp_save_file(nv12_y_plane_filename, buf, nv12_file_size, 2);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -FUNCERROR);

	for (uint32_t plane = 0; plane < 2; ++plane)
	{
		ret = call_sync_ioctl(image_fd[plane], end_args.flags);
		close(image_fd[plane]);
	}

	gbm_bo_destroy(front_bo);

	return DUMP_SUCCESS;
}

namespace vio_case
{

char nv12_hbi_vshader[] =
	"attribute vec4 position;\n\
	 attribute vec4 in_tex0;\n\
	 varying vec4 texcoord0;\n\
	 void main() { \n\
		texcoord0 = in_tex0;\n\
		gl_Position = position; \n\
	}"
	;
char nv12_hbi_fshader[] =
	"#extension GL_OES_EGL_image_external : enable\n\
	 precision mediump float;\n\
	 varying vec4 texcoord0;\n\
	 uniform samplerExternalOES diffuse;\n\
	 void main() {\n\
		vec3 yuv;\n\
		yuv = mat3(0.299,  -0.169,   0.500,\n\
			   0.587, -0.331,  -0.419,\n\
			   0.114,  0.500,  -0.081) *\n\
		      texture2D(diffuse, texcoord0.xy).xyz + \n\
		      vec3(0.0, 0.5, 0.5);\n\
		gl_FragColor = vec4(yuv, 0.0);\n\
	}"
	;

class egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf: public egl_gbm_init {
public:
	enum {
		SUCCESS,
		INIT_FAILED,
		RUN_FAILED
	};
	egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf(hb_mem_graphic_buf_t *in_bufs,
		uint32_t width, uint32_t height);
	~egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf(void);
	int32_t run_case(void);
	int32_t draw_external_yuv_texture(GLuint program_id, GLuint texture_id, GLfloat *vertices);

	hb_mem_graphic_buf_t *in_bufs;
	uint32_t width;
	uint32_t height;
	EGLImageKHR input_image;
	PFNEGLCREATEIMAGEKHRPROC eglCreateImageKHR;
	PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES;
};

egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf::egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf(hb_mem_graphic_buf_t *in_bufs,
	uint32_t width, uint32_t height)
	: egl_gbm_init(width, height)
	, in_bufs(in_bufs)
	, width(width)
	, height(height)
	, input_image(NULL)
	, eglCreateImageKHR(NULL)
	, glEGLImageTargetTexture2DOES(NULL)
{
}

egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf::~egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf()
{
}

int32_t egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf::draw_external_yuv_texture(GLuint program_id, GLuint texture_id, GLfloat *vertices)
{
	GLushort indices[] = {0, 1, 2, 0, 2, 3};
	GLuint sampler_loc;
	GLint position;
	GLint in_tex0;

	glUseProgram(program_id);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);

	sampler_loc = glGetUniformLocation(program_id, "diffuse");
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	position = glGetAttribLocation(program_id, "position");
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	in_tex0 = glGetAttribLocation(program_id, "in_tex0");
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);

	glUniform1i(sampler_loc, 0);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);

	glEnableVertexAttribArray((GLuint)position);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	glVertexAttribPointer((GLuint)position, 3, GL_FLOAT, GL_FALSE,
						5 * sizeof(GLfloat), vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	glEnableVertexAttribArray((GLuint)in_tex0);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	glVertexAttribPointer((GLuint)in_tex0, 2, GL_FLOAT, GL_FALSE,
			5 * sizeof(GLfloat), &vertices[3]);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);

	return SUCCESS;
}

int32_t egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf::run_case()
{
	int32_t ret;
	EGLint image_attribs[] = {
		EGL_WIDTH,				(EGLint)width,
		EGL_HEIGHT,				(EGLint)height,
		EGL_LINUX_DRM_FOURCC_EXT,		DRM_FORMAT_NV12,
		EGL_GL_COLORSPACE_KHR,			EGL_GL_COLORSPACE_DEFAULT_EXT,
		EGL_DMA_BUF_PLANE0_FD_EXT,		in_bufs->fd[0],
		EGL_DMA_BUF_PLANE0_OFFSET_EXT,		0,
		EGL_DMA_BUF_PLANE0_PITCH_EXT,		1920,
		EGL_DMA_BUF_PLANE1_FD_EXT,		in_bufs->fd[0],
		EGL_DMA_BUF_PLANE1_OFFSET_EXT,		(EGLint)(width * height),
		EGL_DMA_BUF_PLANE1_PITCH_EXT,		1920,
		EGL_NONE
	};
	GLuint texture;
	GLfloat up_left_vertices[] = {
	        -1.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
	        -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
	         0.0f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
	         0.0f, 1.0f, 0.0f, 0.0f, 0.0f    // Position4 TexCoord 3
	};
	GLfloat up_right_vertices[] = {
	        0.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
	        0.0f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
	        1.0f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
	        1.0f, 1.0f, 0.0f, 0.0f, 0.0f    // Position4 TexCoord 3
	};
	GLfloat down_left_vertices[] = {
	        -1.0f,  0.0f, 0.0f, 0.0f, 1.0f,  // Position 0 TexCoord 0
	        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
	         0.0f, -1.0f, 0.0f, 1.0f, 0.0f,  // Position 2 TexCoord 2
	         0.0f,  0.0f, 0.0f, 1.0f, 1.0f    // Position4 TexCoord 3
	};
	GLfloat down_right_vertices[] = {
	        0.0f,  0.0f, 0.0f, 0.0f, 1.0f,  // Position 0 TexCoord 0
	        0.0f, -1.0f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
	        1.0f, -1.0f, 0.0f, 1.0f, 0.0f,  // Position 2 TexCoord 2
	        1.0f,  0.0f, 0.0f, 1.0f, 1.0f    // Position4 TexCoord 3
	};
	shader_info shaders[] = {
		{GL_VERTEX_SHADER, nv12_hbi_vshader},
		{GL_FRAGMENT_SHADER, nv12_hbi_fshader},
		{GL_NONE, NULL}
	};
	GLuint programID;

	ret = egl_gbm_init::init();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -INIT_FAILED);

	eglCreateImageKHR = (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");
	ASSERT_TRUE_WITH_RETURN_VAL(eglCreateImageKHR != nullptr, -INIT_FAILED);
	glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");
	ASSERT_TRUE_WITH_RETURN_VAL(glEGLImageTargetTexture2DOES != nullptr, -INIT_FAILED);
	ret = hb_mem_module_open();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -INIT_FAILED);

	ret = eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -INIT_FAILED);

	input_image = eglCreateImageKHR(egl_display, EGL_NO_CONTEXT, EGL_LINUX_DMA_BUF_EXT, NULL, image_attribs);
	ASSERT_TRUE_WITH_RETURN_VAL(input_image != EGL_NO_IMAGE_KHR, -INIT_FAILED);
	ret = eglGetError();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_SUCCESS, -INIT_FAILED);

	glActiveTexture(GL_TEXTURE0);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glGenTextures(1, &texture);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glBindTexture(GL_TEXTURE_EXTERNAL_OES, texture);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);

	glEGLImageTargetTexture2DOES(GL_TEXTURE_EXTERNAL_OES, input_image);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glClear(GL_COLOR_BUFFER_BIT);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	programID = create_program(shaders);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	ret = draw_external_yuv_texture(programID, texture, up_left_vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == SUCCESS, -RUN_FAILED);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	ret = draw_external_yuv_texture(programID, texture, up_right_vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == SUCCESS, -RUN_FAILED);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	ret = draw_external_yuv_texture(programID, texture, down_left_vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == SUCCESS, -RUN_FAILED);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	ret = draw_external_yuv_texture(programID, texture, down_right_vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == SUCCESS, -RUN_FAILED);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);

	ret = eglSwapBuffers(egl_display, egl_surface);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -RUN_FAILED);

	ret = hb_mem_module_close();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -RUN_FAILED);

	if (debug_option) {
		ret = flush_and_dump_gbm_buf();
		if (ret != DUMP_SUCCESS) {
			printf("dump file failed!\n");
		}
	}

	return SUCCESS;
}

int32_t fpga_gpu_4_nv12_joint_pictures_with_hbfd_case(hb_mem_graphic_buf_t *in_bufs,
			uint32_t width, uint32_t height)
{
	int32_t ret;
	egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf gpu_case =
		egl_gbm_gles_4nv12_picture_joint_import_hb_dmabuf(in_bufs, width, height);
	ret = gpu_case.run_case();
	gpu_case.egl_gbm_init::de_init();
	return ret;
}
}

TEST(vio_case_1_or_4_nv12_only_with_hbfd, test) {
	// Fpga gpu single test start
	uint32_t fpga_width = 1920;
	uint32_t fpga_height = 1080;
	// uint64_t nv12_file_size = fpga_width * fpga_height * 3 / 2;
	// uint8_t *fpga_buf;
	int32_t ret = 0;
	const char * picture_file_name = "car_1920x1080_nv12.yuv";
	char picture_file_path[PATH_MAX] = {'\0'};
	uint32_t picture_file_path_name_length = 0;
	hb_mem_graphic_buf_t graph_buf = { 0, };
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN
			| HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;

	picture_file_path_name_length = strlen(picture_dir) + strlen(picture_file_name) + 1;
	if (sizeof(picture_file_path) < picture_file_path_name_length) {
		printf("path name too long:"
		       "picture_dir:%s,"
		       "picture_file_name:%s",
		       picture_dir,
		       picture_file_name);
		ASSERT_TRUE(false);
		return; // This is only for fixing coverity error.
	}

	ret = snprintf(picture_file_path, picture_file_path_name_length, "%s%s",
		       picture_dir, picture_file_name);
	ASSERT_TRUE((uint32_t)ret == picture_file_path_name_length - 1);

	ret = hb_mem_module_open();
	ASSERT_EQ(ret, 0);
	ret = hb_mem_alloc_graph_buf(fpga_width, fpga_height, MEM_PIX_FMT_NV12, flags, 0, 0, &graph_buf);
	ASSERT_EQ(ret, 0);
	ret = read_yuv420sp_file(picture_file_path, graph_buf.virt_addr[0], graph_buf.virt_addr[1], fpga_width * fpga_height);
	ASSERT_EQ(ret, 0);
	ret = hb_mem_flush_buf(graph_buf.fd[0], 0, fpga_width * fpga_height);
	ASSERT_EQ(ret, 0);
	// Fpga gpu single test end

	{
		uint32_t width = fpga_width;
		uint32_t height = fpga_height;

		ASSERT_EQ(vio_case::fpga_gpu_4_nv12_joint_pictures_with_hbfd_case(&graph_buf, width, height), 0);
	}

	// Fpga gpu single test close start
	ret = hb_mem_free_buf(graph_buf.fd[0]);
	ASSERT_EQ(ret, 0);
	ret = hb_mem_module_close();
	ASSERT_EQ(ret, 0);
	// Fpga gpu single test close end
}

namespace gles32_import_hbfd_case {

char nv12_hbi_vshader[] =
	"#version 320 es\n\
	layout(location = 0) in vec3 a_position;\n\
	layout(location = 1) in vec2 a_texCoord;\n\
	out vec2 v_texCoord;\n\
	void main()\n\
	{\n\
		gl_Position = vec4(a_position, 1.0f);\n\
		v_texCoord = a_texCoord;\n\
	}"
	;
char nv12_hbi_fshader[] =
	"#version 320 es\n\
	#extension GL_EXT_YUV_target : require\n\
	precision mediump float;\n\
	in vec2 v_texCoord;\n\
	out vec4 outColor;\n\
	uniform __samplerExternal2DY2YEXT diffuse;\n\
	void main() {\n\
		outColor = texture(diffuse, v_texCoord);\n\
	}"
	;

class gles32_import_hbfd: public egl_gbm_init {
public:
	enum {
		SUCCESS,
		RUN_FAILED,
		VERTICES_NUM = 20
	};
	gles32_import_hbfd(hb_mem_graphic_buf_t *in_bufs, uint32_t width, uint32_t height);
	~gles32_import_hbfd(void);
	int32_t run_case(void);

	hb_mem_graphic_buf_t *in_bufs;
	uint32_t width;
	uint32_t height;
	EGLImage input_image;
	PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES;
};

gles32_import_hbfd::gles32_import_hbfd(hb_mem_graphic_buf_t *in_bufs, uint32_t width, uint32_t height)
	: egl_gbm_init(width, height)
	, in_bufs(in_bufs)
	, width(width)
	, height(height)
	, input_image(NULL)
	, glEGLImageTargetTexture2DOES(nullptr)
{
}

gles32_import_hbfd::~gles32_import_hbfd()
{
}

int32_t gles32_import_hbfd::run_case()
{
	int32_t ret = -1;
	EGLAttrib image_attribs[] = {
		EGL_WIDTH,				(EGLint)width,
		EGL_HEIGHT,				(EGLint)height,
		EGL_LINUX_DRM_FOURCC_EXT,		DRM_FORMAT_NV12,
		EGL_GL_COLORSPACE_KHR,			EGL_GL_COLORSPACE_DEFAULT_EXT,
		EGL_DMA_BUF_PLANE0_FD_EXT,		in_bufs->fd[0],
		EGL_DMA_BUF_PLANE0_OFFSET_EXT,		0,
		EGL_DMA_BUF_PLANE0_PITCH_EXT,		1920,
		EGL_DMA_BUF_PLANE1_FD_EXT,		in_bufs->fd[0],
		EGL_DMA_BUF_PLANE1_OFFSET_EXT,		(EGLint)(width * height),
		EGL_DMA_BUF_PLANE1_PITCH_EXT,		1920,
		EGL_NONE
	};
	GLuint texture = 0;
	GLfloat up_left_vertices[] = {
	        -1.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
	        -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
	         0.0f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
	         0.0f, 1.0f, 0.0f, 0.0f, 0.0f    // Position4 TexCoord 3
	};
	GLushort indices[] = {0, 1, 2, 0, 2, 3};

	shader_info shaders[] = {
		{GL_VERTEX_SHADER, nv12_hbi_vshader},
		{GL_FRAGMENT_SHADER, nv12_hbi_fshader},
		{GL_NONE, NULL}
	};
	GLuint programID = 0;
	GLuint sampler_loc = 0;
	GLuint quad_vb = 0;

	// Init winsys
	ret = egl_gbm_init::init();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -RUN_FAILED);

	// Obtain ext func
	glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");
	ASSERT_TRUE_WITH_RETURN_VAL(glEGLImageTargetTexture2DOES != nullptr, -RUN_FAILED);

	// Make current
	ret = eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -RUN_FAILED);

	// Create egl image
	input_image = eglCreateImage(egl_display, EGL_NO_CONTEXT, EGL_LINUX_DMA_BUF_EXT, NULL, image_attribs);
	ASSERT_TRUE_WITH_RETURN_VAL(input_image != EGL_NO_IMAGE_KHR, -RUN_FAILED);
	ret = eglGetError();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_SUCCESS, -RUN_FAILED);

	// Gen Texture and set parameter
	glActiveTexture(GL_TEXTURE0);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glGenTextures(1, &texture);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glBindTexture(GL_TEXTURE_EXTERNAL_OES, texture);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);

	// Import external Texture
	glEGLImageTargetTexture2DOES(GL_TEXTURE_EXTERNAL_OES, input_image);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);

	// Clear background
	glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glClear(GL_COLOR_BUFFER_BIT);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);

	// Create and use program
	programID = create_program(shaders);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glUseProgram(programID);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	sampler_loc = glGetUniformLocation(programID, "diffuse");
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	glUniform1i(sampler_loc, 0);

	// Prepare vertices
	glGenBuffers(1, &quad_vb);
	glBindBuffer(GL_ARRAY_BUFFER, quad_vb);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * VERTICES_NUM,
		     up_left_vertices, GL_STATIC_DRAW);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glEnableVertexAttribArray(0);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
			      5 * sizeof(GLfloat), 0);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glEnableVertexAttribArray(1);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE,
			5 * sizeof(GLfloat), (void *)(3 * sizeof(GLfloat)));
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);

	// Draw
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);

	// Swap
	ret = eglSwapBuffers(egl_display, egl_surface);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -RUN_FAILED);

	// Debug
	if (debug_option) {
		ret = flush_and_dump_gbm_buf();
		if (ret != DUMP_SUCCESS) {
			printf("dump file failed!\n");
		}
	}

	return SUCCESS;
}
} // gles32_import_hbfd_case

TEST(gles32_import_hbfd_case, test) {
	uint32_t fpga_width = 1920;
	uint32_t fpga_height = 1080;
	int32_t ret = 0;
	const char * picture_file_name = "car_1920x1080_nv12.yuv";
	char picture_file_path[PATH_MAX] = {'\0'};
	uint32_t picture_file_path_name_length = 0;
	hb_mem_graphic_buf_t graph_buf = { 0, };
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN
			| HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;

	picture_file_path_name_length = strlen(picture_dir) + strlen(picture_file_name) + 1;
	if (sizeof(picture_file_path) < picture_file_path_name_length) {
		printf("path name too long:"
		       "picture_dir:%s,"
		       "picture_file_name:%s",
		       picture_dir,
		       picture_file_name);
		ASSERT_TRUE(false);
		return; // This is only for fixing coverity error.
	}

	ret = snprintf(picture_file_path, picture_file_path_name_length, "%s%s",
		       picture_dir, picture_file_name);
	ASSERT_TRUE((uint32_t)ret == picture_file_path_name_length - 1);

	ret = hb_mem_module_open();
	ASSERT_EQ(ret, 0);
	ret = hb_mem_alloc_graph_buf(fpga_width, fpga_height, MEM_PIX_FMT_NV12, flags, 0, 0, &graph_buf);
	ASSERT_EQ(ret, 0);
	ret = read_yuv420sp_file(picture_file_path, graph_buf.virt_addr[0], graph_buf.virt_addr[1], fpga_width * fpga_height);
	ASSERT_EQ(ret, 0);
	ret = hb_mem_flush_buf(graph_buf.fd[0], 0, fpga_width * fpga_height);
	ASSERT_EQ(ret, 0);
	// Fpga gpu single test start
	{
		uint32_t width = fpga_width;
		uint32_t height = fpga_height;

		gles32_import_hbfd_case::gles32_import_hbfd gpu_case(&graph_buf, width, height);
		ret = gpu_case.run_case();
		EXPECT_EQ(ret, 0);
		gpu_case.egl_gbm_init::de_init();
	}
	// Fpga gpu single test end

	ret = hb_mem_free_buf(graph_buf.fd[0]);
	ASSERT_EQ(ret, 0);
	ret = hb_mem_module_close();
	ASSERT_EQ(ret, 0);
}

namespace vio_case_with_initialization
{

class egl_gbm_gles_4nv12_picture_joint: public egl_gbm_init {
public:
	static egl_gbm_gles_4nv12_picture_joint *GetInstance(uint32_t in_width, uint32_t in_height,
							     uint32_t out_width, uint32_t out_height,
							     const char *image_path);
	static void deleteInstance(void);
	int32_t run_case(uint8_t *pym_in_addr);

	// Case internal info.
	enum {
		Y_PLANE			= 0,
		UV_PLANE		= 1,
		NV_12_PLANE_COUNT 	= 2,
		SHADER_NUM 		= 3,
		INDICES_NUM		= 6,
		VERTICES_NUM		= 20
	};
	// ERROR NUM used by egl_gbm_gles_4nv12_picture_joint
	enum {
		SUCCESS,
		INIT_FAILED,
		DRAW_FAILED,
		RUN_FAILED
	};
	// Picture NUM INFO. This case supports only 4 pictures!
	enum {
		PICTURE1,
		PICTURE2,
		PICTURE3,
		PICTURE4,
		PYM_IN_BUFFER_NUM = 4
	};

	uint32_t in_width;
	uint32_t in_height;
	const char *image_path;
	uint8_t cur_picture_index;
	int32_t ret = SUCCESS;
	const char *nv12_vshader =
		"#version 300 es				\n"
		"layout(location = 0) in vec3 a_position;	\n"
		"layout(location = 1) in vec2 a_texCoord;	\n"
		"out vec2 v_texCoord;				\n"
		"void main()					\n"
		"{						\n"
		"	gl_Position = vec4(a_position, 1.0f);	\n"
		"	v_texCoord = a_texCoord;		\n"
		"}						\n"
		;
	const char *nv12_fshader =
		"#version 300 es\n"
		"precision mediump float;\n"
		"in vec2 v_texCoord;\n"
		"layout(location = 0) out vec3 outColor;\n"
		"uniform sampler2D y_texture;\n"
		"uniform sampler2D uv_texture;\n"
		"void main()\n"
		"{\n"
		"	vec3 yuv;\n"
		"	yuv.x = texture(y_texture, v_texCoord).r;\n"
		"	yuv.y = texture(uv_texture, v_texCoord).a;\n"
		"	yuv.z = texture(uv_texture, v_texCoord).r;\n"
		"	outColor = yuv;\n"
		"}\n"
		;
	GLuint textures[PYM_IN_BUFFER_NUM][NV_12_PLANE_COUNT];
	GLuint loaded_img_texture[NV_12_PLANE_COUNT];
	GLfloat up_left_vertices[VERTICES_NUM] = {
	        -1.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
	        -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
	         0.0f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
	         0.0f, 1.0f, 0.0f, 0.0f, 0.0f    // Position4 TexCoord 3
	};
	GLfloat up_right_vertices[VERTICES_NUM] = {
	        0.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
	        0.0f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
	        1.0f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
	        1.0f, 1.0f, 0.0f, 0.0f, 0.0f    // Position4 TexCoord 3
	};
	GLfloat down_left_vertices[VERTICES_NUM] = {
	        -1.0f,  0.0f, 0.0f, 0.0f, 1.0f,  // Position 0 TexCoord 0
	        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
	         0.0f, -1.0f, 0.0f, 1.0f, 0.0f,  // Position 2 TexCoord 2
	         0.0f,  0.0f, 0.0f, 1.0f, 1.0f    // Position4 TexCoord 3
	};
	GLfloat down_right_vertices[VERTICES_NUM] = {
	        0.0f,  0.0f, 0.0f, 0.0f, 1.0f,  // Position 0 TexCoord 0
	        0.0f, -1.0f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
	        1.0f, -1.0f, 0.0f, 1.0f, 0.0f,  // Position 2 TexCoord 2
	        1.0f,  0.0f, 0.0f, 1.0f, 1.0f    // Position4 TexCoord 3
	};
	GLfloat center_vertices[VERTICES_NUM] = {
	         0.4f, -0.4f, 0.0f, 0.0f, 1.0f,  // Position 0 TexCoord 0
	         0.4f,  0.4f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
	        -0.4f,  0.4f, 0.0f, 1.0f, 0.0f,  // Position 2 TexCoord 2
	        -0.4f, -0.4f, 0.0f, 1.0f, 1.0f    // Position4 TexCoord 3
	};
	shader_info shaders[SHADER_NUM] = {
		{GL_VERTEX_SHADER, nv12_vshader},
		{GL_FRAGMENT_SHADER, nv12_fshader},
		{GL_NONE, NULL}
	};
	GLushort indices[INDICES_NUM] = {0, 1, 2, 0, 2, 3};
	GLuint programID = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	GLuint sampler_loc[NV_12_PLANE_COUNT];
	GLuint quad_vb = 0;
private:
	egl_gbm_gles_4nv12_picture_joint(uint32_t in_width, uint32_t in_height,
					 uint32_t out_width, uint32_t out_height,
					 const char *image_path);
	~egl_gbm_gles_4nv12_picture_joint(void);
	egl_gbm_gles_4nv12_picture_joint(const egl_gbm_gles_4nv12_picture_joint &single);
	const egl_gbm_gles_4nv12_picture_joint &operator=(const egl_gbm_gles_4nv12_picture_joint &single);
	int32_t init(void);
	void de_init(void);
	int32_t draw(GLuint *texture_ids, GLfloat *vertices);

	static egl_gbm_gles_4nv12_picture_joint *m_SingleInstance;
	static std::mutex m_Mutex;
};

egl_gbm_gles_4nv12_picture_joint::egl_gbm_gles_4nv12_picture_joint(
	uint32_t in_width, uint32_t in_height, uint32_t out_width,
	uint32_t out_height, const char *image_path)
	: egl_gbm_init(out_width, out_height)
	, in_width(in_width)
	, in_height(in_height)
	, image_path(image_path)
	, cur_picture_index(0)
{
}

egl_gbm_gles_4nv12_picture_joint::~egl_gbm_gles_4nv12_picture_joint(void)
{
}

egl_gbm_gles_4nv12_picture_joint *egl_gbm_gles_4nv12_picture_joint::m_SingleInstance = nullptr;
std::mutex egl_gbm_gles_4nv12_picture_joint::m_Mutex;

egl_gbm_gles_4nv12_picture_joint *egl_gbm_gles_4nv12_picture_joint::GetInstance(uint32_t in_width, uint32_t in_height,
					      uint32_t out_width, uint32_t out_height,
					      const char *image_path)
{
	int32_t ret;

	if (m_SingleInstance == nullptr) {
		std::unique_lock<std::mutex> lock(m_Mutex);
		if (m_SingleInstance == nullptr) {
			m_SingleInstance = new egl_gbm_gles_4nv12_picture_joint(in_width, in_height, out_width, out_height, image_path);
			if (m_SingleInstance != nullptr) {
				ret = m_SingleInstance->egl_gbm_init::init();
				if (ret != 0) {
					deleteInstance();
					printf("egl_gbm_init failed!\n");
					return m_SingleInstance;
				}
				ret = m_SingleInstance->init();
				if (ret != 0) {
					deleteInstance();
					printf("egl_gbm_gles_4nv12_picture_joint init failed!\n");
					return m_SingleInstance;
				}
			} else {
				printf("new egl_gbm_gles_4nv12_picture_joint failed!\n");
				return m_SingleInstance;
			}
		}
	}

	return m_SingleInstance;
}

void egl_gbm_gles_4nv12_picture_joint::deleteInstance()
{
	if (m_SingleInstance) {
		m_SingleInstance->de_init();
		m_SingleInstance->egl_gbm_init::de_init();
		delete m_SingleInstance;
		m_SingleInstance = nullptr;
	} else {
		printf("[WARN]: egl_gbm_gles_4nv12_picture_joint has been deleted, do nothing.\n");
	}
}

int32_t egl_gbm_gles_4nv12_picture_joint::init()
{
	int32_t ret = 0;
	uint32_t loaded_imge_width = 1920;
	uint32_t loaded_imge_height = 1080;
	uint64_t nv12_file_size = loaded_imge_width * loaded_imge_height * 3 / 2;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN |
			HB_MEM_USAGE_CACHED;

	ret = eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -INIT_FAILED);

	//loade image from file
	ret = hb_mem_module_open();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -INIT_FAILED);
	ret = hb_mem_alloc_com_buf(nv12_file_size, flags, &com_buf);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -INIT_FAILED);
	ret = read_packed_file(image_path, com_buf.virt_addr, nv12_file_size);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -INIT_FAILED);
	ret = hb_mem_flush_buf(com_buf.fd, 0, nv12_file_size);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -INIT_FAILED);
	loaded_img_texture[Y_PLANE] = generate_texture(GL_LUMINANCE, GL_LUMINANCE, GL_UNSIGNED_BYTE,
						loaded_imge_width, loaded_imge_height, com_buf.virt_addr);
	loaded_img_texture[UV_PLANE] = generate_texture(GL_LUMINANCE_ALPHA, GL_LUMINANCE_ALPHA, GL_UNSIGNED_BYTE,
						loaded_imge_width / 2, loaded_imge_height / 2,
						com_buf.virt_addr + loaded_imge_width * loaded_imge_height);
	ASSERT_TRUE_WITH_RETURN_VAL(loaded_img_texture[Y_PLANE] != 0, -INIT_FAILED);
	ASSERT_TRUE_WITH_RETURN_VAL(loaded_img_texture[UV_PLANE] != 0, -INIT_FAILED);
	//prepare 4 textures space for pym data in
	for(int32_t i = 0; i < PYM_IN_BUFFER_NUM; ++i) {
		textures[i][Y_PLANE] = generate_texture(GL_LUMINANCE,
			GL_LUMINANCE, GL_UNSIGNED_BYTE, in_width, in_height, com_buf.virt_addr);
		ASSERT_TRUE_WITH_RETURN_VAL(textures[i][Y_PLANE] != 0, -INIT_FAILED);
		textures[i][UV_PLANE] = generate_texture(GL_LUMINANCE_ALPHA,
			GL_LUMINANCE_ALPHA, GL_UNSIGNED_BYTE, in_width / 2,
					in_height / 2, com_buf.virt_addr + in_width * in_height);
		ASSERT_TRUE_WITH_RETURN_VAL(loaded_img_texture[UV_PLANE] != 0, -INIT_FAILED);
	}

	//data has been loaded into gpu driver, release unnecessary space
	ret = hb_mem_free_buf(com_buf.fd);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -INIT_FAILED);
	ret = hb_mem_module_close();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -INIT_FAILED);

	//prepare shader program
	programID = create_program(shaders);
	ASSERT_TRUE_WITH_RETURN_VAL(programID != 0, -INIT_FAILED);
	glUseProgram(programID);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	sampler_loc[Y_PLANE] = glGetUniformLocation(programID, "y_texture");
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	sampler_loc[UV_PLANE] = glGetUniformLocation(programID, "uv_texture");
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	glUniform1i(sampler_loc[Y_PLANE], Y_PLANE);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);
	glUniform1i(sampler_loc[UV_PLANE], UV_PLANE);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);

	//prepare vertex index buffer
	glGenBuffers(1, &quad_vb);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -INIT_FAILED);

	return SUCCESS;
}

void egl_gbm_gles_4nv12_picture_joint::de_init(void)
{
	if (programID != 0)
		glDeleteProgram(programID);
	for (int32_t i = 0; i < NV_12_PLANE_COUNT; ++i) {
		if (loaded_img_texture[i] != 0)
			glDeleteTextures(1, &loaded_img_texture[i]);
	}
	for (int32_t i = 0; i < PYM_IN_BUFFER_NUM; ++i) {
		for (int32_t j = 0; i < NV_12_PLANE_COUNT; ++i) {
			if (loaded_img_texture[i] != 0)
				glDeleteTextures(1, &textures[i][j]);
		}
	}
	if (quad_vb != 0) {
		glDeleteBuffers(1, &quad_vb);
	}
}

int32_t egl_gbm_gles_4nv12_picture_joint::draw(GLuint *texture_ids, GLfloat *vertices)
{
	//prepare vertices
	glBindBuffer(GL_ARRAY_BUFFER, quad_vb);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);//
	glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * VERTICES_NUM,
						vertices, GL_STATIC_DRAW);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);
	glEnableVertexAttribArray(0);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
						5 * sizeof(GLfloat), 0);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);
	glEnableVertexAttribArray(1);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE,
			5 * sizeof(GLfloat), (void *)(3 * sizeof(GLfloat)));
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);
	//prepare texture
	glActiveTexture(GL_TEXTURE0);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);
	glBindTexture(GL_TEXTURE_2D, texture_ids[Y_PLANE]);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);
	glActiveTexture(GL_TEXTURE1);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);
	glBindTexture(GL_TEXTURE_2D, texture_ids[UV_PLANE]);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);
	glDrawElements(GL_TRIANGLES, INDICES_NUM, GL_UNSIGNED_SHORT, indices);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -DRAW_FAILED);

	return SUCCESS;
}

int32_t egl_gbm_gles_4nv12_picture_joint::run_case(uint8_t *pym_in_addr)
{
	int32_t run_ret;
	//read_in texture data
	glBindTexture(GL_TEXTURE_2D, textures[cur_picture_index][Y_PLANE]);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_LUMINANCE, in_width, in_height,
		     0, GL_LUMINANCE, GL_UNSIGNED_BYTE, pym_in_addr);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glBindTexture(GL_TEXTURE_2D, textures[cur_picture_index][UV_PLANE]);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_LUMINANCE_ALPHA,
		     in_width / 2, in_height / 2, 0, GL_LUMINANCE_ALPHA,
		     GL_UNSIGNED_BYTE, pym_in_addr + in_width * in_height);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);

	if (++cur_picture_index < PYM_IN_BUFFER_NUM) {
		return SUCCESS;
	}

	cur_picture_index %= PYM_IN_BUFFER_NUM;
	glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glClear(GL_COLOR_BUFFER_BIT);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);

	//draw 1
	run_ret = draw(textures[PICTURE1], up_left_vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(run_ret == SUCCESS, run_ret);
	//draw 2
	run_ret = draw(textures[PICTURE2], up_right_vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(run_ret == SUCCESS, run_ret);
	//draw 3
	run_ret = draw(textures[PICTURE3], down_left_vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(run_ret == SUCCESS, run_ret);
	//draw 4
	run_ret = draw(textures[PICTURE4], down_right_vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(run_ret == SUCCESS, run_ret);
	//draw car
	run_ret = draw(loaded_img_texture, center_vertices);
	ASSERT_TRUE_WITH_RETURN_VAL(run_ret == SUCCESS, run_ret);

	ret = eglSwapBuffers(egl_display, egl_surface);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -RUN_FAILED);

	if (debug_option) {
		run_ret = flush_and_dump_gbm_buf();
		if (run_ret != DUMP_SUCCESS) {
			printf("dump file failed!\n");
		}
	}

	return SUCCESS;
}
}

int32_t vio_case_run_func(uint32_t in_width, uint32_t in_height, uint32_t out_width,
			  uint32_t out_height, uint8_t *buf, bool delete_class,
			  const char * image_path)
{
	// ERROR_NUM used by vio_case_run_func
	enum {
		SUCCESS,
		INIT_FAILED,
		RUN_FAILED
	};
	int32_t ret;
	vio_case_with_initialization::egl_gbm_gles_4nv12_picture_joint *case_class_ptr = nullptr;

	if (delete_class) {
		vio_case_with_initialization::egl_gbm_gles_4nv12_picture_joint::deleteInstance();
		return SUCCESS;
	}

	case_class_ptr = vio_case_with_initialization::egl_gbm_gles_4nv12_picture_joint::GetInstance(in_width, in_height, out_width, out_height, image_path);
	if (case_class_ptr == nullptr) {
		return -INIT_FAILED;
	}

	ret = case_class_ptr->run_case(buf);
	if (ret != 0) {
		return -RUN_FAILED;
	}

	return SUCCESS;
}

TEST(vio_case_nv12_only_with_virad, test) {
	// Fpga gpu single test start
	uint32_t fpga_width = 1920;
	uint32_t fpga_height = 1080;
	uint64_t nv12_file_size = fpga_width * fpga_height * 3 / 2;
	int32_t ret = 0;
	const char * data_file_name = "pic0_1920x1080_yuv420sp_uv.yuv";
	const char * picture_file_name = "car_1920x1080_nv12.yuv";
	char data_file_path[PATH_MAX] = {'\0'};
	char picture_file_path[PATH_MAX] = {'\0'};
	uint32_t data_file_path_name_length = 0;
	uint32_t picture_file_path_name_length = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN |
			HB_MEM_USAGE_CACHED;

	data_file_path_name_length = strlen(picture_dir) + strlen(data_file_name) + 1;
	picture_file_path_name_length = strlen(picture_dir) + strlen(picture_file_name) + 1;
	if (sizeof(data_file_path) < data_file_path_name_length ||
	    sizeof(picture_file_path) < picture_file_path_name_length) {
		printf("path name too long:"
		       "data_file_path:%s,"
		       "picture_dir:%s,"
		       "picture_file_name:%s",
		       data_file_path,
		       picture_dir,
		       picture_file_name);
		ASSERT_TRUE(false);
		return; // This is only for fixing coverity error.
	}

	ret = snprintf(data_file_path, data_file_path_name_length, "%s%s",
		       picture_dir, data_file_name);
	ASSERT_TRUE((uint32_t)ret == data_file_path_name_length - 1);
	ret = snprintf(picture_file_path, data_file_path_name_length, "%s%s",
		       picture_dir, picture_file_name);
	ASSERT_TRUE((uint32_t)ret == picture_file_path_name_length - 1);

	ret = hb_mem_module_open();
	ASSERT_EQ(ret, 0);
	ret = hb_mem_alloc_com_buf(nv12_file_size, flags, &com_buf);
	ASSERT_EQ(ret, 0);
	ret = read_packed_file(data_file_path, com_buf.virt_addr, nv12_file_size);
	ASSERT_EQ(ret, 0);
	ret = hb_mem_flush_buf(com_buf.fd, 0, nv12_file_size);
	ASSERT_EQ(ret, 0);
	// Fpga gpu single test end

	{
		uint32_t width = fpga_width;
		uint32_t height = fpga_height;
		uint32_t out_width = fpga_width;
		uint32_t out_height = fpga_height;
		uint8_t *buf0 = com_buf.virt_addr;
		uint32_t loop_times = 4;

		for (uint32_t i = 0; i < loop_times; ++i) {
			ASSERT_EQ(vio_case_run_func(width, height, out_width, out_height,
				buf0, false, picture_file_path), 0);
		}

		ASSERT_EQ(vio_case_run_func(0, 0, 0, 0, nullptr, true, nullptr), 0);
	}

	// Fpga gpu single test close start
	hb_mem_free_buf(com_buf.fd);
	hb_mem_module_close();
	// Fpga gpu single test close end
}

TEST(vio_case_nv12_only_with_virad_performance_test, test1) {
	// Fpga gpu single test start
	uint32_t fpga_width = 1920;
	uint32_t fpga_height = 1080;
	uint64_t nv12_file_size = fpga_width * fpga_height * 3 / 2;
	int32_t ret = 0;
	const char * data_file_name = "pic0_1920x1080_yuv420sp_uv.yuv";
	const char * picture_file_name = "car_1920x1080_nv12.yuv";
	char data_file_path[PATH_MAX] = {'\0'};
	char picture_file_path[PATH_MAX] = {'\0'};
	uint32_t data_file_path_name_length = 0;
	uint32_t picture_file_path_name_length = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN |
			HB_MEM_USAGE_CACHED;
	struct timespec start_time, end_time;

	data_file_path_name_length = strlen(picture_dir) + strlen(data_file_name) + 1;
	picture_file_path_name_length = strlen(picture_dir) + strlen(picture_file_name) + 1;
	if (sizeof(data_file_path) < data_file_path_name_length ||
	    sizeof(picture_file_path) < picture_file_path_name_length) {
		printf("path name too long:"
		       "data_file_path:%s,"
		       "picture_dir:%s,"
		       "picture_file_name:%s",
		       data_file_path,
		       picture_dir,
		       picture_file_name);
		ASSERT_TRUE(false);
		return; // This is only for fixing coverity error.
	}

	ret = snprintf(data_file_path, data_file_path_name_length, "%s%s",
		       picture_dir, data_file_name);
	ASSERT_TRUE((uint32_t)ret == data_file_path_name_length - 1);
	ret = snprintf(picture_file_path, data_file_path_name_length, "%s%s",
		       picture_dir, picture_file_name);
	ASSERT_TRUE((uint32_t)ret == picture_file_path_name_length - 1);

	ret = hb_mem_module_open();
	ASSERT_EQ(ret, 0);
	ret = hb_mem_alloc_com_buf(nv12_file_size, flags, &com_buf);
	ASSERT_EQ(ret, 0);
	ret = read_packed_file(data_file_path, com_buf.virt_addr, nv12_file_size);
	ASSERT_EQ(ret, 0);
	ret = hb_mem_flush_buf(com_buf.fd, 0, nv12_file_size);
	ASSERT_EQ(ret, 0);
	// Fpga gpu single test end

	{
		uint32_t width = fpga_width;
		uint32_t height = fpga_height;
		uint32_t out_width = fpga_width;
		uint32_t out_height = fpga_height;
		uint8_t *buf0 = com_buf.virt_addr;
		uint32_t loop_times = 120; // 120 / 4 = 30

		ret = clock_gettime(CLOCK_MONOTONIC, &start_time);
		ASSERT_EQ(ret, 0);
		for (uint32_t i = 0; i < loop_times; ++i) {
			ASSERT_EQ(vio_case_run_func(width, height, out_width, out_height, buf0,
				false, picture_file_path), 0);
		}
		ASSERT_EQ(vio_case_run_func(0, 0, 0, 0, nullptr, true, nullptr), 0);
		ret = clock_gettime(CLOCK_MONOTONIC, &end_time);
		ASSERT_EQ(ret, 0);

		EXPECT_EQ(end_time.tv_sec - start_time.tv_sec, 0);
	}
	// Fpga gpu single test close start
	hb_mem_free_buf(com_buf.fd);
	hb_mem_module_close();
	// Fpga gpu single test close end
}

namespace egl_hbmem_case {

class egl_swap_then_get_hbcom_buf_single_plane: public egl_gbm_init {
public:
	enum {
		SUCCESS,
		RUN_FAILED,
		VERTICES_NUM = 20
	};
	egl_swap_then_get_hbcom_buf_single_plane(uint32_t width, uint32_t height);
	~egl_swap_then_get_hbcom_buf_single_plane(void);
	int32_t run_case(void);

	uint32_t width;
	uint32_t height;
	EGLImage input_image;
};

egl_swap_then_get_hbcom_buf_single_plane::egl_swap_then_get_hbcom_buf_single_plane(uint32_t width, uint32_t height)
	: egl_gbm_init(width, height)
	, width(width)
	, height(height)
	, input_image(NULL)
{
}

egl_swap_then_get_hbcom_buf_single_plane::~egl_swap_then_get_hbcom_buf_single_plane()
{
}

int32_t egl_swap_then_get_hbcom_buf_single_plane::run_case()
{
	int32_t ret = -1;
	int32_t plane_cnt = 0;
	int32_t image_fd;
	struct gbm_bo *front_bo;
	hb_mem_common_buf_t info = {};

	// Init winsys
	ret = egl_gbm_init::init(true);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -RUN_FAILED);

	// Make current
	ret = eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context);

	// Clear background
	glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glClear(GL_COLOR_BUFFER_BIT);

	// Swap
	ret = eglSwapBuffers(egl_display, egl_surface);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -RUN_FAILED);

	front_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)egl_window);
	ASSERT_TRUE_WITH_RETURN_VAL(front_bo != nullptr, -RUN_FAILED);

	plane_cnt = gbm_bo_get_plane_count(front_bo);
	ASSERT_TRUE_WITH_RETURN_VAL(plane_cnt > 0, -RUN_FAILED);

	for (int32_t plane_index = 0; plane_index < plane_cnt; ++plane_index) {
		if (plane_index > 0) {
			ASSERT_TRUE_WITH_RETURN_VAL(image_fd == gbm_bo_get_fd(front_bo), -RUN_FAILED);
		}
		image_fd = gbm_bo_get_fd(front_bo);
		ASSERT_TRUE_WITH_RETURN_VAL(image_fd >= 0, -RUN_FAILED);

		ret = hb_mem_get_com_buf(image_fd, &info);
		ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -RUN_FAILED);
	}

	gbm_surface_release_buffer((struct gbm_surface *)egl_window, front_bo);

	return SUCCESS;
}

class egl_swap_then_get_hbcom_buf_multi_planes: public egl_gbm_init {
public:
	enum {
		SUCCESS,
		RUN_FAILED,
		VERTICES_NUM = 20
	};
	egl_swap_then_get_hbcom_buf_multi_planes(uint32_t width, uint32_t height);
	~egl_swap_then_get_hbcom_buf_multi_planes(void);
	int32_t run_case(void);

	uint32_t width;
	uint32_t height;
};

egl_swap_then_get_hbcom_buf_multi_planes::egl_swap_then_get_hbcom_buf_multi_planes(uint32_t width, uint32_t height)
	: egl_gbm_init(width, height)
	, width(width)
	, height(height)
{
}

egl_swap_then_get_hbcom_buf_multi_planes::~egl_swap_then_get_hbcom_buf_multi_planes()
{
}

int32_t egl_swap_then_get_hbcom_buf_multi_planes::run_case()
{
	int32_t ret = -1;
	int32_t plane_cnt = 0;
	int32_t image_fd;
	struct gbm_bo *front_bo;
	hb_mem_common_buf_t info = {};

	// Init winsys
	ret = egl_gbm_init::init();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -RUN_FAILED);

	// Make current
	ret = eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context);

	// Clear background
	glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glClear(GL_COLOR_BUFFER_BIT);

	// Swap
	ret = eglSwapBuffers(egl_display, egl_surface);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -RUN_FAILED);

	front_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)egl_window);
	ASSERT_TRUE_WITH_RETURN_VAL(front_bo != nullptr, -RUN_FAILED);

	plane_cnt = gbm_bo_get_plane_count(front_bo);
	ASSERT_TRUE_WITH_RETURN_VAL(plane_cnt > 0, -RUN_FAILED);

	for (int32_t plane_index = 0; plane_index < plane_cnt; ++plane_index) {
		image_fd = gbm_bo_get_fd_for_plane(front_bo, plane_index);
		ASSERT_TRUE_WITH_RETURN_VAL(image_fd >= 0, -RUN_FAILED);

		ret = hb_mem_get_com_buf(image_fd, &info);
		ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -RUN_FAILED);
	}

	gbm_surface_release_buffer((struct gbm_surface *)egl_window, front_bo);

	return SUCCESS;
}

class egl_swap_then_get_hbcom_buf_single_plane_write: public egl_gbm_init {
public:
	enum {
		SUCCESS,
		RUN_FAILED,
		VERTICES_NUM = 20
	};
	egl_swap_then_get_hbcom_buf_single_plane_write(uint32_t width, uint32_t height);
	~egl_swap_then_get_hbcom_buf_single_plane_write(void);
	int32_t run_case(void);

	uint32_t width;
	uint32_t height;
	EGLImage input_image;
};

egl_swap_then_get_hbcom_buf_single_plane_write::egl_swap_then_get_hbcom_buf_single_plane_write(uint32_t width, uint32_t height)
	: egl_gbm_init(width, height)
	, width(width)
	, height(height)
	, input_image(NULL)
{
}

egl_swap_then_get_hbcom_buf_single_plane_write::~egl_swap_then_get_hbcom_buf_single_plane_write()
{
}

int32_t egl_swap_then_get_hbcom_buf_single_plane_write::run_case()
{
	int32_t ret = -1;
	int32_t plane_cnt = 0;
	int32_t image_fd;
	struct gbm_bo *front_bo;
	hb_mem_common_buf_t info = {};

	// Init winsys
	ret = egl_gbm_init::init(true);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -RUN_FAILED);

	// Make current
	ret = eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context);

	// Clear background
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -RUN_FAILED);
	glClear(GL_COLOR_BUFFER_BIT);

	// Swap
	ret = eglSwapBuffers(egl_display, egl_surface);
	ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -RUN_FAILED);

	front_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)egl_window);
	ASSERT_TRUE_WITH_RETURN_VAL(front_bo != nullptr, -RUN_FAILED);

	plane_cnt = gbm_bo_get_plane_count(front_bo);
	ASSERT_TRUE_WITH_RETURN_VAL(plane_cnt > 0, -RUN_FAILED);

	for (int32_t plane_index = 0; plane_index < plane_cnt; ++plane_index) {
		if (plane_index > 0) {
			ASSERT_TRUE_WITH_RETURN_VAL(image_fd == gbm_bo_get_fd(front_bo), -RUN_FAILED);
		}
		image_fd = gbm_bo_get_fd(front_bo);
		ASSERT_TRUE_WITH_RETURN_VAL(image_fd >= 0, -RUN_FAILED);

		ret = hb_mem_get_com_buf(image_fd, &info);
		ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -RUN_FAILED);

		for (uint64_t size_index = 0; size_index < info.size; ++size_index)
		{
			// glClearColor set all pixel value to 255
			ASSERT_TRUE_WITH_RETURN_VAL(info.virt_addr[size_index] == 255, -RUN_FAILED);
		}

		for (uint64_t size_index = 0; size_index < info.size; ++size_index)
		{
			info.virt_addr[size_index] = 2;
		}
	}

	gbm_surface_release_buffer((struct gbm_surface *)egl_window, front_bo);

	return SUCCESS;
}

TEST(egl_swap_then_get_hbcom_buf, test) {
	egl_swap_then_get_hbcom_buf_single_plane single_plane_case(1920, 1080);
	egl_swap_then_get_hbcom_buf_multi_planes multi_plane_case(1920, 1080);

	EXPECT_EQ(single_plane_case.run_case(), egl_swap_then_get_hbcom_buf_single_plane::SUCCESS);
	single_plane_case.de_init();

	EXPECT_EQ(multi_plane_case.run_case(), egl_swap_then_get_hbcom_buf_multi_planes::SUCCESS);
	multi_plane_case.de_init();
}

TEST(egl_swap_then_get_hbcom_buf_then_write, test) {
	egl_swap_then_get_hbcom_buf_single_plane_write single_plane_wirte_case(1920, 1080);

	EXPECT_EQ(single_plane_wirte_case.run_case(), egl_swap_then_get_hbcom_buf_single_plane::SUCCESS);
	single_plane_wirte_case.de_init();
}
} // egl_hbmem_case