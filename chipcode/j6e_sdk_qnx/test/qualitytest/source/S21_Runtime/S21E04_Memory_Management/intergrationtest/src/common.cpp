/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
//#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <sys/mman.h>
#include "include/common.h"
#include <sys/syscall.h>
#include <stdio.h>
#include <string>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#define gettid() syscall(SYS_gettid)

#define TAG "[COMMON]"
#define PID_NAME "hbmemTest"

using namespace ::testing;

//check by cat heaps
int64_t avail_heap_flag[MAX_HEAP_NUM] = {
						0LL,
						HB_MEM_USAGE_PRIV_HEAP_DMA,
						HB_MEM_USAGE_PRIV_HEAP_RESERVED,
						//HB_MEM_USAGE_PRIV_HEAP_SRAM,
						HB_MEM_USAGE_PRIV_HEAP_2_RESERVED,
/* 						HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT,
						HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC,
#ifdef CONFIG_HOBOT_HOST
						HB_MEM_USAGE_PRIV_HEAP_SHARE,
#endif */
						0x4000000000LL,
					};

//check by cat heaps
int64_t avail_hw_flag[MAX_HW_NUM] = {
						0LL,
						HB_MEM_USAGE_HW_CIM,
						HB_MEM_USAGE_HW_PYRAMID,
						HB_MEM_USAGE_HW_GDC,
						HB_MEM_USAGE_HW_STITCH,
						HB_MEM_USAGE_HW_OPTICAL_FLOW,
						HB_MEM_USAGE_HW_BPU,
						HB_MEM_USAGE_HW_ISP,
						HB_MEM_USAGE_HW_DISPLAY,
						HB_MEM_USAGE_HW_VIDEO_CODEC,
						HB_MEM_USAGE_HW_JPEG_CODEC,
						HB_MEM_USAGE_HW_VDSP,
						HB_MEM_USAGE_HW_GDC_OUT,
						HB_MEM_USAGE_HW_IPC,
						HB_MEM_USAGE_HW_PCIE,
						HB_MEM_USAGE_HW_YNR,
						0x00800000LL,
					};

//check by get graph info
int32_t graph_buf_w[HB_MEM_GRAPH_BUF_WH_TYPE_NUM] = {
						960,	//540P
						1280,	//720P
						1920,	//1080P
						2560,	//1440P
						3840,	//2160P
						2048,	//2K
						4096,	//4K
						3656,	//4K
					};

//check by get graph info
int32_t graph_buf_h[HB_MEM_GRAPH_BUF_WH_TYPE_NUM] = {
						540,
						720,
						1080,
						1440,
						2160,
						1080,
						3112,
						2664,
					};

//check by read memory data
int64_t avalid_initial_flag[MAX_INIT_FLAG_NUM] = {
						HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_MAP_UNINITIALIZED,	//initial
						HB_MEM_USAGE_MAP_UNINITIALIZED,	//uninitial
						HB_MEM_USAGE_MAP_INITIALIZED,	//initial
						0LL,	//uninitial
					};

//check by read devmem data
int64_t avalid_cache_flag[MAX_CACHE_FLAG_NUM] = {
						0LL,
						HB_MEM_USAGE_CACHED,
					};

//check by read
int64_t avalid_read_flag[MAX_READ_FLAG_NUM] = {
						HB_MEM_USAGE_CPU_READ_NEVER,
						HB_MEM_USAGE_CPU_READ_OFTEN,
					};

//check by write
int64_t avalid_write_flag[MAX_WRITE_FLAG_NUM] = {
						HB_MEM_USAGE_CPU_WRITE_NEVER,
						HB_MEM_USAGE_CPU_WRITE_OFTEN,
					};

//check flag
int64_t avalid_pool_flag[MAX_POOL_FLAG_NUM] = {
						0LL,
						HB_MEM_USAGE_MEM_POOL,
						HB_MEM_USAGE_MEM_SHARE_POOL,
						HB_MEM_USAGE_MEM_POOL | HB_MEM_USAGE_MEM_SHARE_POOL,
					};

#define ION_MODULE_TYPE_BPU        0x1		/**< the module type of BPU */
#define ION_MODULE_TYPE_VPU        0x2		/**< the module type of VPU */
#define ION_MODULE_TYPE_JPU        0x3		/**< the module type of JPU */

char _vio_data_type[MAX_HW_NAME_NUM][20] = {
	"ipuds0_other", "ipuds1", "ipuds2", "ipuds3", "ipuds4",
	"ipuus", "pymfb", "pymdata", "siffb", "sifraw",
	"sifyuv", "ispyuv", "gdc", "idu", "gdcfb",
	"pymlayer", "rgn", "bpu0", "bpu1", "vpu",
	"vpu0", "vpu1", "vpu2", "vpu3", "vpu4",
	"cimdma", "ispraw", "ispstat", "stitch", "lkof",
	"jpu", "vdsp", "ipc", "pcie", "ynr",
	"other",
};

#define ION_MODULE_TYPE_BIT_SHIFT  28	/**< the shift bits of ion module type.*/
#define ION_MODULE_TYPE_INTERNAL   0x0	/**< the internal module type.*/
#define ION_MODULE_TYPE_BPU        0x1	/**< the BPU module type.*/
#define ION_MODULE_TYPE_VPU        0x2	/**< the VPU module type.*/
#define ION_MODULE_TYPE_JPU        0x3	/**< the JPU module type.*/
#define ION_MODULE_TYPE_MASK       0xF	/**< the module type mask.*/

#define ION_MEM_TYPE_BIT_SHIFT     16	/**< the shift bit of the ion memory type.*/
#define ION_MEM_TYPE_MASK          0xFFF	/**< the ion memory type mask.*/

#define PRIVATE_USER_MODULE_MEM_BIT_SHIFT  48	/**< private user module memory shift bits.*/

typedef enum ion_mem_type {
	ION_MEM_TYPE_PYRAMID = 0x7,		/**< pryamid ion memory type.*/
	ION_MEM_TYPE_ISP = 0xB,			/**< isp ion memory type.*/
	ION_MEM_TYPE_GDC_OUT,			/**< gdc out ion memory type.*/
	ION_MEM_TYPE_DISPLAY,			/**< display ion memory type.*/
	ION_MEM_TYPE_GDC,				/**< gdc ion memory type.*/
	ION_MEM_TYPE_BPU = 0x11,		/**< bpu ion memory type.*/
	ION_MEM_TYPE_VIDEO_CODEC = 0x13,/**< video codec ion memory type.*/
	ION_MEM_TYPE_CIM = 0x19,		/**< cim ion memory type.*/
	ION_MEM_TYPE_STITCH = 0x1C,		/**< sticth ion memory type.*/
	ION_MEM_TYPE_OPTICAL_FLOW,		/**< optical flow ion memory type.*/
	ION_MEM_TYPE_JPEG_CODEC,		/**< jpeg codec ion memory type.*/
	ION_MEM_TYPE_VDSP,				/**< vdsp ion memory type.*/
	ION_MEM_TYPE_IPC,				/**< ipc ion memory type.*/
	ION_MEM_TYPE_PCIE,				/**< pcie ion memory type.*/
	ION_MEM_TYPE_YNR,				/**< ynr ion memory type.*/
	ION_MEM_TYPE_OTHER,				/**< other ion memory type.*/
}ion_mem_type;

static uint32_t mem_get_ion_flag(int64_t flags)
{
	uint32_t alloc_flags = 0;
	int64_t user_flags;

	// alloc flag's high 16 bit meaning:
	// xxxx (vpu/jpu type id)xxxx xx(vpu/jpu instance id)xx xxxx(vpu/jpu memory
	// type)
	//alloc_flags |= (ionType << 12 | instIndex << 6 | memoryType) << 16;

	// now we can only set the module type to bpu to make the heap mask work
	// we should fix this
	user_flags = ((uint64_t)flags & HB_MEM_USAGE_HW_MASK);
	switch (user_flags) {
		case (int64_t)HB_MEM_USAGE_HW_CIM:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_CIM << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_PYRAMID:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_PYRAMID << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_GDC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_GDC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_STITCH:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_STITCH << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_OPTICAL_FLOW:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_OPTICAL_FLOW << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_BPU:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_BPU << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_BPU << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_ISP:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_ISP << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_DISPLAY:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_DISPLAY << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_VIDEO_CODEC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_VIDEO_CODEC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_JPEG_CODEC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_JPEG_CODEC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_VDSP:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_VDSP << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_GDC_OUT:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_GDC_OUT << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_IPC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_IPC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_PCIE:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_PCIE << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (int64_t)HB_MEM_USAGE_HW_YNR:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_YNR << ION_MEM_TYPE_BIT_SHIFT);
			break;
		default:
			if ((uint64_t)flags >> PRIVATE_USER_MODULE_MEM_BIT_SHIFT != 0) {
				alloc_flags |= (uint32_t)(((uint64_t)flags >> PRIVATE_USER_MODULE_MEM_BIT_SHIFT) << ION_MEM_TYPE_BIT_SHIFT);
			} else {
				alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
			}
			break;
	}

	return alloc_flags;
}

uint64_t get_time_us(void)
{
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((uint64_t)tp.tv_sec*1000000 + tp.tv_nsec/1000);
}

const char * get_heap_name(int64_t heap_mask)
{
	if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_DMA) {
		return "ion_cma";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_RESERVED) {
		return "carveout";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_SRAM) {
		return "custom";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_2_RESERVED) {
		return "cma_reserved";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT) {
		return "limit_sram";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC) {
		return "inline_ecc";
#ifdef CONFIG_HOBOT_HOST
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_SHARE) {
		return "vm_share_memory";
#endif
	} else {
		return "*";
	}
}

//get the hw debug name
void get_hw_name(int64_t hw_flag, char *iontype) {
	int32_t moduletype = 0;
	int32_t datatype = 0;
	uint32_t alloc_flags = 0;
	uint32_t module_flag;

	alloc_flags = mem_get_ion_flag(hw_flag);
	module_flag = alloc_flags >> 16;
	moduletype = module_flag >> 12;
	datatype = module_flag & 0xfff;
	if (moduletype == 0) {
		if (datatype >= MAX_HW_NAME_NUM )
			datatype = MAX_HW_NAME_NUM - 1;
		snprintf(iontype, (size_t)ION_TYPE_LEN, "%s", _vio_data_type[datatype]);
	} else if (moduletype == ION_MODULE_TYPE_BPU) {
		snprintf(iontype, (size_t)ION_TYPE_LEN, "%s", "bpu");
	} else if (moduletype == ION_MODULE_TYPE_VPU) {
		int vpuid = datatype >> 6;
		int vputype = datatype & 0x3f;
		snprintf(iontype, (size_t)ION_TYPE_LEN, "vpuchn%d_%d", vpuid, vputype);
	} else if (moduletype == ION_MODULE_TYPE_JPU) {
		int jpuid = datatype >> 6;
		int jputype = datatype & 0x3f;
		snprintf(iontype, (size_t)ION_TYPE_LEN, "jpuchn%d_%d", jpuid, jputype);
	} else {
		snprintf(iontype, (size_t)ION_TYPE_LEN, "%s", "other");
	}
}

int32_t do_resize_command(char *name, uint32_t size)
{
	int32_t ret;
	char sys_cmd[256];

	snprintf(sys_cmd, sizeof(sys_cmd), "echo > /sys/devices/virtual/misc/ion/%s %d", name, size);
	printf("%s [%d:%ld] Do system command %s\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);

	return ret;

}

int32_t do_sys_command(int64_t heap_mask)
{
	int32_t ret;
	char sys_cmd[256];

	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/clients/%d*", getpid());
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/heaps/%s | grep -w %d | grep -w %s",
		get_heap_name(heap_mask), getpid(), PID_NAME);
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	printf("%s [%d:%ld] Result %d.\n", TAG, getpid(), gettid(), ret);

	return ret;
}

int32_t do_check_hw_memory_sys_commond(int64_t heap_mask, int64_t hw_flag)
{
	int32_t ret;
	char sys_cmd[256];
	char iontype[32];

	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/clients/%d*", getpid());
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	get_hw_name(hw_flag, iontype);
	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/heaps/%s | grep -w %d | grep -w %s | grep -w %s",
		get_heap_name(heap_mask), getpid(), PID_NAME, iontype);
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	printf("%s [%d:%ld] Result %d.\n", TAG, getpid(), gettid(), ret);

	return ret;
}

int32_t get_rgb_info(int32_t w, int32_t h, int32_t format,
			int32_t stride, int32_t vstride,
			int32_t *planes, size_t *size)
{
	int32_t ret = 0;
	int32_t bpp = 0;
	int32_t width, height;

	*planes = 1;
	switch (format) {
		case MEM_PIX_FMT_RGB565:
			bpp = 2;
			break;
		case MEM_PIX_FMT_RGB24:
		case MEM_PIX_FMT_BGR24:
			bpp = 3;
			break;
		case MEM_PIX_FMT_ARGB:
		case MEM_PIX_FMT_RGBA:
		case MEM_PIX_FMT_ABGR:
		case MEM_PIX_FMT_BGRA:
			bpp = 4;
			break;
		default:
			*planes = 0;
			break;
	}
	width = stride > w ? stride : w;
	height = vstride > h ? vstride : h;

	*size  = bpp * width * height;

	return ret;
}

int32_t get_ycbcr_info(int32_t w, int32_t h, int32_t format,
			int32_t stride, int32_t vstride,
			int32_t *planes, size_t *luma_size, size_t *chroma_size,
			size_t * total_size)
{
	int32_t ret = 0;
	int32_t width, height;
	width = stride > w ? stride : w;
	height = vstride > h ? vstride : h;

	switch (format) {
		case MEM_PIX_FMT_YUV420P:
			*luma_size = width * height;
			*chroma_size = *luma_size / 4;
			*planes = 3;
			break;
		case MEM_PIX_FMT_NV12:
		case MEM_PIX_FMT_NV21:
			*luma_size = width * height;
			*chroma_size = *luma_size / 2;
			*planes = 2;
			break;
		case MEM_PIX_FMT_YUV422P:
			*luma_size = width * height;
			*chroma_size = *luma_size / 2;
			*planes = 3;
			break;
		case MEM_PIX_FMT_NV16:
		case MEM_PIX_FMT_NV61:
			*luma_size = width * height;
			*chroma_size = *luma_size;
			*planes = 2;
			break;
		case MEM_PIX_FMT_YUYV422:
		case MEM_PIX_FMT_YVYU422:
		case MEM_PIX_FMT_UYVY422:
		case MEM_PIX_FMT_VYUY422:
			*luma_size = width * height * 2;
			*planes = 1;
			break;
		case MEM_PIX_FMT_YUV444:
			*luma_size = width * height * 3;
			*planes = 1;
			break;
		case MEM_PIX_FMT_YUV444P:
			*luma_size = width * height;
			*chroma_size = *luma_size;
			*planes = 3;
			break;
		case MEM_PIX_FMT_NV24:
		case MEM_PIX_FMT_NV42:
			*luma_size = width * height;
			*chroma_size = *luma_size * 2;
			*planes = 2;
			break;
		case MEM_PIX_FMT_YUV440P:
			*luma_size = width * height;
			*chroma_size = *luma_size / 2;
			*planes = 3;
			break;
		case MEM_PIX_FMT_YUV400:
			*luma_size = width * height;
			*planes = 1;
			break;
		default:
			*luma_size = 0;
			*planes = 0;
			break;
	}

	if (*planes != 0) {
		*total_size = *luma_size + (*planes -1) * (*chroma_size);
	} else {
		*total_size = 0;
	}

	return ret;
}

int32_t get_raw_info(int32_t w, int32_t h, int32_t format,
			int32_t stride, int32_t vstride,
			int32_t *planes, size_t *size)
{
	int32_t ret = 0, width, height;

	height = vstride ? vstride : h;

	switch (format) {
		case (int32_t)MEM_PIX_FMT_RAW8:
			width = stride ? stride : w;
			break;
		case (int32_t)MEM_PIX_FMT_RAW10:
			width = stride ? stride : w * 10 / 8;
			break;
		case (int32_t)MEM_PIX_FMT_RAW12:
			width = stride ? stride : w * 12 / 8;
			break;
		case (int32_t)MEM_PIX_FMT_RAW14:
			width = stride ? stride : w * 14 / 8;
			break;
		case (int32_t)MEM_PIX_FMT_RAW16:
			width = stride ? stride : w * 2;
			break;
		case (int32_t)MEM_PIX_FMT_RAW20:
			width = stride ? stride : w * 20 / 8;
			break;
		case (int32_t)MEM_PIX_FMT_RAW24:
			width = stride ? stride : w * 3;
			break;
		default:
			width = 0;
			break;
	}

	*size = (size_t)((size_t)width * (size_t)height);
	*planes = 1;

	return ret;
}

void check_graph_buf_change_com_buf(hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf, int32_t flags)
{
	int32_t i = 0;
	uint64_t size = 0;

	for (i = 0; i < graph_buf->plane_cnt; i++) {
		size += graph_buf->size[i];
	}

	if (flags == 1) {
		ASSERT_EQ(com_buf->fd, graph_buf->fd[0]);
		ASSERT_EQ(com_buf->share_id, graph_buf->share_id[0]);
		ASSERT_EQ(com_buf->flags, graph_buf->flags);
		ASSERT_EQ(com_buf->size, size);
		ASSERT_EQ((uint64_t)com_buf->virt_addr, (uint64_t)graph_buf->virt_addr[0]);
		ASSERT_EQ(com_buf->phys_addr, graph_buf->phys_addr[0]);
		//ASSERT_EQ(com_buf->offset, graph_buf->offset[0]);
	} else {
		ASSERT_NE(com_buf->fd, graph_buf->fd[0]);
		ASSERT_NE(com_buf->share_id, graph_buf->share_id[0]);
		ASSERT_NE(com_buf->flags, graph_buf->flags);
		ASSERT_NE(com_buf->size, size);
		ASSERT_NE((uint64_t)com_buf->virt_addr, (uint64_t)graph_buf->virt_addr[0]);
		ASSERT_NE(com_buf->phys_addr, graph_buf->phys_addr[0]);
	}
}

void check_com_buf_change_graph_buf(hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf, int32_t flags)
{
	if (flags == 1) {
		ASSERT_EQ(graph_buf->is_contig, 1);
	} else {
		ASSERT_EQ(graph_buf->is_contig, 0);
	}
	check_graph_buf_change_com_buf(com_buf, graph_buf, flags);
}

void compare_import_common_buf(hb_mem_common_buf_t *in_buf,
		hb_mem_common_buf_t *out_buf)
{
	ASSERT_NE(in_buf->fd, out_buf->fd); // It may be same in differe process
	ASSERT_EQ(in_buf->share_id, out_buf->share_id);
	ASSERT_EQ(in_buf->flags, out_buf->flags);
	ASSERT_EQ(in_buf->size, out_buf->size);
	ASSERT_NE(in_buf->virt_addr, out_buf->virt_addr); // It may be same in differe process
	ASSERT_EQ(in_buf->phys_addr, out_buf->phys_addr);
	ASSERT_EQ(in_buf->offset, out_buf->offset);
}

void compare_get_common_buf(hb_mem_common_buf_t *in_buf,
		hb_mem_common_buf_t *out_buf)
{
	ASSERT_EQ(in_buf->fd, out_buf->fd);
	ASSERT_EQ(in_buf->share_id, out_buf->share_id);
	ASSERT_EQ(in_buf->flags, out_buf->flags);
	ASSERT_EQ(in_buf->size, out_buf->size);
	ASSERT_EQ(in_buf->virt_addr, out_buf->virt_addr);
	ASSERT_EQ(in_buf->phys_addr, out_buf->phys_addr);
}

void compare_import_graphic_buf(hb_mem_graphic_buf_t *in_buf,
		hb_mem_graphic_buf_t *out_buf, int32_t planes)
{
	int32_t i = 0;
	ASSERT_EQ(in_buf->plane_cnt, out_buf->plane_cnt);
	ASSERT_EQ(in_buf->format, out_buf->format);
	ASSERT_EQ(in_buf->width, out_buf->width);
	ASSERT_EQ(in_buf->height, out_buf->height);
	ASSERT_EQ(in_buf->stride, out_buf->stride);
	ASSERT_EQ(in_buf->vstride, out_buf->vstride);
	ASSERT_EQ(in_buf->is_contig, out_buf->is_contig);
	ASSERT_EQ(in_buf->flags, out_buf->flags);
	for (i = 0; i < planes; i++) {
		if (in_buf->is_contig != 0) {
			ASSERT_NE(in_buf->fd[0], out_buf->fd[0]);
			ASSERT_EQ(in_buf->share_id[0], out_buf->share_id[0]);
		} else {
			ASSERT_NE(in_buf->fd[i], out_buf->fd[i]);
			ASSERT_EQ(in_buf->share_id[i], out_buf->share_id[i]);
		}
		ASSERT_EQ(in_buf->size[i], out_buf->size[i]);
		ASSERT_NE(in_buf->virt_addr[i], out_buf->virt_addr[i]);
		ASSERT_EQ(in_buf->phys_addr[i], out_buf->phys_addr[i]);
		ASSERT_EQ(in_buf->offset[i], out_buf->offset[i]);
	}
}

void compare_get_graphic_buf(hb_mem_graphic_buf_t *in_buf,
		hb_mem_graphic_buf_t *out_buf, int32_t planes)
{
	int32_t i = 0;
	ASSERT_EQ(in_buf->plane_cnt, out_buf->plane_cnt);
	ASSERT_EQ(in_buf->format, out_buf->format);
	ASSERT_EQ(in_buf->width, out_buf->width);
	ASSERT_EQ(in_buf->height, out_buf->height);
	ASSERT_EQ(in_buf->stride, out_buf->stride);
	ASSERT_EQ(in_buf->vstride, out_buf->vstride);
	ASSERT_EQ(in_buf->is_contig, out_buf->is_contig);
	ASSERT_EQ(in_buf->flags, out_buf->flags);
	for (i = 0; i < planes; i++) {
		ASSERT_EQ(in_buf->fd[i], out_buf->fd[i]);
		ASSERT_EQ(in_buf->share_id[i], out_buf->share_id[i]);
		ASSERT_EQ(in_buf->size[i], out_buf->size[i]);
		ASSERT_EQ(in_buf->virt_addr[i], out_buf->virt_addr[i]);
		ASSERT_EQ(in_buf->phys_addr[i], out_buf->phys_addr[i]);
	}
}

void assert_mem_pool_info(hb_mem_pool_t * mem_pool, uint64_t size, int64_t flags)
{
	ASSERT_EQ(mem_pool->flags & (~HB_MEM_USAGE_MEM_POOL), flags & (~HB_MEM_USAGE_MEM_POOL));
	ASSERT_NE(mem_pool->flags & HB_MEM_USAGE_MEM_POOL, 0);
	ASSERT_GT(mem_pool->page_size, 0);
	ASSERT_EQ(mem_pool->size, size & ~(mem_pool->page_size - 1));
	ASSERT_GE(mem_pool->fd, 0);
	if (mem_pool->page_size > 0) {
		ASSERT_EQ(mem_pool->total_page_cnt, (int32_t)mem_pool->size / mem_pool->page_size);
	}
	ASSERT_EQ(mem_pool->avail_page_cnt, mem_pool->total_page_cnt);
	ASSERT_EQ(mem_pool->cur_client_cnt, 0);
}

void assert_mem_pool_com_info(hb_mem_pool_t * mem_pool, hb_mem_common_buf_t * com_buf)
{
	ASSERT_EQ(com_buf->fd, mem_pool->fd);
	ASSERT_GT(com_buf->share_id, 0);
	ASSERT_EQ(com_buf->flags, mem_pool->flags);
	ASSERT_GE(com_buf->size, mem_pool->size);
	ASSERT_NE(com_buf->virt_addr, nullptr);
	ASSERT_GT(com_buf->phys_addr, 0ULL);
	ASSERT_GE(com_buf->offset, 0ULL);
}

void assert_mem_pool_buf_com_info(hb_mem_common_buf_t * pool_com_buf,
		hb_mem_common_buf_t * com_buf, uint64_t size)
{
	ASSERT_EQ(com_buf->fd, pool_com_buf->fd);
	ASSERT_EQ(com_buf->share_id, pool_com_buf->share_id);
	ASSERT_EQ(com_buf->flags, pool_com_buf->flags);
	ASSERT_GE(com_buf->size, size);
	ASSERT_GE(com_buf->virt_addr, pool_com_buf->virt_addr);
	ASSERT_GE(com_buf->phys_addr, pool_com_buf->phys_addr);
	ASSERT_GE(com_buf->offset, 0ULL);
}

void assert_mem_pool_get_info(hb_mem_pool_t * mem_pool, hb_mem_pool_t * out_mem_pool)
{
	ASSERT_EQ(mem_pool->flags, out_mem_pool->flags);
	ASSERT_EQ(mem_pool->size, out_mem_pool->size);
	ASSERT_EQ(mem_pool->fd, out_mem_pool->fd);
	ASSERT_EQ(mem_pool->page_size, out_mem_pool->page_size);
	ASSERT_EQ(mem_pool->total_page_cnt, out_mem_pool->total_page_cnt);
	ASSERT_GE(mem_pool->avail_page_cnt, out_mem_pool->avail_page_cnt);
	ASSERT_LE(mem_pool->cur_client_cnt, out_mem_pool->cur_client_cnt);
}

void assert_mem_share_pool_info(hb_mem_share_pool_t * mem_pool, uint32_t num, uint64_t size, int64_t flags)
{
	ASSERT_EQ(mem_pool->flags, flags);
	ASSERT_EQ(mem_pool->size, size);
	ASSERT_GE(mem_pool->fd, 0);
	ASSERT_EQ(mem_pool->total_buf_cnt, (int32_t)num);
	ASSERT_EQ(mem_pool->avail_buf_cnt, (int32_t)num);
}

void compare_import_graphic_buf_group(hb_mem_graphic_buf_group_t *in_buf,
		hb_mem_graphic_buf_group_t *out_buf)
{
	int32_t i, j;
	uint32_t bitmap;

	ASSERT_EQ(in_buf->bit_map, out_buf->bit_map);
	bitmap = in_buf->bit_map;
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			ASSERT_EQ(in_buf->graph_group[i].plane_cnt, out_buf->graph_group[i].plane_cnt);
			ASSERT_EQ(in_buf->graph_group[i].format, out_buf->graph_group[i].format);
			ASSERT_EQ(in_buf->graph_group[i].width, out_buf->graph_group[i].width);
			ASSERT_EQ(in_buf->graph_group[i].height, out_buf->graph_group[i].height);
			ASSERT_EQ(in_buf->graph_group[i].stride, out_buf->graph_group[i].stride);
			ASSERT_EQ(in_buf->graph_group[i].vstride, out_buf->graph_group[i].vstride);
			ASSERT_EQ(in_buf->graph_group[i].is_contig, out_buf->graph_group[i].is_contig);
			ASSERT_EQ(in_buf->graph_group[i].flags, out_buf->graph_group[i].flags);
			for (j = 0; j < in_buf->graph_group[i].plane_cnt; j++) {
				if (in_buf->graph_group[i].is_contig != 0) {
					ASSERT_EQ(in_buf->graph_group[i].fd[0], out_buf->graph_group[i].fd[0]);
					ASSERT_EQ(in_buf->graph_group[i].share_id[0], out_buf->graph_group[i].share_id[0]);
				} else {
					ASSERT_EQ(in_buf->graph_group[i].fd[j], out_buf->graph_group[i].fd[j]);
					ASSERT_EQ(in_buf->graph_group[i].share_id[j], out_buf->graph_group[i].share_id[j]);
				}
				ASSERT_EQ(in_buf->graph_group[i].size[j], out_buf->graph_group[i].size[j]);
				ASSERT_EQ(in_buf->graph_group[i].virt_addr[j], out_buf->graph_group[i].virt_addr[j]);
				ASSERT_EQ(in_buf->graph_group[i].phys_addr[j], out_buf->graph_group[i].phys_addr[j]);
				ASSERT_EQ(in_buf->graph_group[i].offset[j], out_buf->graph_group[i].offset[j]);
			}
		}
	}
}

void compare_get_graphic_buf_group(hb_mem_graphic_buf_group_t *in_buf,
		hb_mem_graphic_buf_group_t *out_buf)
{
	int32_t i, j;
	uint32_t bitmap;

	ASSERT_EQ(in_buf->bit_map, out_buf->bit_map);
	bitmap = in_buf->bit_map;
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			ASSERT_EQ(in_buf->graph_group[i].plane_cnt, out_buf->graph_group[i].plane_cnt);
			ASSERT_EQ(in_buf->graph_group[i].format, out_buf->graph_group[i].format);
			ASSERT_EQ(in_buf->graph_group[i].width, out_buf->graph_group[i].width);
			ASSERT_EQ(in_buf->graph_group[i].height, out_buf->graph_group[i].height);
			ASSERT_EQ(in_buf->graph_group[i].stride, out_buf->graph_group[i].stride);
			ASSERT_EQ(in_buf->graph_group[i].vstride, out_buf->graph_group[i].vstride);
			ASSERT_EQ(in_buf->graph_group[i].is_contig, out_buf->graph_group[i].is_contig);
			ASSERT_EQ(in_buf->graph_group[i].flags, out_buf->graph_group[i].flags);
			for (j = 0; j < in_buf->graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(in_buf->graph_group[i].fd[j], out_buf->graph_group[i].fd[j]);
				ASSERT_EQ(in_buf->graph_group[i].share_id[j], out_buf->graph_group[i].share_id[j]);
				ASSERT_EQ(in_buf->graph_group[i].size[j], out_buf->graph_group[i].size[j]);
				ASSERT_EQ(in_buf->graph_group[i].virt_addr[j], out_buf->graph_group[i].virt_addr[j]);
				ASSERT_EQ(in_buf->graph_group[i].phys_addr[j], out_buf->graph_group[i].phys_addr[j]);
				//ASSERT_EQ(in_buf->graph_group[i].offset[j], out_buf->graph_group[i].offset[j]);
			}
		}
	}
}

//creat all need fifo
void creat_fifo(int32_t src, int32_t dst)
{
	char fifo_name[256];

	if (snprintf(fifo_name, sizeof(fifo_name), "fifo_%d_%d", src, dst) < 0) {
		printf("snprintf fail \n");
	}

	if(access(fifo_name, F_OK) == -1) {
		if(0 != mkfifo(fifo_name, 0777)) {
			printf("%s mkfifo %s error \r\n", __func__, fifo_name);
		}
	}
}

//common write / read fifo_src_dst with information
void op_fifo_common(int32_t src, int32_t dst, int32_t wr, mult_proc_data_t_common *common_data)
{
	//0 -- write 1--read
	char fifo_name[256];
	int32_t fd;
	ssize_t ret;

	snprintf(fifo_name, sizeof(fifo_name), "fifo_%d_%d", src, dst);
	if(wr == 0) {
		while(1) {
			fd = open(fifo_name, O_WRONLY);
			if(fd < 0 )
				usleep(1000);
			else
				break;
		}
		// if(fd < 0) exit(-1);
		printf("write %s --------\n", fifo_name);
		write(fd, common_data, sizeof(mult_proc_data_t_common));
	}
	else {
		while(1) {
			fd = open(fifo_name,O_RDONLY);
			if(fd < 0 )
				usleep(1000);
			else
				break;
		}

		// if(fd < 0) exit(-1);
		printf("fd : %d || %s \r\n", fd, fifo_name);
		ret = read(fd, common_data, sizeof(mult_proc_data_t_common));
		printf(" \t pid [%d] rey :%ld \n", getpid(), ret);

		printf(" \t pid [%d] base :%d \n", getpid() ,common_data->value);
		printf(" \t pid [%d] fd :%d \n", getpid() ,common_data->buf.fd);
		printf(" \t pid [%d] share_id :%d \n", getpid() ,common_data->buf.share_id);
		printf(" \t pid [%d] size :0x%lx \n", getpid() ,common_data->buf.size);
		printf(" \t pid [%d] phys_addr :0x%lx \n", getpid() ,common_data->buf.phys_addr);
		printf("  ------------------------------\n");

	}
	close(fd);
}

//graphic write / read fifo_src_dst with information
void op_fifo_graphic(int32_t src, int32_t dst, int32_t wr, mult_proc_data_t_graphic *graphic_data)
{
	//0 -- write 1--read
	char fifo_name[256];
	int fd;
	ssize_t ret;

	snprintf(fifo_name, sizeof(fifo_name), "fifo_%d_%d", src, dst);
	if(wr == 0) {
		while(1) {
			fd = open(fifo_name, O_WRONLY);
			if(fd < 0 )
				usleep(1000);
			else
				break;
		}
		printf("write %s --------\n", fifo_name);
		write(fd, graphic_data, sizeof(mult_proc_data_t_graphic));
	}
	else {
		while(1) {
			fd = open(fifo_name, O_RDONLY);
			if(fd < 0 )
				usleep(1000);
			else
				break;
		}
		printf("read %s --------\n", fifo_name);
		ret = read(fd, graphic_data, sizeof(mult_proc_data_t_graphic));
		printf(" \t pid [%d] rey :%ld \n", getpid(), ret);
	}
	close(fd);
}

void op_fifo_graphic_group(int32_t src, int32_t dst, int32_t wr, mult_proc_data_t_graphic_group *graphic_data)
{
	//0 -- write 1--read
	char fifo_name[256];
	int fd;
	ssize_t ret;

	snprintf(fifo_name, sizeof(fifo_name), "fifo_%d_%d", src, dst);
	if(wr == 0) {
		while(1) {
			fd = open(fifo_name, O_WRONLY);
			if(fd < 0 )
				usleep(1000);
			else
				break;
		}
		printf("write %s --------\n", fifo_name);
		write(fd, graphic_data, sizeof(mult_proc_data_t_graphic_group));
	} else {
		while(1) {
			fd = open(fifo_name, O_RDONLY);
			if(fd < 0 )
				usleep(1000);
			else
				break;
		}
		printf("read %s --------\n", fifo_name);
		ret = read(fd, graphic_data, sizeof(mult_proc_data_t_graphic_group));
		printf(" \t pid [%d] rey :%ld \n", getpid(), ret);
	}
	close(fd);
}
