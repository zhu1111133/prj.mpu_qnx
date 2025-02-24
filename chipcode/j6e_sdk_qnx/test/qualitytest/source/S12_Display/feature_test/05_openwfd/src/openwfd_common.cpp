#include <getopt.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <gtest/gtest.h>
#include <string.h>
#include <assert.h>

#include "openwfd_common.h"

test_openwfd_ctx_t g_openwfd_ctx = { 0 };


OWFint OWF_Image_GetFormatPadding(OWF_PIXEL_FORMAT format)
{
    OWFint                  padding = 1;

    switch (format)
    {
        case OWF_IMAGE_ARGB_INTERNAL:
        {
            padding = sizeof(OWFpixel);
            break;
        }

        case OWF_IMAGE_ARGB8888:
        case OWF_IMAGE_XRGB8888:
        case OWF_IMAGE_L32:
        {
            padding = 4;
            break;
        }

        /*
        case OWF_IMAGE_RGB888:
        {
            return 3;
        }
        */

        case OWF_IMAGE_RGB565:
        case OWF_IMAGE_L16:
        {
            padding = 2;
            break;
        }

        case OWF_IMAGE_L8:
        {
            padding = 1;
            break;
        }

        case OWF_IMAGE_L1:
        {
            /* Use negative numbers for divisor, e.g., -8 = 1/8. */
            /* L1 is 1 bit alpha, LSB->MSB, each row padded to 32-bit
             * boundary. */
            padding = 4;
            break;
        }
        default:
        {
            break;
        }
    }
    // OWF_ASSERT(padding);
    return padding;
}


WFDEGLImage createNativeImage(int width, int height, OWF_PIXEL_FORMAT format,
			      void *data)
{
	/**
 	OWF_IMAGE_NOT_SUPPORTED = 0,
    OWF_IMAGE_ARGB8888      = 0x8888,
    OWF_IMAGE_XRGB8888      = 0xf888,
    OWF_IMAGE_RGB888        = 0x888,
    OWF_IMAGE_RGB565        = 0x565,
    OWF_IMAGE_L32           = 0xA32,
    OWF_IMAGE_L16           = 0xA16,
    OWF_IMAGE_L8            = 0xA8,
    OWF_IMAGE_L1            = 0xA1,
    OWF_IMAGE_ARGB_INTERNAL = 0x666 // OWFpixel rep
	OWF_PIXEL_FORMAT
	*/
	OWF_IMAGE_FORMAT imgf;
	OWF_IMAGE	*image = NULL;
	WFDint		 stride, numBytes;

	imgf.pixelFormat = format;
	imgf.linear = OWF_FALSE;
	imgf.premultiplied = OWF_TRUE;
	imgf.rowPadding = OWF_Image_GetFormatPadding(imgf.pixelFormat);

	image = OWF_Image_Create(width, height, &imgf, NULL, 0);
	assert(image != OWF_INVALID_HANDLE);

	/* overflow if size2 < size1 */
	stride = OWF_Image_GetStride(width, &imgf, 0);
	numBytes = stride * height;

	if (!image || !(image->data) || numBytes < stride) {
		OWF_Image_Destroy(image);
		image->data = NULL;
		free(image);
		image = NULL;
	} else {
		if (data) {
			memcpy(image->data, data, numBytes);
		}
	}

	return image;
}

void destroyNativeImage(WFDEGLImage image)
{
	if (image != NULL) {
		OWF_Image_Destroy((OWF_IMAGE *)image);
		image = NULL;
	}
}

int32_t test_openwfd_cfg_roi(test_openwfd_node_t *openwfd_node,
			     int32_t		  pipeline_id)
{
	int32_t *x;
	int32_t *y;
	int32_t *w;
	int32_t *h;
	int32_t *src_w;
	int32_t *src_h;
	int32_t	 scope = 0;

	x = &openwfd_node->roi_rect[pipeline_id][0];
	y = &openwfd_node->roi_rect[pipeline_id][1];
	w = &openwfd_node->roi_rect[pipeline_id][2];
	h = &openwfd_node->roi_rect[pipeline_id][3];
	src_w = &openwfd_node->width[pipeline_id];
	scope = *src_w / 4;
	if (*x < scope) {
		*x = *x + 16;
		*y = *y + 16;
		*w = *w - 16;
		*h = *h - 16;
	}

	wfdSetPipelineAttribiv(openwfd_node->dev,
			       openwfd_node->pipeline[pipeline_id],
			       WFD_PIPELINE_SOURCE_RECTANGLE, 4,
			       openwfd_node->roi_rect[pipeline_id]);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"Failed to set source rectangle.");

	return 0;
}

int32_t test_openwfd_cfg_xpos(test_openwfd_node_t *openwfd_node,
			      int32_t		   pipeline_id)
{
	int32_t *x;
	int32_t *y;
	int32_t	 w = 1920;

	int32_t scope = 0;

	x = &openwfd_node->xpos_rect[pipeline_id][0];
	y = &openwfd_node->xpos_rect[pipeline_id][1];
	scope = w / 4;
	if (*x < scope) {
		*x = *x + 16;
		*y = *y + 16;
	}

	wfdSetPipelineAttribiv(openwfd_node->dev,
			       openwfd_node->pipeline[pipeline_id],
			       WFD_PIPELINE_DESTINATION_RECTANGLE, 4,
			       openwfd_node->xpos_rect[pipeline_id]);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"Failed to set destination rectangle.");

	return 0;
}

int32_t test_openwfd_cfg_alpha(test_openwfd_node_t *openwfd_node,
			       int32_t		    pipeline_id)
{
	if (openwfd_node->alpha > 0) {
		openwfd_node->alpha -= 5;
	}
	wfdSetPipelineAttribi(openwfd_node->dev,
			      openwfd_node->pipeline[pipeline_id],
			      WFD_PIPELINE_GLOBAL_ALPHA, openwfd_node->alpha);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"Failed to set global alpha.");

	return 0;
}

int32_t test_openwfd_cfg_gamma(test_openwfd_node_t *openwfd_node)
{
	WFDfloat gamma_range[2] = { 0.0 };

	wfdGetPortAttribfv(openwfd_node->dev, openwfd_node->port,
			   WFD_PORT_GAMMA_RANGE, 2, gamma_range);

	openwfd_node->gamma_val += 0.2;
	if (openwfd_node->gamma_val > gamma_range[1]) {
		openwfd_node->gamma_val = gamma_range[0];
	}

	wfdSetPortAttribf(openwfd_node->dev, openwfd_node->port, WFD_PORT_GAMMA,
			  openwfd_node->gamma_val);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"Failed to set gamma.");

	wfdDeviceCommit(openwfd_node->dev, WFD_COMMIT_ENTIRE_PORT,
		WFD_INVALID_HANDLE);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"ret=%d, Failed to commit gamma cfg changes.", openwfd_node->dev)
	return 0;
}

int32_t test_openwfd_cfg_mask(test_openwfd_node_t *openwfd_node,
			      int32_t		   pipeline_id)
{
	if (openwfd_node->variate) {
		wfdBindMaskToPipeline(openwfd_node->dev,
				      openwfd_node->pipeline[pipeline_id],
				      openwfd_node->mask[pipeline_id],
				      WFD_TRANSITION_IMMEDIATE);
		FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
			"Failed to wfdBindMaskToPipeline.");
		openwfd_node->variate = 0;
	} else {
		wfdBindMaskToPipeline(openwfd_node->dev,
				      openwfd_node->pipeline[pipeline_id],
				      WFD_INVALID_HANDLE,
				      WFD_TRANSITION_IMMEDIATE);
		FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
			"Failed to wfdBindMaskToPipeline.");
		openwfd_node->variate = 1;
	}

	return 0;
}

int32_t test_openwfd_configure(test_openwfd_node_t *openwfd_node)
{
	int    ret = 0;
	WFDint attribValue;
	if (openwfd_node->wfd_static_cfg & DISPLAY_CFG_S_UPSCALE) {
		printf("NULL\n");
	}
	for (int32_t i = 0; i < MAX_LAYER_NUM; i++) {
		if (g_openwfd_ctx.pipe_mask & (1 << i)) {
			// Horizontal line flip
			if (openwfd_node->wfd_static_cfg & DISPLAY_CFG_S_FLIP) {
				attribValue = wfdGetPipelineAttribi(
					openwfd_node->dev,
					openwfd_node->pipeline[i],
					WFD_PIPELINE_FLIP);
				test_debug(DISPLAY_TAG, "flip %d\n",
					   attribValue);
				attribValue = 1;
				wfdSetPipelineAttribi(openwfd_node->dev,
						      openwfd_node->pipeline[i],
						      WFD_PIPELINE_FLIP,
						      attribValue);
				FAIL_IF(wfdGetError(openwfd_node->dev) !=
						WFD_ERROR_NONE,
					"Failed to SetPipelineAttribi.");
			}
			// Vertical reversal
			if (openwfd_node->wfd_static_cfg &
			    DISPLAY_CFG_S_MIRROR) {
				attribValue = wfdGetPipelineAttribi(
					openwfd_node->dev,
					openwfd_node->pipeline[i],
					WFD_PIPELINE_MIRROR);
				test_debug(DISPLAY_TAG, "flip %d\n",
					   attribValue);
				attribValue = 1;
				wfdSetPipelineAttribi(openwfd_node->dev,
						      openwfd_node->pipeline[i],
						      WFD_PIPELINE_MIRROR,
						      attribValue);
				FAIL_IF(wfdGetError(openwfd_node->dev) !=
						WFD_ERROR_NONE,
					"Failed to SetPipelineAttribi.");
			}
			if (openwfd_node->wfd_static_cfg &
			    DISPLAY_CFG_D_PIPELINE_MASK) {
				ret = test_openwfd_cfg_mask(openwfd_node, i);
				FAIL_IF(ret, "Failed test_openwfd_cfg_mask.");
			}
			if (openwfd_node->wfd_static_cfg & DISPLAY_CFG_S_ROI ||
			    openwfd_node->wfd_dynamic_cfg & DISPLAY_CFG_D_ROI) {
				ret = test_openwfd_cfg_roi(openwfd_node, i);
				FAIL_IF(ret, "Failed test_openwfd_cfg_roi.");
			}
			if (openwfd_node->wfd_static_cfg & DISPLAY_CFG_S_XPOS ||
			    openwfd_node->wfd_dynamic_cfg &
				    DISPLAY_CFG_D_XPOS) {
				ret = test_openwfd_cfg_xpos(openwfd_node, i);
				FAIL_IF(ret, "Failed test_openwfd_cfg_xpos.");
			}
			if (openwfd_node->wfd_dynamic_cfg &
			    DISPLAY_CFG_D_PIPELINE_ALPHA) {
				ret = test_openwfd_cfg_alpha(openwfd_node, i);
				FAIL_IF(ret,
					"Failed test_openwfd_cfg_alpha.");
			}
			wfdDeviceCommit(openwfd_node->dev, WFD_COMMIT_ENTIRE_PORT,
				WFD_INVALID_HANDLE);
			FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
				"ret=%d, Failed to commit config changes.", openwfd_node->dev)
		}
	}

	if (openwfd_node->wfd_dynamic_cfg & DISPLAY_CFG_D_OUTPUT_GAMMA) {
		ret = test_openwfd_cfg_gamma(openwfd_node);
		FAIL_IF(ret, "Failed test_openwfd_cfg_alpha.");
	}

	return 0;
}

int32_t test_openwfd_commit(test_openwfd_node_t *openwfd_node)
{
	int32_t frame_count = 0;
	if (openwfd_node->wfd_static_cfg) {
		test_openwfd_configure(openwfd_node);
	}

	while (check_end(g_openwfd_ctx.end_time, g_openwfd_ctx.run_time)) {
		test_debug(DISPLAY_TAG, "frame_count:%d", frame_count);
		// wfdDeviceCommit(openwfd_node->dev, WFD_COMMIT_ENTIRE_PORT,
		// 		WFD_INVALID_HANDLE);
		// FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		// 	"ret=%d, Failed to commit changes.", openwfd_node->dev)

		sleep(1);
		frame_count++;
		if (frame_count % 3 == 0 && openwfd_node->wfd_dynamic_cfg) {
			test_openwfd_configure(openwfd_node);
		}
	}

	return 0;
}

void *test_openwfd_commit_thread(void *arg)
{
	int32_t		     ret = 0;
	test_openwfd_node_t *openwfd_node = (test_openwfd_node_t *)arg;

	ret = test_openwfd_commit(openwfd_node);
	EXPECT_EQ(ret, 0);

	pthread_exit(NULL);
}

int32_t test_openwfd_cfg_pipeline(test_openwfd_node_t *openwfd_node)
{
	int32_t ret = 0;
	WFDint	size = 0;
	WFDint	numPipelines = 0;

	/* Get list of pipelines */
	numPipelines = wfdEnumeratePipelines(openwfd_node->dev, NULL, 0, NULL);
	if (numPipelines > 0) {
		openwfd_node->pipelineIds =
			(WFDint *)malloc(sizeof(WFDint) * numPipelines);
		if (!openwfd_node->pipelineIds) {
			test_err(DISPLAY_TAG, "Failed malloc pipelineIds.");
			return -1;
		}
	} else {
		test_err(DISPLAY_TAG, "numPipelines <=0.");
		return -1;
	}
	size = wfdEnumeratePipelines(openwfd_node->dev,
				     openwfd_node->pipelineIds, numPipelines,
				     NULL);
	test_debug(DISPLAY_TAG, "numPipelines:%d", numPipelines);
	for (int i = 0; i < numPipelines; i++) {
		if (g_openwfd_ctx.pipe_mask & (1 << i) && numPipelines > i) {
			// prepare for input data
			test_debug(DISPLAY_TAG, "pipe_mask:%d", i);
			ret = read_image_file(openwfd_node->img_file[i],
					      &openwfd_node->data[i]);
			FAIL_IF(ret, "Failed read_image_file:%s." , openwfd_node->img_file[i]);

			openwfd_node->pipeline[i] = wfdCreatePipeline(
				openwfd_node->dev, openwfd_node->pipelineIds[i],
				NULL);
			FAIL_IF(wfdGetError(openwfd_node->dev) !=
					WFD_ERROR_NONE,
				"Failed to create pipeline.");

			/* use native interface to create native image */
			openwfd_node->image[i] = createNativeImage(
				openwfd_node->width[i], openwfd_node->height[i],
				openwfd_node->format[i],
				(void *)openwfd_node->data[i]);

			openwfd_node->source[i] = wfdCreateSourceFromImage(
				openwfd_node->dev, openwfd_node->pipeline[i],
				openwfd_node->image[i], NULL);
			FAIL_IF(wfdGetError(openwfd_node->dev) !=
					WFD_ERROR_NONE,
				"Failed to create source from image:%p.", openwfd_node->image[i]);

			openwfd_node->mask[i] = wfdCreateMaskFromImage(
				openwfd_node->dev, openwfd_node->pipeline[i],
				openwfd_node->image[i], NULL);
			FAIL_IF(wfdGetError(openwfd_node->dev) !=
					WFD_ERROR_NONE,
				"Failed to wfdCreateMaskFromImage.");

			wfdSetPipelineAttribi(openwfd_node->dev,
					      openwfd_node->pipeline[i],
					      WFD_PIPELINE_TRANSPARENCY_ENABLE,
					      WFD_TRANSPARENCY_SOURCE_COLOR);
			FAIL_IF(wfdGetError(openwfd_node->dev) !=
					WFD_ERROR_NONE,
				"Failed to enable transparency.");

			wfdBindSourceToPipeline(openwfd_node->dev,
						openwfd_node->pipeline[i],
						openwfd_node->source[i],
						WFD_TRANSITION_IMMEDIATE, NULL);
			FAIL_IF(wfdGetError(openwfd_node->dev) !=
					WFD_ERROR_NONE,
				"Failed to bind image.");

			wfdBindPipelineToPort(openwfd_node->dev,
					      openwfd_node->port,
					      openwfd_node->pipeline[i]);
			FAIL_IF(wfdGetError(openwfd_node->dev) !=
					WFD_ERROR_NONE,
				"Failed to bind pipeline to port.");

			wfdSetPipelineAttribiv(openwfd_node->dev,
					       openwfd_node->pipeline[i],
					       WFD_PIPELINE_SOURCE_RECTANGLE, 4,
					       openwfd_node->roi_rect[i]);
			
			FAIL_IF(wfdGetError(openwfd_node->dev) !=
					WFD_ERROR_NONE,
				"Failed to set source rectangle.");

			wfdSetPipelineAttribiv(
				openwfd_node->dev, openwfd_node->pipeline[i],
				WFD_PIPELINE_DESTINATION_RECTANGLE, 4,
				openwfd_node->xpos_rect[i]);
			FAIL_IF(wfdGetError(openwfd_node->dev) !=
					WFD_ERROR_NONE,
				"Failed to set destination rectangle.");
		}
	}

	free(openwfd_node->pipelineIds);
	openwfd_node->pipelineIds = NULL;

	return 0;
}

int32_t test_openwfd_init(test_openwfd_node_t *openwfd_node)
{
	WFDint	 deviceId = 0;
	WFDint	 numPorts = 0;
	WFDint	 attribValue;
	char	*DEVICE_ID = NULL;
	WFDint	 numDevs = 0;
	WFDint	 size = 0;
	WFDint	 numPortModes = 0;
	WFDfloat clearColor[3] = { 1.0f, 1.0f, 1.0f };
	openwfd_node->dev = WFD_INVALID_HANDLE;
	openwfd_node->port = WFD_INVALID_HANDLE;

	for (int32_t i = 0; i < MAX_LAYER_NUM; i++) {
		openwfd_node->pipeline[i] = WFD_INVALID_HANDLE;
		openwfd_node->source[i] = WFD_INVALID_HANDLE;
		openwfd_node->image[i] = WFD_INVALID_HANDLE;
		openwfd_node->mask[i] = WFD_INVALID_HANDLE;
	}

	// Specify wayland or drm through an environment variable
	DEVICE_ID = getenv("DEFAULT_DEVICE");
	if (DEVICE_ID) {
		deviceId = (WFDint)atoi(DEVICE_ID);
	} else {
		deviceId = WFD_DEFAULT_DEVICE_ID;
	}
	
	/* Get list of devices */
	numDevs = wfdEnumerateDevices(NULL, 0, NULL);
	FAIL_IF(numDevs <= 0, "Invalid number of devices.");
	if (numDevs > openwfd_node->dev_id) {
		openwfd_node->devIds =
			(WFDint *)malloc(sizeof(WFDint) * numDevs);
		size = wfdEnumerateDevices(openwfd_node->devIds, numDevs, NULL);

        test_info(DISPLAY_TAG, "openwfd_node->devIds[%d]:%d", openwfd_node->dev_id, openwfd_node->devIds[openwfd_node->dev_id]);
		//	Select correct device and create it
		openwfd_node->dev = wfdCreateDevice(
			openwfd_node->devIds[openwfd_node->dev_id], NULL);
		FAIL_IF(openwfd_node->dev == WFD_INVALID_HANDLE,
			"Failed to create default device.");
		free(openwfd_node->devIds);
		openwfd_node->devIds = NULL;
	} else {
		/* Create device */
		test_info(DISPLAY_TAG, "deviceId%d", deviceId);
		openwfd_node->dev = wfdCreateDevice(deviceId, NULL);
		FAIL_IF(openwfd_node->dev == WFD_INVALID_HANDLE,
			"Failed to create default device.");
	}

	/* Read a device attribute */
	attribValue = wfdGetDeviceAttribi(openwfd_node->dev, WFD_DEVICE_ID);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"Failed to get WFD_DEVICE_ID.");

	/* Get list of available ports */
	numPorts = wfdEnumeratePorts(openwfd_node->dev, NULL, 0, NULL);
	openwfd_node->portIds = (WFDint *)malloc(sizeof(WFDint) * numPorts);
	if (!openwfd_node->portIds) {
		test_err(DISPLAY_TAG, "Failed malloc portIds.");
		return -1;
	}
	size = wfdEnumeratePorts(openwfd_node->dev, openwfd_node->portIds,
				 numPorts, NULL);

	/* Create first port */
	openwfd_node->port = wfdCreatePort(openwfd_node->dev,
					   openwfd_node->portIds[0], NULL);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"Failed to create port.");
	free(openwfd_node->portIds);
	openwfd_node->portIds = NULL;

	/* Get port modes */
	numPortModes =
		wfdGetPortModes(openwfd_node->dev, openwfd_node->port, NULL, 0);
	openwfd_node->portModes =
		(WFDPortMode *)malloc(sizeof(WFDPortMode) * numPortModes);
	if (!openwfd_node->portModes) {
		test_err(DISPLAY_TAG, "Failed malloc portModes.");
		return -1;
	}
	size = wfdGetPortModes(openwfd_node->dev, openwfd_node->port,
			       openwfd_node->portModes, numPortModes);

	/* Print port mode info */

	/* Set port mode and port power mode */
	wfdSetPortMode(openwfd_node->dev, openwfd_node->port,
		       openwfd_node->portModes[0]);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"Failed to set port mode\n");
	wfdSetPortAttribi(openwfd_node->dev, openwfd_node->port,
			  WFD_PORT_POWER_MODE, WFD_POWER_MODE_ON);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"Failed to set port power mode ON.");

	wfdSetPortAttribfv(openwfd_node->dev, openwfd_node->port,
			   WFD_PORT_BACKGROUND_COLOR, 3, clearColor);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"Failed to set port background color.");

	free(openwfd_node->portModes);
	openwfd_node->portModes = NULL;

	wfdDeviceCommit(openwfd_node->dev, WFD_COMMIT_ENTIRE_PORT,
		WFD_INVALID_HANDLE);
	FAIL_IF(wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE,
		"ret=%d, Failed to commit init changes.", openwfd_node->dev)
	return 0;
}

int32_t test_openwfd_deinit(test_openwfd_node_t *openwfd_node)
{
	for (int32_t i = 0; i < MAX_LAYER_NUM; i++) {
		if (g_openwfd_ctx.pipe_mask & (1 << i)) {
			if (openwfd_node->pipeline[i] != WFD_INVALID_HANDLE) {
				/* Example of how to release a pipeline */
				wfdBindMaskToPipeline(openwfd_node->dev,
						      openwfd_node->pipeline[i],
						      WFD_INVALID_HANDLE,
						      WFD_TRANSITION_IMMEDIATE);
				wfdBindSourceToPipeline(
					openwfd_node->dev,
					openwfd_node->pipeline[i],
					WFD_INVALID_HANDLE,
					WFD_TRANSITION_IMMEDIATE, NULL);

				/* Changes can also be applied to pipeline only */
				wfdDeviceCommit(openwfd_node->dev,
						WFD_COMMIT_PIPELINE,
						openwfd_node->pipeline[i]);
				if (wfdGetError(openwfd_node->dev) !=
				    WFD_ERROR_NONE) {
					test_err(DISPLAY_TAG,
						 "Failed to commit changes");
				}

				wfdDestroyPipeline(openwfd_node->dev,
						   openwfd_node->pipeline[i]);
				openwfd_node->pipeline[i] = WFD_INVALID_HANDLE;

				if (openwfd_node->source[i] !=
				    WFD_INVALID_HANDLE) {
					wfdDestroySource(
						openwfd_node->dev,
						openwfd_node->source[i]);
					openwfd_node->source[i] =
						WFD_INVALID_HANDLE;
				}

				destroyNativeImage(openwfd_node->image[i]);
			}
		}
	}

	if (openwfd_node->port != WFD_INVALID_HANDLE) {
		/* Example of how to release a port */
		/* turn port off */
		wfdSetPortAttribi(openwfd_node->dev, openwfd_node->port,
				  WFD_PORT_POWER_MODE, WFD_POWER_MODE_OFF);
		if (wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE) {
			test_err(DISPLAY_TAG,
				 "Failed to set port power mode OFF.");
		}
		wfdDeviceCommit(openwfd_node->dev, WFD_COMMIT_ENTIRE_PORT,
				openwfd_node->port);
		if (wfdGetError(openwfd_node->dev) != WFD_ERROR_NONE) {
			test_err(DISPLAY_TAG,
				 "Failed to commit port changes.");
		}

		wfdDestroyPort(openwfd_node->dev, openwfd_node->port);
		openwfd_node->port = WFD_INVALID_HANDLE;
	}

	if (openwfd_node->dev != WFD_INVALID_HANDLE) {
		wfdDestroyDevice(openwfd_node->dev);
		openwfd_node->dev = WFD_INVALID_HANDLE;
	}

	if (openwfd_node->devIds) {
		free(openwfd_node->devIds);
		openwfd_node->devIds = NULL;
	}

	if (openwfd_node->portModes) {
		free(openwfd_node->portModes);
		openwfd_node->portModes = NULL;
	}

	if (openwfd_node->pipelineIds) {
		free(openwfd_node->pipelineIds);
		openwfd_node->pipelineIds = NULL;
	}

	if (openwfd_node->portIds) {
		free(openwfd_node->portIds);
		openwfd_node->portIds = NULL;
	}

	return 0;
}
