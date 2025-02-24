#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <stdint.h>

#include "gtest/gtest.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_api_isp.h"
#include "hb_vpm_common.h"
#include "vapi_isp_case.h"
#include "vpm_test.h"
#include "common_utils.h"
#include "dp_worker.h"
#include "buf_info_convert.h"
#include "isp_test.h"
#include "hb_mem_mgr.h"
#include "hbn_vpf_interface.h"
#include "hbn_isp_cfg.h"
#include "hb_isp_internal.h"
#include "hb_comm_isp.h"
#include "hbn_api_isp.h"

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vapi_isp_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST ISP TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VapiIspModuleTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VapiIspModuleTest case" << std::endl;
		pthread_mutex_init(&gdc_lock, NULL);
		m_pipeid = 0;
		dp_worker_init();
#ifdef ENABLE_HBPLAYER
		vapi_isp_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(vapi_isp_event, NULL, NULL, NULL, NULL, NULL);
#endif
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VapiIspModuleTest case" << std::endl;
		pthread_mutex_destroy(&gdc_lock);
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(vapi_isp_event);
#endif
	}

    public:
	uint32_t m_pipeid;
	pthread_mutex_t gdc_lock;
};

#if 0
static void pause(const char *str)
{
	int32_t start = 0;
	printf("pause: %s, press  to start\n", str);
	while (1) {
		(void)scanf("%d", &start);
		if (start)
			break;
	}
}

int32_t g1_s32_dev_mem_fd;
static void *phy_vir(uint64_t phy_addr, uint32_t size)
{
	uint32_t u32Diff;
	uint64_t page_phy;
	uint8_t *page_addr;
	uint64_t page_size;

	//CHECK_DEV_MEM_OPEN();
	g1_s32_dev_mem_fd = open("/dev/mem", O_RDWR | O_SYNC);

	/**********************************************************
     PageSize will be 0 when u32size is 0 and u32Diff is 0,
     and then mmap will be error (error: Invalid argument)
     ***********************************************************/
	if (!size) {
		printf("Func: %s size can't be 0.\n", __FUNCTION__);
		return HB_NULL;
	}

	/* The mmap address should align with page */
	page_phy = phy_addr & 0xffffffffffff0000ULL;
	u32Diff = phy_addr - page_phy;

	/* The mmap size shuld be mutliples of 1024 */
	page_size = ((size + u32Diff - 1) & 0xfffff000UL) + 0x10000;

	page_addr =
		(uint8_t *)mmap((void *)0, page_size, PROT_READ | PROT_WRITE, MAP_SHARED, g1_s32_dev_mem_fd, page_phy);

	if (MAP_FAILED == page_addr) {
		perror("mmap error");
		return HB_NULL;
	}

	return (void *)(page_addr + u32Diff);
}

static void cim_tpg_stop()
{
	void *virt_addr;

	virt_addr = phy_vir(0x47060620, 4 * 20);
	*(uint32_t *)((unsigned long)virt_addr + 4) = 0;
}

static void cim_tpg_start(int32_t *cim_fd)
{
	void *virt_addr;

	//*cim_fd = open("/dev/cim", O_RDWR);
	virt_addr = phy_vir(0x47010000, 4 * 20);
	*(uint32_t *)virt_addr = 0xffffffff;
	virt_addr = phy_vir(0x4701000c, 4 * 20);
	*(uint32_t *)virt_addr = 0xffffffff;

	virt_addr = phy_vir(0x43840110, 4 * 20);
	*(uint32_t *)virt_addr = 0x1ffffdff;
	*(uint32_t *)((unsigned long)virt_addr + 4) = 0x1ffffdff;

	virt_addr = phy_vir(0x47060078, 4 * 20);
	*(uint32_t *)virt_addr = 0x99999;
	*(uint32_t *)((unsigned long)virt_addr + 4) = 0x99999;
	*(uint32_t *)((unsigned long)virt_addr + 8) = 0xff;

	virt_addr = phy_vir(0x4706007c, 4 * 20);
	*(uint32_t *)virt_addr = 0x99999;
	*(uint32_t *)((unsigned long)virt_addr + 4) = 0x99999;
	*(uint32_t *)((unsigned long)virt_addr + 8) = 0xff;

	virt_addr = phy_vir(0x47060620, 4 * 20);
	*(uint32_t *)((unsigned long)virt_addr + 8) = 0x8700f00;
	*(uint32_t *)((unsigned long)virt_addr + 0x0c) = 0x1bb81fa0; //0xbb80fa0 55fps;0x1bb81fa0 20fps
	*(uint32_t *)((unsigned long)virt_addr + 0x10) = 10;
	*(uint32_t *)((unsigned long)virt_addr + 0x14) = 0x1a2b3c4d;
	*(uint32_t *)((unsigned long)virt_addr + 0x18) = 0x51627384;

	*(uint32_t *)((unsigned long)virt_addr + 4) = 0x10011;
}
#endif

int32_t complex_isp_data_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	hb_vio_buffer_t buf;

	info = &context->work_info;
	info->work_count++;
	if (context->isp_show > 0) {
		//coverity[overrun-buffer-val:SUPPRESS]
		ret = hb_vio_get_data(info->pipe_id, (VIO_DATA_TYPE_E)context->isp_show, &buf);
		if (ret < 0) {
			vio_gtest_dbg("pipe(%u)get data type(%d) failed!\n", info->pipe_id, context->isp_show);
			return ret;
		} else {
			normal_buf_info_print(&buf);
		}
		if (1 == context->need_dump) {
			//worker thread dump
			dp_info_t dump_info;
			dump_info.pipe_id = info->pipe_id;
			dump_info.enable = NORMAL_BUF_DUMP;
			memcpy(&dump_info.buf, &buf, sizeof(hb_vio_buffer_t));
			dp_worker_data_process(&dump_info);
		} else if (2 == context->need_dump) {
			//local dump
			char file_name[100];
			struct timeval time_now;
			struct timeval time_next;
			int size = -1;
			size = buf.img_addr.stride_size * buf.img_addr.height;
			vio_gtest_dbg("yuv stride_size(%u) w x h%u x %u, size %d\n", buf.img_addr.stride_size,
					  buf.img_addr.width, buf.img_addr.height, size);
			if (HB_YUV422 == buf.img_info.img_format) {
				snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv422", info->pipe_id,
					 info->data_type, buf.img_info.buf_index, info->work_count);
				gettimeofday(&time_now, NULL);
				dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size);
			} else if (HB_YUV420SP == buf.img_info.img_format) {
				snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv420sp", info->pipe_id,
					 info->data_type, buf.img_info.buf_index, info->work_count);
				gettimeofday(&time_now, NULL);
				dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size / 2);
			} else if (buf.img_info.img_format >= HB_RAW &&
				   buf.img_info.img_format <= HB_RAW24) {
				snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.raw", info->pipe_id,
					 info->data_type, buf.img_info.buf_index, info->work_count);
				gettimeofday(&time_now, NULL);
				dumpToFile(file_name, buf.img_addr.addr[0], size);
			} else {
				vio_gtest_err(" Pipe(%u) Wrong ISP type(%d) image format(%d)\n", info->pipe_id, info->data_type,
						  buf.img_info.img_format);
				hb_vio_free_ispbuf(info->pipe_id, &buf);
				vio_gtest_dbg("Pipe(%u)isp free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
						  buf_name[info->data_type]);
				return -1;
			}
			gettimeofday(&time_next, NULL);
			int time_cost = time_cost_ms(&time_now, &time_next);
			vio_gtest_dbg("pipe(%u)dumpToFile isp image format %s cost time %d ms\n", info->pipe_id,
					  buf_format[buf.img_info.img_format], time_cost);
		}
		ret = hb_vio_free_ispbuf(info->pipe_id, &buf);
	}

	return ret;
}

int32_t vapi_isp_data_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	pym_buffer_v3_t pym_buf;
	hb_vio_buffer_t buf;
	hb_vio_buffer_t dst_buf;
	char file_name[64];
	isp_statistics_t get_awb_statistics;
	isp_statistics_t get_ae_statistics;
	ae_info_t get_ae_info;
	awb_info_t get_awb_info;
	uint32_t time_out = 3000;

	info = &context->work_info;
	info->work_count++;

	if (info->data_type != HB_VIO_ISP_RAW_DATA && info->data_type != HB_VIO_ISP_YUV_DATA) {
		vio_gtest_err("err:pipe(%u)Not isp data type (%d)\n", info->pipe_id, info->data_type);
		return -1;
	}
	vio_gtest_dbg("Try to get Pipe(%u) data type(%d) (%s)\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type]);

	ret = hb_vio_get_data(info->pipe_id, info->data_type, &buf);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get data type(%d) failed!\n", info->pipe_id, info->data_type);
		return ret;
	} else {
		vio_gtest_dbg("Get pipe(%u) data type(%d) (%s) done !\n", info->pipe_id, info->data_type,
			      buf_name[info->data_type]);
	}

	normal_buf_info_print(&buf);

#ifdef ENABLE_HBPLAYER
	if (context->isp_show == HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
		vio_gtest_dbg("send Pipe(%u) data type(%d) (%s) to hbplayer\n", info->pipe_id, info->data_type,
			      buf_name[info->data_type]);
		if(context->hb_event != NULL)
			normal_img_hbplayer_show((void *)context->hb_event, &buf);
		else
			normal_img_hbplayer_show((void *)vapi_isp_event, &buf);
	}
#endif

	if (context->isp_static_param || context->isp_dynamic_param) {
		// get awb statistics
		memset(&get_awb_statistics, 0x00, sizeof(isp_statistics_t));
		ret = hb_isp_get_awb_statistics(info->pipe_id, &get_awb_statistics, time_out);
		if (ret) {
			vio_gtest_dbg("pipe_id(%d) get_awb_statistics failed ret = %d.\n", info->pipe_id, ret);
		}
		//get ae statistics
		memset(&get_ae_statistics, 0x00, sizeof(isp_statistics_t));
		ret = hb_isp_get_ae_statistics(info->pipe_id, &get_ae_statistics, time_out);
		if (ret) {
			vio_gtest_dbg("pipe_id(%d) get_ae_statistics failed ret = %d.\n", info->pipe_id, ret);
		}
		//get ae info
		memset(&get_ae_info, 0x00, sizeof(ae_info_t));
		ret = hb_isp_get_ae_info(info->pipe_id, &get_ae_info);
		if (ret) {
			vio_gtest_dbg("pipe_id(%d) get_ae_info failed ret = %d !\n", info->pipe_id, ret);
		}
		//get awb info
		memset(&get_awb_info, 0x00, sizeof(awb_info_t));
		ret = hb_isp_get_awb_info(info->pipe_id, &get_awb_info);
		if (ret) {
			vio_gtest_dbg("pipe_id(%d) get_awb_info failed ret = %d !\n", info->pipe_id, ret);
		}
	}

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info;
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = NORMAL_BUF_DUMP;
		memcpy(&dump_info.buf, &buf, sizeof(hb_vio_buffer_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		char file_name[100];
		struct timeval time_now;
		struct timeval time_next;
		int size = -1;

		size = buf.img_addr.stride_size * buf.img_addr.height;

		vio_gtest_dbg("yuv stride_size(%u) w x h%u x %u, size %d\n", buf.img_addr.stride_size,
			      buf.img_addr.width, buf.img_addr.height, size);

		if (HB_YUV422 == buf.img_info.img_format) {
			snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv422", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size);
		} else if (HB_YUV420SP == buf.img_info.img_format) {
			snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv420sp", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size / 2);
		} else if (buf.img_info.img_format >= HB_RAW &&
			   buf.img_info.img_format <= HB_RAW24) {
			snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], size);
		} else {
			vio_gtest_err(" Pipe(%u) Wrong ISP type(%d) image format(%d)\n", info->pipe_id, info->data_type,
				      buf.img_info.img_format);
			hb_vio_free_ispbuf(info->pipe_id, &buf);
			vio_gtest_dbg("Pipe(%u)isp free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
				      buf_name[info->data_type]);
			return -1;
		}
		gettimeofday(&time_next, NULL);
		int time_cost = time_cost_ms(&time_now, &time_next);
		vio_gtest_dbg("pipe(%u)dumpToFile isp image format %s cost time %d ms\n", info->pipe_id,
			      buf_format[buf.img_info.img_format], time_cost);
	}

	if (context->need_gdc_process >= 0) {
		vio_gtest_dbg("hb_vio_gdc_process begin rotate %d\n", context->need_gdc_process);
		ret = hb_vio_run_gdc(info->pipe_id, &buf, &dst_buf, context->need_gdc_process);
		if (ret < 0) {
			vio_gtest_dbg("hb_vio_gdc_process failed\n");
			hb_vio_free_ispbuf(info->pipe_id, &buf);
			return ret;
		}
		vio_gtest_dbg("hb_vio_gdc_process end\n");
		normal_buf_info_print(&dst_buf);

		if (context->need_dump) {
			snprintf(file_name, sizeof(file_name), "./s%d_gdc_src%d_%d_%d_loop%d.yuv", info->pipe_id,
				 info->data_type, dst_buf.img_addr.width, dst_buf.img_addr.height, info->work_count);
			dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
					 dst_buf.img_addr.width * dst_buf.img_addr.height,
					 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
		}
		hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
	}
	if (context->need_pym_process) {
		uint32_t pym_id = context->pym_id;
		VIO_DATA_TYPE_E pym_data_type = HB_VIO_PYM_DATA_V3;
		PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

		//pthread_mutex_lock(&g_pym_lock);
		ret = hb_vio_run_pym(info->pipe_id, &buf);
		if (ret < 0) {
			hb_vio_free_ispbuf(info->pipe_id, &buf);
			vio_gtest_dbg("hb_vio_pym_process failed.\n");
			//pthread_mutex_unlock(&g_pym_lock);
			return ret;
		}

		ret = hb_vio_get_data(info->pipe_id, pym_data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_dbg("hb_vio_get_data HB_VIO_PYM_ADV_DATA failed.\n");
			//pthread_mutex_unlock(&g_pym_lock);
			return ret;
		}
		//pthread_mutex_unlock(&g_pym_lock);

		pym_buf_info_print(&pym_buf);

#ifdef ENABLE_HBPLAYER
		if (context->pym_show_layer >= PYM_DS0_DATA && context->pym_show_layer < PYM_INVAILD_DATA &&
		    context->isp_show != HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
			pym_img_hbplayer_show((void *)vapi_isp_event, &pym_buf, pym_layer_type);
		}
#endif

		if (context->need_dump) {
			dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
		}

		ret = hb_vio_free_pymbuf(info->pipe_id, pym_data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_dbg("vpp pym free failed.\n");
			hb_vio_free_ispbuf(info->pipe_id, &buf);
			return ret;
		}
	}

	if (context->isp_static_param || context->isp_dynamic_param) {
		ret = hb_isp_release_ae_statistics(info->pipe_id, &get_ae_statistics);
		if (ret)
			vio_gtest_dbg("pipe_id(%d) hb_isp_release_ae_statistics failed ret = %d !\n", info->pipe_id,
				      ret);
		ret = hb_isp_release_awb_statistics(info->pipe_id, &get_awb_statistics);
		if (ret)
			vio_gtest_dbg("pipe_id(%d) hb_isp_release_awb_statistics failed ret = %d !\n", info->pipe_id,
				      ret);
	}

	ret = hb_vio_free_ispbuf(info->pipe_id, &buf);
	vio_gtest_dbg("Pipe(%u)isp free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type]);

	if ((info->work_count % 10) == 0 && context->isp_dynamic_param) {
		context->isp_dynamic_num++;
		//ret = dynamic_config_param(info->pipe_id, context->isp_dynamic_num,
		//context->isp_dynamic_param);
		if (ret != 0)
			return ret;
	}

	return 0;
}

int vapi_isp_pym_file_feedback_worker_func(vpm_test_context *context)
{
	int32_t ret;
	work_info_t *info;

	hb_vio_buffer_t fb_buf;
	pym_buffer_v3_t pym_buf;
	hb_vio_buffer_t buf;

	info = &context->work_info;
	info->work_count++;
	uint32_t pym_id = context->pym_id;
	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

	vio_gtest_dbg("isp_pym_file_feedback_worker_func....\n");

	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";

	vio_gtest_dbg("Try to get Pipe(%u) FEEDBACK_SRC_DATA,pym_layer_type = %d\n", info->pipe_id, pym_layer_type);

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)get raw feedback src failed!\n", info->pipe_id);
		return -1;
	} else {
		vio_gtest_dbg("Get pipe(%u) raw feedback src done !\n", info->pipe_id);
	}

	normal_buf_info_print(&fb_buf);
	uint32_t size = fb_buf.img_info.size[0];
	vio_gtest_dbg("Get pipe(%u) raw feedback size %d.\n", info->pipe_id, size);

	ret = load_file_2_buff(src_input_file, fb_buf.img_addr.addr[0], size);
	if (ret < 0) {
		return -1;
	}

	//time out now is invaild param
	ret = hb_vio_run_raw(info->pipe_id, &fb_buf, 1000);
	if (ret < 0) {
		vio_gtest_dbg("Get pipe(%u) raw feedback failed. !\n", info->pipe_id);
		return -1;
	}

	if(context->isp_show > 0) {
		ret = hb_vio_get_data(info->pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)get data type(%d) failed!\n", info->pipe_id, info->data_type);
			return ret;
		} else {
			vio_gtest_info("Get pipe(%u) data type(%d) (%s) done !\n", info->pipe_id, info->data_type,
				      buf_name[info->data_type]);
		}

		if (1 == context->need_dump) {
			//worker thread dump
			dp_info_t dump_info;
			dump_info.pipe_id = info->pipe_id;
			dump_info.enable = NORMAL_BUF_DUMP;
			memcpy(&dump_info.buf, &buf, sizeof(hb_vio_buffer_t));
			dp_worker_data_process(&dump_info);
		}
		ret = hb_vio_free_ispbuf(info->pipe_id, &buf);
		vio_gtest_info("Pipe(%u)isp free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
			buf_name[info->data_type]);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)free isp data failed!\n", info->pipe_id);
			return -1;
		}
	}

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)get pym data failed!\n", info->pipe_id);
		return -1;
	} else {
		vio_gtest_dbg("Get pipe(%u) pym data done,index = %d,ds out paddr = %lu\n", info->pipe_id,
			      pym_buf.pym_img_info.buf_index, pym_buf.ds_out[0].paddr[0]);
	}



#if 0
    uint64_t vaddr = (uint64_t)pym_buf.src_out.addr[0];
    uint64_t cache_size = pym_buf.pym_img_info.size[0];

    ret = hb_mem_flush_buf_with_vaddr(vaddr, cache_size);
    if (ret < 0) {
        vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
    } else {
        vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
    }
#endif

#ifdef ENABLE_HBPLAYER
	if (context->pym_show_layer >= PYM_DS0_DATA && context->pym_show_layer < PYM_INVAILD_DATA &&
	    context->isp_show != HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
		vio_gtest_dbg("send Pipe(%u) pym yuv to hbplayer\n", info->pipe_id);
		pym_img_hbplayer_show((void *)vapi_isp_event, &pym_buf, pym_layer_type);
	} else
		vio_gtest_dbg("not send Pipe(%u) pym yuv to hbplayer\n", info->pipe_id);
#endif

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info;
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
	info->data_type = HB_VIO_PYM_DATA_V3;
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)free pym data failed!\n", info->pipe_id);
		return -1;
	} else {
		vio_gtest_dbg("free pipe(%u) pym data done !\n", info->pipe_id);
	}

	vio_gtest_dbg("Pipe(%u)pym free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type]);

	return 0;
}

static void vio_buffer_to_graph_buffer(hb_vio_buffer_t *vio_buf, hb_mem_graphic_buf_t *grap_buffer)
{
	grap_buffer[0].format = MEM_PIX_FMT_NONE;
	grap_buffer[1].format = MEM_PIX_FMT_NONE;

	switch (vio_buf->img_info.img_format) {
	case HB_RGB:
		grap_buffer[0].format = MEM_PIX_FMT_RGB24;
		break;
	case HB_YUV422:
		grap_buffer[0].format = MEM_PIX_FMT_YUV422P;
		break;
	case HB_YUV420SP:
		grap_buffer[0].format = MEM_PIX_FMT_NV12;
		break;
	case HB_YUV444:
		grap_buffer[0].format = MEM_PIX_FMT_YUV444;
		break;
	case HB_RAW:
		grap_buffer[0].format = MEM_PIX_FMT_RAW8;
		break;
	case HB_RAW10:
		grap_buffer[0].format = MEM_PIX_FMT_RAW10;
		break;
	case HB_RAW12:
		grap_buffer[0].format = MEM_PIX_FMT_RAW12;
		break;
	case HB_RAW16:
		grap_buffer[0].format = MEM_PIX_FMT_RAW16;
		break;
	case HB_RAW24:
		grap_buffer[0].format = MEM_PIX_FMT_RAW24;
		break;
	case HB_YUV420SP_RAW12:
		grap_buffer[0].format = MEM_PIX_FMT_NV12;
		grap_buffer[1].format = MEM_PIX_FMT_RAW12;
		break;
	case HB_YUV422_RAW12:
		grap_buffer[0].format = MEM_PIX_FMT_YUV422P;
		grap_buffer[1].format = MEM_PIX_FMT_RAW12;
		break;
	case HB_YUV420SP_RAW16:
		grap_buffer[0].format = MEM_PIX_FMT_NV12;
		grap_buffer[1].format = MEM_PIX_FMT_RAW16;
		break;
	case HB_YUV422_RAW16:
		grap_buffer[0].format = MEM_PIX_FMT_YUV422P;
		grap_buffer[1].format = MEM_PIX_FMT_RAW16;
		break;
	case HB_DECOMP_RAW:
		grap_buffer[0].format = MEM_PIX_FMT_RAW24;
		break;
	default:
		vio_gtest_err("invaild format %d.\n", vio_buf->img_info.img_format);
		grap_buffer[0].format = MEM_PIX_FMT_NONE;
		grap_buffer[1].format = MEM_PIX_FMT_NONE;
		break;
	}

	vio_gtest_info("vio format=%d, graph format = %d, %d ", vio_buf->img_info.img_format, grap_buffer[0].format,
		       grap_buffer[1].format);

	if (vio_buf->img_info.planeCount < 3) {
		grap_buffer[0].plane_cnt = vio_buf->img_info.planeCount;
		grap_buffer[0].fd[0] = vio_buf->img_info.fd[0];
		grap_buffer[0].fd[1] = vio_buf->img_info.fd[1];
		grap_buffer[0].phys_addr[0] = vio_buf->img_addr.paddr[0];
		grap_buffer[0].phys_addr[1] = vio_buf->img_addr.paddr[1];
		grap_buffer[0].virt_addr[0] = (uint8_t *)vio_buf->img_addr.addr[0];
		grap_buffer[0].virt_addr[1] = (uint8_t *)vio_buf->img_addr.addr[1];
		grap_buffer[0].width = vio_buf->img_addr.width;
		grap_buffer[0].height = vio_buf->img_addr.height;
		grap_buffer[0].stride = vio_buf->img_addr.stride_size;
		grap_buffer[0].size[0] = vio_buf->img_info.size[0];
		grap_buffer[0].size[1] = vio_buf->img_info.size[1];

		vio_gtest_info("plane(%d)w x h(%dx%d) add0 %p,size0 %lu,add1 %p,size1 %lu,fd0 %d,fd1 %d,paddr0 =0x%lx\n",
			       grap_buffer[0].plane_cnt, grap_buffer[0].width, grap_buffer[0].height,
			       grap_buffer[0].virt_addr[0], grap_buffer[0].size[0], grap_buffer[0].virt_addr[1],
			       grap_buffer[0].size[1], grap_buffer[0].fd[0], grap_buffer[0].fd[1],
			       grap_buffer[0].phys_addr[0]);

	} else {
		//yuv
		grap_buffer[0].plane_cnt = 2;
		grap_buffer[0].fd[0] = vio_buf->img_info.fd[0];
		grap_buffer[0].fd[1] = vio_buf->img_info.fd[1];
		grap_buffer[0].phys_addr[0] = vio_buf->img_addr.paddr[0];
		grap_buffer[0].phys_addr[1] = vio_buf->img_addr.paddr[1];
		grap_buffer[0].virt_addr[0] = (uint8_t *)vio_buf->img_addr.addr[0];
		grap_buffer[0].virt_addr[1] = (uint8_t *)vio_buf->img_addr.addr[1];
		grap_buffer[0].width = vio_buf->img_addr.width;
		grap_buffer[0].height = vio_buf->img_addr.height;
		grap_buffer[0].stride = vio_buf->img_addr.stride_size;
		grap_buffer[0].size[0] = vio_buf->img_info.size[0];
		grap_buffer[0].size[1] = vio_buf->img_info.size[1];

		vio_gtest_info(
			"yuv plane(%d)w x h(%dx%d) add0 %p,size0 %lu,add1 %p,size1 %lu,fd0 %d,fd1 %d,paddr0 =0x%lx\n",
			grap_buffer[0].plane_cnt, grap_buffer[0].width, grap_buffer[0].height,
			grap_buffer[0].virt_addr[0], grap_buffer[0].size[0], grap_buffer[0].virt_addr[1],
			grap_buffer[0].size[1], grap_buffer[0].fd[0], grap_buffer[0].fd[1],
			grap_buffer[0].phys_addr[0]);

		//raw
		grap_buffer[1].plane_cnt = 1;
		grap_buffer[1].fd[0] = vio_buf->img_info.fd[2];
		grap_buffer[1].fd[1] = 0;
		grap_buffer[1].phys_addr[0] = vio_buf->img_addr.paddr[2];
		grap_buffer[1].phys_addr[1] = 0;
		grap_buffer[1].virt_addr[0] = (uint8_t *)vio_buf->img_addr.addr[2];
		grap_buffer[1].virt_addr[1] = 0;
		grap_buffer[1].width = vio_buf->img_addr.width;
		grap_buffer[1].height = vio_buf->img_addr.height;
		grap_buffer[1].stride = vio_buf->img_addr.stride_size;
		grap_buffer[1].size[0] = vio_buf->img_info.size[2];
		grap_buffer[1].size[1] = 0;

		vio_gtest_info(
			"raw plane(%d)w x h(%dx%d) add0 %p,size0 %lu,add1 %p,size1 %lu,fd0 %d,fd1 %d,paddr0 =0x%lx\n",
			grap_buffer[1].plane_cnt, grap_buffer[1].width, grap_buffer[1].height,
			grap_buffer[1].virt_addr[0], grap_buffer[1].size[0], grap_buffer[1].virt_addr[1],
			grap_buffer[1].size[1], grap_buffer[1].fd[0], grap_buffer[1].fd[1],
			grap_buffer[1].phys_addr[0]);
	}
}

int vapi_isp_file_feedback_worker_func(vpm_test_context *context)
{
	int32_t ret;
	work_info_t *info;

	hb_vio_buffer_t fb_buf;
	hb_vio_buffer_t buf;
	isp_statistics_t get_awb_statistics;

	info = &context->work_info;
	info->work_count++;
	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";

	const char *src_pic = src_input_file;
	if (context->isp_src_pic != NULL) {
		src_pic = context->isp_src_pic;
	}

	vio_gtest_dbg("Try to get Pipe(%u) FEEDBACK_SRC_DATA\n", info->pipe_id);

	memset(&fb_buf, 0, sizeof(hb_vio_buffer_t));

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get raw feedback src failed!\n", info->pipe_id);
		return -1;
	} else {
		vio_gtest_info("Get pipe(%u) raw feedback src done !\n", info->pipe_id);
	}

	normal_buf_info_print(&fb_buf);

	uint32_t size = fb_buf.img_info.size[0];
	vio_gtest_dbg("Get pipe(%u) raw feedback size %d.\n", info->pipe_id, size);

	ret = load_file_2_buff(src_pic, fb_buf.img_addr.addr[0], size);
	if (ret <= 0) {
		vio_gtest_err("pipe(%u)load_file_2_buff failed!\n", info->pipe_id);
		return -1;
	}

	//time out now is invaild param
	ret = hb_vio_run_raw(info->pipe_id, &fb_buf, 1000);
	if (ret < 0) {
		vio_gtest_err("Get pipe(%u) raw feedback failed. !\n", info->pipe_id);
		return -1;
	}

	ret = hb_vio_get_data(info->pipe_id, info->data_type, &buf);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get isp data failed!\n", info->pipe_id);
		return -1;
	} else {
		vio_gtest_info("Get pipe(%u) isp data done !\n", info->pipe_id);
	}

	hb_mem_graphic_buf_t grap_buffer[2];
	vio_buffer_to_graph_buffer(&buf, grap_buffer);

#ifdef ENABLE_HBPLAYER
	if (context->isp_show == HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
		vio_gtest_err("send Pipe(%u) isp yuv to hbplayer\n", info->pipe_id);
		normal_img_hbplayer_show((void *)vapi_isp_event, &buf);
	}
#endif

	// get awb statistics
	memset(&get_awb_statistics, 0x00, sizeof(isp_statistics_t));
	//ret = hb_isp_get_ae_statistics(info->pipe_id, &get_awb_statistics, time_out);
	if (ret) {
		vio_gtest_err("pipe_id %d get_awb_statistics failed ret = %d.\n", info->pipe_id, ret);
		//return -1;
	}

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info;
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = NORMAL_BUF_DUMP;
		memcpy(&dump_info.buf, &buf, sizeof(hb_vio_buffer_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		char file_name[100];
		struct timeval time_now;
		struct timeval time_next;
		int size = -1;

		size = buf.img_addr.stride_size * buf.img_addr.height;

		vio_gtest_dbg("yuv stride_size(%u) w x h%u x %u, size %d\n", buf.img_addr.stride_size,
			      buf.img_addr.width, buf.img_addr.height, size);

		if (MEM_PIX_FMT_YUV422P == buf.img_info.img_format) {
			snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv422", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size);
		} else if (MEM_PIX_FMT_NV12 == buf.img_info.img_format) {
			snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv420sp", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size / 2);
		} else if (buf.img_info.img_format >= MEM_PIX_FMT_RAW8 &&
			   buf.img_info.img_format <= MEM_PIX_FMT_RAW24) {
			snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], size);
		} else {
			vio_gtest_dbg(" Pipe(%u) Wrong ISP type(%d) image format(%d)\n", info->pipe_id, info->data_type,
				      buf.img_info.img_format);
			hb_vio_free_ispbuf(info->pipe_id, &buf);
			vio_gtest_dbg("Pipe(%u)isp free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
				      buf_name[info->data_type]);
			return -1;
		}
		gettimeofday(&time_next, NULL);
		int time_cost = time_cost_ms(&time_now, &time_next);
		vio_gtest_dbg("pipe(%u)dumpToFile isp image format %s cost time %d ms\n", info->pipe_id,
			      buf_format[buf.img_info.img_format], time_cost);
	}

	ret = hb_vio_free_ispbuf(info->pipe_id, &buf);
	vio_gtest_dbg("Pipe(%u)isp free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type]);

	//ret = hb_isp_release_ae_statistics(info->pipe_id, &get_awb_statistics);
	if (ret)
		vio_gtest_dbg("pipe_id %d hb_isp_release_awb_statistics failed ret = %d !\n", info->pipe_id, ret);
	return 0;
}

int vapi_isp_file_feedback_mix_size_worker_func(vpm_test_context *context)
{
	int32_t ret;
	work_info_t *info;

	hb_vio_buffer_t fb_buf;
	hb_vio_buffer_t buf;
	isp_statistics_t get_awb_statistics;

	info = &context->work_info;
	info->work_count++;
	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";

	const char *src_pic = src_input_file;

	if (info->pipe_id == 0) {
		src_pic = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	} else if (info->pipe_id == 1) {
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p.raw";
	} else if (info->pipe_id == 2) {
		src_pic = "/app/testcase/S09_VPS/testsuite/res/4k.raw";
	} else {
		vio_gtest_err("wrong info->pipe_id %d", info->pipe_id);
		EXPECT_EQ(-1, 0);
		return -1;
	}

	vio_gtest_dbg("Try to get Pipe(%u) FEEDBACK_SRC_DATA\n", info->pipe_id);

	memset(&fb_buf, 0, sizeof(hb_vio_buffer_t));

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get raw feedback src failed!\n", info->pipe_id);
		return -1;
	} else {
		vio_gtest_info("Get pipe(%u) raw feedback src done !\n", info->pipe_id);
	}

	normal_buf_info_print(&fb_buf);

	uint32_t size = fb_buf.img_info.size[0];
	vio_gtest_dbg("Get pipe(%u) raw feedback size %d.\n", info->pipe_id, size);

	ret = load_file_2_buff(src_pic, fb_buf.img_addr.addr[0], size);
	if (ret < 0) {
		return -1;
	}

	//time out now is invaild param
	ret = hb_vio_run_raw(info->pipe_id, &fb_buf, 1000);
	if (ret < 0) {
		vio_gtest_err("Get pipe(%u) raw feedback failed. !\n", info->pipe_id);
		return -1;
	}

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get isp data failed!\n", info->pipe_id);
		return -1;
	} else {
		vio_gtest_info("Get pipe(%u) isp data done !\n", info->pipe_id);
	}
#ifdef ENABLE_HBPLAYER
	if (context->isp_show == HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
		vio_gtest_err("send Pipe(%u) isp yuv to hbplayer\n", info->pipe_id);
		normal_img_hbplayer_show((void *)vapi_isp_event, &buf);
	}
#endif

	// get awb statistics
	memset(&get_awb_statistics, 0x00, sizeof(isp_statistics_t));
	//ret = hb_isp_get_ae_statistics(info->pipe_id, &get_awb_statistics, time_out);
	if (ret) {
		vio_gtest_err("pipe_id %d get_awb_statistics failed ret = %d.\n", info->pipe_id, ret);
		//return -1;
	}

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info;
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = NORMAL_BUF_DUMP;
		memcpy(&dump_info.buf, &buf, sizeof(hb_vio_buffer_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		char file_name[100];
		struct timeval time_now;
		struct timeval time_next;
		int size = -1;

		size = buf.img_addr.stride_size * buf.img_addr.height;

		vio_gtest_dbg("yuv stride_size(%u) w x h%u x %u, size %d\n", buf.img_addr.stride_size,
			      buf.img_addr.width, buf.img_addr.height, size);

		if (MEM_PIX_FMT_YUV422P == buf.img_info.img_format) {
			snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv422", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size);
		} else if (MEM_PIX_FMT_NV12 == buf.img_info.img_format) {
			snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv420sp", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size / 2);
		} else if (buf.img_info.img_format >= MEM_PIX_FMT_RAW8 &&
			   buf.img_info.img_format <= MEM_PIX_FMT_RAW24) {
			snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], size);
		} else {
			vio_gtest_dbg(" Pipe(%u) Wrong ISP type(%d) image format(%d)\n", info->pipe_id, info->data_type,
				      buf.img_info.img_format);
			hb_vio_free_ispbuf(info->pipe_id, &buf);
			vio_gtest_dbg("Pipe(%u)isp free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
				      buf_name[info->data_type]);
			return -1;
		}
		gettimeofday(&time_next, NULL);
		int time_cost = time_cost_ms(&time_now, &time_next);
		vio_gtest_dbg("pipe(%u)dumpToFile isp image format %s cost time %d ms\n", info->pipe_id,
			      buf_format[buf.img_info.img_format], time_cost);
	}

	ret = hb_vio_free_ispbuf(info->pipe_id, &buf);
	vio_gtest_dbg("Pipe(%u)isp free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type]);

	//ret = hb_isp_release_ae_statistics(info->pipe_id, &get_awb_statistics);
	if (ret)
		vio_gtest_dbg("pipe_id %d hb_isp_release_awb_statistics failed ret = %d !\n", info->pipe_id, ret);
	return 0;
}

//static void check_static_config_param(uint32_t pipeline_id, uint32_t static_param)
//{
//EXPECT_EQ(static_config_param(pipeline_id,static_param), (int32_t)0);
//}

static void check_isp_dynamic_err(int32_t isp_dynamic_err)
{
	EXPECT_EQ(isp_dynamic_err, (int32_t)0);
}

void *complex_isp_data_worker_thread(void *arg)
{
	int32_t ret;
	int32_t isp_dynamic_err;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)vapi_isp_data_worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	if (context->isp_static_param) {
		//check_static_config_param(info->pipe_id, context->isp_static_param);
	}

	while (info->running) {
		ret = complex_isp_data_worker_func(context);
		if (ret != 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)isp_data_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test(%s)vapi_isp_data_worker_thread quit !\n", info->pipe_id, buf_name[info->data_type]);
	return NULL;
}

void *vapi_isp_data_worker_thread(void *arg)
{
	int32_t ret;
	int32_t isp_dynamic_err;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)vapi_isp_data_worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	if (context->isp_static_param) {
		//check_static_config_param(info->pipe_id, context->isp_static_param);
	}

	while (info->running) {
		ret = vapi_isp_data_worker_func(context);
		if (ret != 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)isp_data_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
			isp_dynamic_err = ret;
			check_isp_dynamic_err(isp_dynamic_err);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test(%s)vapi_isp_data_worker_thread quit !\n", info->pipe_id, buf_name[info->data_type]);
	return NULL;
}

void *vapi_isp_pym_file_feedback_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test isp_file_feedback_worker_thread Ready !\n", info->pipe_id);

	while (info->running) {
		ret = vapi_isp_pym_file_feedback_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test isp_file_feedback_worker_func faild, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test isp_file_feedback_worker_thread quit !\n", info->pipe_id);

	return NULL;
}

void *vapi_isp_file_feedback_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test isp_file_feedback_worker_thread Ready !\n", info->pipe_id);

	while (info->running) {
		ret = vapi_isp_file_feedback_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_err("pipe(%u)Test isp_file_feedback_worker_func failed, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test isp_file_feedback_worker_thread quit !\n", info->pipe_id);

	return NULL;
}

void *vapi_isp_file_feedback_mix_size_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test isp_file_feedback_worker_thread Ready !\n", info->pipe_id);

	while (info->running) {
		ret = vapi_isp_file_feedback_mix_size_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_err("pipe(%u)Test isp_file_feedback_worker_func failed, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test isp_file_feedback_worker_thread quit !\n", info->pipe_id);

	return NULL;
}

TEST_F(VapiIspModuleTest, vpm_isp_getdata)
{
	vio_gtest_info("TEST_F VapiIspModuleTest vpm_isp_getdata");
	int32_t ret;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(vapi_isp_data_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test isp work loop %d.\n", pipe_id, TestContext.work_info.work_count);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, vapi_isp_data_worker_thread, (void *)(&TestContext));
		vio_gtest_dbg("pipe(%d)Test isp work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);
		sleep(TestContext.run_time);
		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test isp work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VapiIspModuleTest, vpm_isp_getdata_stop_start)
{
	std::cout << "TEST_F VapiIspModuleTest vpm_isp_getdata_stop_start" << std::endl;

	vpm_test_context TestContext = {0};
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.work_info.running = 0;
	context_info_check(&TestContext);
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(vapi_isp_data_worker_func(&TestContext), (int32_t)0);
			ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
			ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
			vio_gtest_dbg("pipe(%d)Test isp work loop %d.\n", pipe_id, TestContext.work_info.work_count);
			EXPECT_EQ(vapi_isp_data_worker_func(&TestContext), (int32_t)0);
		}
	} else {
		vio_gtest_dbg("pipe(%d)Test loop_cnt invaild.\n", pipe_id);
	}
	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VapiIspModuleTest, isp_interface_test)
{
	std::cout << "TEST_F VapiIspModuleTest vpm_isp_file_raw_feedback" << std::endl;
	int32_t ret;
	isp_statistics_t get_awb_statistics;
	uint32_t time_out = 3000;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 50;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_SIF_FEEDBACK_SRC_DATA; //fellow xj3 raw feedback type
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	// get awb statistics
	memset(&get_awb_statistics, 0x00, sizeof(isp_statistics_t));
	ret = hb_isp_get_ae_statistics(TestContext.work_info.pipe_id, &get_awb_statistics, time_out);
	if (ret) {
		vio_gtest_err("pipe_id %d get_awb_statistics failed ret = %d.\n", TestContext.work_info.pipe_id, ret);
		//return -1;
	}

	ret = hb_isp_release_ae_statistics(TestContext.work_info.pipe_id, &get_awb_statistics);
	if (ret)
		vio_gtest_dbg("pipe_id %d hb_isp_release_awb_statistics failed ret = %d !\n",
			      TestContext.work_info.pipe_id, ret);
}

TEST_F(VapiIspModuleTest, vpm_isp_file_raw_feedback)
{
	std::cout << "TEST_F VapiIspModuleTest vpm_isp_file_raw_feedback" << std::endl;
	int32_t ret;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 50;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(vapi_isp_file_feedback_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test isp work loop %d.\n", pipe_id, TestContext.work_info.work_count);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, vapi_isp_file_feedback_worker_thread,
				     (void *)(&TestContext));
		if (ret) {
			vio_gtest_dbg("pipe(%d)Test isp file_feedback work thread%lu---running.\n", pipe_id,
				      TestContext.work_info.thid);
			//return -1;
		}
		vio_gtest_dbg("pipe(%d)Test isp file_feedback work thread%lu---running.\n", pipe_id,
			      TestContext.work_info.thid);
		sleep(TestContext.run_time);
		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test isp file_feedback work thread%lu---try stop.\n", pipe_id,
			      TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VapiIspModuleTest, multi_isp_raw_feedback)
{
	vio_gtest_dbg("------- Test case VapiIspModuleTest multi_isp_raw_feedback -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX];
	uint32_t run_time = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_ISP_YUV_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
		run_time = TestContext[id].run_time;
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		vio_gtest_dbg("------- id = %d -pipe_mask-%d---\n", id, pipe_mask);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_isp_file_feedback_worker_thread,
				     (void *)(&TestContext[id]));
		if (ret < 0) {
			vio_gtest_dbg("pipe(%d)Test isp work thread %lu---running.\n", id,
				      TestContext[id].work_info.thid);
			return;
		}
	}

	sleep(run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VapiIspModuleTest, multi_isp_raw_feedback_mix_size)
{
	vio_gtest_dbg("------- Test case VapiIspModuleTest multi_isp_raw_feedback_mix_size -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX];
	uint32_t run_time = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_ISP_YUV_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
		run_time = TestContext[id].run_time;
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		vio_gtest_dbg("------- id = %d -pipe_mask-%d---\n", id, pipe_mask);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL,
				     vapi_isp_file_feedback_mix_size_worker_thread, (void *)(&TestContext[id]));
		if (ret < 0) {
			vio_gtest_dbg("pipe(%d)Test isp work thread %lu---running.\n", id,
				      TestContext[id].work_info.thid);
			return;
		}
	}

	sleep(run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VapiIspModuleTest, vpm_isp_pym_file_raw_feedback)
{
	std::cout << "TEST_F VapiIspModuleTest vpm_isp_pym_file_raw_feedback" << std::endl;
	int32_t ret;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 50;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_SIF_FEEDBACK_SRC_DATA; //fellow xj3 raw feedback type
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(vapi_isp_pym_file_feedback_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test isp pym work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, vapi_isp_pym_file_feedback_worker_thread,
				     (void *)(&TestContext));
		if (ret < 0) {
			vio_gtest_dbg("pipe(%d)Test isp pym file_feedback work thread%lu---running.\n", pipe_id,
				      TestContext.work_info.thid);
			return;
		}
		sleep(TestContext.run_time);
		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test isp pym file_feedback work thread%lu---try stop.\n", pipe_id,
			      TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VapiIspModuleTest, multi_isp_pym_raw_feedback)
{
	vio_gtest_dbg("------- Test case VapiIspModuleTest multi_isp_pym_raw_feedback -----\n");
	int32_t ret;
	uint32_t run_time = 10;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX];

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
		run_time = TestContext[id].run_time;
	}
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		vio_gtest_dbg("------- id = %d -pipe_mask-%d---\n", id, pipe_mask);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_isp_pym_file_feedback_worker_thread,
				     (void *)(&TestContext[id]));
		if (ret < 0) {
			vio_gtest_dbg("pipe(%d)Test isp work thread %lu---running.\n", id,
				      TestContext[id].work_info.thid);
			return;
		}
	}

	sleep(run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test isp pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
}
