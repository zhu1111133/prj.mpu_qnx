#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#include "hb_vio_interface.h"
#include "gdc_json_parser.h"
#include "hb_mem_mgr.h"

#include "vio_log.h"
#include "vio_test_utilities.h"
#include "common_log.h"

const char* const vio_buf_name[HB_VIO_DATA_TYPE_MAX+1] = {
    "HB_VIO_IPU_DS0_DATA",
	"HB_VIO_IPU_DS1_DATA",
	"HB_VIO_IPU_DS2_DATA",
	"HB_VIO_IPU_DS3_DATA",
	"HB_VIO_IPU_DS4_DATA",
	"HB_VIO_IPU_US_DATA", 
	"HB_VIO_PYM_FEEDBACK_SRC_DATA", 
	"HB_VIO_PYM_DATA", 
	"HB_VIO_SIF_FEEDBACK_SRC_DATA",
	"HB_VIO_SIF_RAW_DATA",
	"HB_VIO_SIF_YUV_DATA", 
	"HB_VIO_ISP_YUV_DATA", 
	"HB_VIO_GDC_DATA",
	"HB_VIO_GDC1_DATA",
	"HB_VIO_IARWB_DATA",
	"HB_VIO_GDC_FEEDBACK_SRC_DATA", 
	"HB_VIO_GDC1_FEEDBACK_SRC_DATA",
	"HB_VIO_PYM_LAYER_DATA",
	"HB_VIO_MD_DATA",
	"HB_VIO_ISP_RAW_DATA",
	"HB_VIO_PYM_COMMON_DATA",
	"HB_VIO_PYM_DATA_V2", 
	"HB_VIO_PYM_DATA_V3", 
	"HB_VIO_CIM_FEEDBACK_SRC_DATA", 
	"HB_VIO_CIM_RAW_DATA",
	"HB_VIO_CIM_YUV_DATA",
	"HB_VIO_CIM_ROI_DATA",
	"HB_VIO_EMBED_DATA",
	"HB_VIO_EMBED_INFO",
	"HB_VIO_DATA_TYPE_MAX"
};

int g_frame_drop_cnt[MAX_PIPE] = {0};

int gdc_cfg_bin_gen(char* layout_file, char* config_file, void** cfg_buf, uint64_t* config_size) {
    int ret = 0;
    window_t* windows = NULL;
    uint32_t wnd_num = 0;
    param_t gdc_param;

    // Open input configuration file
    FILE* f = fopen(layout_file, "r");
    if (!f) {
        test_vio_err("Can't open transfer para file %s\n", layout_file);
        return -1;
    }

    fseek(f, 0, SEEK_END);
    size_t json_sz = ftell(f);
    char* json = (char*)malloc(json_sz + 1);
    test_vio_info("malloc buffer %s.\n", "gdc_cfg_bin_gen");
    rewind(f);
    json[fread(json, sizeof(char), json_sz, f)] = 0;
    fclose(f);

    // Parse input configuration and extract transformation
    // and input/output window information
    memset(&gdc_param, 0, sizeof(gdc_param));

    if (gdc_parse_json(json, &gdc_param, &windows, &wnd_num)) {
        test_vio_err("ERROR: Can't process json %s\n", layout_file);
        gdc_parse_json_clean(&windows, wnd_num);
        return -1;
    }

    free(json);
    test_vio_info("free buffer %s.\n", "gdc_cfg_bin_gen");
    json = NULL;

    if (gdc_param.format == FMT_UNKNOWN) {
        test_vio_err("Can't process json: unknown frame format.\n");
        gdc_parse_json_clean(&windows, wnd_num);
        return -1;
    }

    if (wnd_num == 0) {
        test_vio_err("Warning: no windows are specified.\n");
        gdc_parse_json_clean(&windows, wnd_num);
        return -1;
    }

    ret = hb_vio_gen_gdc_cfg(&gdc_param,
        windows,
        wnd_num,
        cfg_buf,
        config_size);

    if (ret == 0 && config_file != NULL) {
        // Write binary sequence to output file
        FILE* f = fopen(config_file, "wb");
        if (f != NULL) {
            fwrite(*cfg_buf, sizeof(char), *config_size, f);
            fclose(f);
        }
    }
    test_vio_info("gdc gen cfg_buf %p, size %lu \n", *cfg_buf, *config_size);
    gdc_parse_json_clean(&windows, wnd_num);
    return ret;
}

int gdc_cfg_bin_update(uint32_t pipe_id, char* layout_file, int is_gdc_opt) {
    int ret = 0;
    uint64_t config_size = 0;
    char gdc_bin_name[256] = { 0 };
    void *gdc_cfg_buf = NULL;
    snprintf(gdc_bin_name, sizeof(gdc_bin_name), "./gdc.bin");
    ret = gdc_cfg_bin_gen(layout_file, gdc_bin_name, &gdc_cfg_buf, &config_size);

    if (ret == 0) {
        test_vio_info("pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, gdc_cfg_buf, config_size);
        if (is_gdc_opt == 1) {
            ret = hb_vio_set_gdc_cfg_opt(pipe_id, 0, (uint32_t* )gdc_cfg_buf, config_size);
        }
        else {
            ret = hb_vio_set_gdc_cfg(pipe_id, (uint32_t* )gdc_cfg_buf, config_size);
        }
        if (gdc_cfg_buf) {
            hb_vio_free_gdc_cfg((uint32_t* )gdc_cfg_buf);
            test_vio_info("free config_buf %p size(%lu)\n", gdc_cfg_buf, config_size);
            gdc_cfg_buf = NULL;
        }
        if (ret < 0) {
            test_vio_err("gdc cfg bin set failed, ret = %d", ret);
            return -1;
        }
    }
    else {
        test_vio_err("gdc cfg bin gen failed.\n");
        return -1;
    }
    test_vio_info("pipe(%u)gdc bin update done.File %s size %lu\n", pipe_id, layout_file, config_size);
    return ret;
}

/**
 * read_file_to_buf: read file to ddr.
 * @filename: name of the file;
 * @return: buf addr
 */
char* read_file_to_buf(const char* file_name) {
    struct stat statbuf;
    stat(file_name, &statbuf);
    int size = statbuf.st_size;
    test_vio_info("fb yuv size:%s  %d", file_name, size);

    char* buf = (char*)malloc(size);
    test_vio_info("malloc buffer %s.\n", "read_file_to_buf");
    memset(buf, 0, size);
    int img_in_fd = open(file_name, O_RDWR);
    int ret = read(img_in_fd, buf, size);
    if (ret != size) {
        test_vio_err("read file %s failed... read size:%d, actual:%d", file_name, ret, size);
        free(buf);
        buf = NULL;
    }
    close(img_in_fd);
    return buf;
}

/**
 * read_yuv420_file: read yuv420 from file to ddr.
 * @filename: name of the yuv420 file;
 * @addr0: y addr;
 * @addr1: uv addr;
 * @y_size: y size;
 */
int read_yuv420_file(const char* filename, char* addr0, char* addr1, uint32_t y_size) {
    if (filename == NULL || addr0 == NULL || y_size == 0) {
        test_vio_err("ERR(%s):null param.\n", __func__);
        return -1;
    }

    FILE* Fd = NULL;
    Fd = fopen(filename, "r");
    char* buffer = NULL;

    if (Fd == NULL) {
        test_vio_err("ERR(%s):open(%s) fail\n", __func__, filename);
        return -1;
    }

    buffer = (char*)malloc(y_size + y_size / 2);
    test_vio_info("malloc buffer %s.\n", "read_yuv420_file");
    if (fread(buffer, 1, y_size, Fd) != y_size) {
        test_vio_err("read bin(%s) to addr fail\n", filename);
        return -1;
    }

    if (fread(buffer + y_size, 1, y_size / 2, Fd) != y_size / 2) {
        test_vio_err("read bin(%s) to addr fail\n", filename);
        return -1;
    }

    memcpy(addr0, buffer, y_size);
    memcpy(addr1, buffer + y_size, y_size / 2);

    fflush(Fd);

    if (Fd)
        fclose(Fd);
    if (buffer) {
        free(buffer);
        test_vio_info("free buffer %s.\n", "read_yuv420_file");
    }

    test_vio_info("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
    return 0;
}

static void dump_isp_yuv_and_raw(char* filename, hb_vio_buffer_t* buf) {
    int plane_cnt = buf->img_info.planeCount;
    FILE* dump_fd = NULL;
    char* buffer = NULL;
    int buf_size[2] = {0};
    char new_filename[2][512] = {0};

    const char* lastDot = strrchr(filename, '.');
    int baseLength;
    
    if (lastDot != NULL) {
        baseLength = lastDot - filename; 
    } else {
        baseLength = strlen(filename);
    }
    
    strncpy(new_filename[0], filename, baseLength);
    new_filename[0][baseLength] = '\0';
    strcat(new_filename[0], ".yuv");
    
    strncpy(new_filename[1], filename, baseLength);
    new_filename[1][baseLength] = '\0';
    strcat(new_filename[1], ".raw");

    if(plane_cnt != 3){
        test_vio_warn("Plane cnt is not 3! Using wrong dump function");
    }

    buf_size[0] = buf->img_info.size[0] + buf->img_info.size[1]; // yuv size
    buf_size[1] = buf->img_info.size[2]; // raw size

    for(int i = 0; i < 2; i++){
        dump_fd = fopen(new_filename[i], "w+");
        if (dump_fd == NULL) {
            test_vio_err("open(%s) fail", new_filename[i]);
            return;
        }

        buffer = (char*)malloc(buf_size[i]);
        if (buffer == NULL) {
            test_vio_err("dump malloc buf failed!");
            fclose(dump_fd);
            return;
        }

        if (i == 0){
            memcpy(buffer, buf->img_addr.addr[0], buf->img_info.size[0]);
            memcpy(buffer + buf->img_info.size[0], buf->img_addr.addr[1], buf->img_info.size[1]);
        } else {
            memcpy(buffer, buf->img_addr.addr[2], buf->img_info.size[2]);
        }

        fflush(stdout);
        fwrite(buffer, 1, buf_size[i], dump_fd);
        fflush(dump_fd);
        if (dump_fd)
            fclose(dump_fd);
        if (buffer) {
            free(buffer);
        }

        test_vio_info("filedump(%s, size(%d) is successed\n", new_filename[i], buf_size[i]);

    }

    return;

}
/**
 * dump_vio_buf: dump vio buf to file.
 * @type: vio data type;
 * @pid: pid of this process, use in filename;
 * @buf: vio buf you need to dump;
 */
void dump_vio_buf(VIO_DATA_TYPE_E type , int pid, hb_vio_buffer_t* buf){
    int plane_cnt = buf->img_info.planeCount;
    FILE* yuvFd = NULL;
    char* buffer = NULL;
    int buf_size = 0;
    char filename[512];
    static int index[MAX_PIPE] = {0};
    char suffix[30];
    switch(type){
        case HB_VIO_ISP_YUV_DATA:
        case HB_VIO_GDC_DATA:
        case HB_VIO_GDC1_DATA:
        case HB_VIO_CIM_YUV_DATA:
            strcpy(suffix, ".yuv");
            break;
        case HB_VIO_ISP_RAW_DATA:
        case HB_VIO_CIM_RAW_DATA:
            strcpy(suffix, ".raw");
            break;
        case HB_VIO_CIM_ROI_DATA:
            strcpy(suffix, ".roi");
            break;
        case HB_VIO_EMBED_DATA:
        case HB_VIO_EMBED_INFO:
            strcpy(suffix, ".emb");
            break;
        default:
            test_vio_warn("unknown dump file type %d", type);
            strcpy(suffix, ".bin");
            break;
    }
  
    snprintf(filename, sizeof(filename),
            "pid%04d_pipe%02d_frameid%06d_index%d_timestamp%015lu_type%d_w%d_s%d_%d%s",
            pid, buf->img_info.pipeline_id, buf->img_info.frame_id, index[buf->img_info.pipeline_id], 
            buf->img_info.time_stamp, type, buf->img_addr.width, buf->img_addr.stride_size, 
            buf->img_addr.height, suffix);

    index[buf->img_info.pipeline_id] += 1;

    if (((type == HB_VIO_ISP_YUV_DATA) || 
        (type == HB_VIO_ISP_RAW_DATA)) && (plane_cnt == 3)){
        dump_isp_yuv_and_raw(filename, buf);
        return;
    }
        
    yuvFd = fopen(filename, "w+");
    if (yuvFd == NULL) {
        test_vio_err("open(%s) fail", filename);
        return;
    }

    for(int i = 0; i < plane_cnt; i++){
        buf_size += buf->img_info.size[i];
    }
    buffer = (char*)malloc(buf_size);
    if (buffer == NULL) {
        test_vio_err("dump malloc buf failed!");
        fclose(yuvFd);
        return;
    }

    for(int i = 0; i < plane_cnt; i++){
        if(i == 0){
            memcpy(buffer, buf->img_addr.addr[i], buf->img_info.size[i]);
        } else {
            memcpy(buffer + buf->img_info.size[i-1], buf->img_addr.addr[i], buf->img_info.size[i]);
        }
    }

    fflush(stdout);
    fwrite(buffer, 1, buf_size, yuvFd);
    fflush(yuvFd);
    if (yuvFd)
        fclose(yuvFd);
    if (buffer) {
        free(buffer);
    }

    test_vio_info("filedump(%s, size(%d) is successed\n", filename, buf_size);
    return;
}

/**
 * dumpToFile2plane: dump 2 plane yuv to file
 * @filename: file name you want to dump to;
 * @srcBuf: src buf addr of first plane;
 * @srcBuf1: src buf addr of second plane;
 * @size: size of first plane;
 * @size1: size of second plane;
 */
int32_t dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, uint32_t size, uint32_t size1){

	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		test_vio_err("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);

	if (buffer == NULL) {
		test_vio_err("ERR:malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);
	memcpy(buffer + size, srcBuf1, size1);

	fflush(stdout);

	fwrite(buffer, 1, size + size1, yuvFd);

	fflush(yuvFd);

	if (yuvFd != NULL)
		fclose(yuvFd);
	if (buffer != NULL)
		free(buffer);

	test_vio_info("filedump(%s, size(%d) is successed!!", filename, size + size1);

	return 0;
}


/**
 * PymDumpToFile2plane: dump 2 plane pym yuv to file
 * @filename: file name you want to dump to;
 * @srcBuf: src buf addr of first plane;
 * @srcBuf1: src buf addr of second plane;
 * @size: size of first plane;
 * @size1: size of second plane;
 * @width: width of target picture
 * @height: height of target picture
 * @stride: stride of target picture
 */
int PymDumpToFile2plane(char* filename, char* srcBuf, char* srcBuf1, unsigned int size, unsigned int size1, int width,
    int height, int stride) {
    FILE* yuvFd = NULL;
    char* buffer = NULL;
    int i = 0;

    yuvFd = fopen(filename, "w+");

    if (yuvFd == NULL) {
        test_vio_err("open(%s) fail", filename);
        return -1;
    }

    buffer = (char*)malloc(size + size1);
    test_vio_info("malloc buffer %s.\n", "PymDumpToFile2plane");
    if (buffer == NULL) {
        test_vio_err("ERR:malloc file");
        fclose(yuvFd);
        return -1;
    }

    if (stride == width) {
        memcpy(buffer, srcBuf, size);
        memcpy(buffer + size, srcBuf1, size1);
    }
    else {
        //jump over stride - width Y
        for (i = 0; i < height; i++) {
            memcpy(buffer + i * width, srcBuf + i * stride, width);
        }

        //jump over stride - width UV
        for (i = 0; i < height / 2; i++) {
            memcpy(buffer + size + i * width, srcBuf1 + i * stride, width);
        }
    }

    fflush(stdout);

    fwrite(buffer, 1, size + size1, yuvFd);

    fflush(yuvFd);

    if (yuvFd)
        fclose(yuvFd);
    if (buffer) {
        free(buffer);
        test_vio_info("free buffer %s.\n", "PymDumpToFile2plane");
    }

    test_vio_info("filedump(%s, size(%d) is successed\n", filename, size);

    return 0;
}

/**
 * dump_pym_v3: dump all availale layer of pym v3.
 * @pym_buf: pym v3 buf you need to dump;
 * @index: get data index, use in file name;
 * @pid: pid of this process, use in file name;
 */
void dump_pym_v3(pym_buffer_v3_t pym_buf, int index, int pid) {
    char file_name[256] = { 0 };
    int size = 0;
    for (int i = 0; i < 6; i++) {
        snprintf(file_name, sizeof(file_name),
            "./pid%05d_pym_v3_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_ds%d_%d_%d.yuv", 
            pid, pym_buf.pym_img_info.pipeline_id, index, pym_buf.pym_img_info.frame_id,
            pym_buf.pym_img_info.time_stamp, i, pym_buf.ds_out[i].width, pym_buf.ds_out[i].height);
        size = pym_buf.ds_out[i].width * pym_buf.ds_out[i].height;
        if (size == 0) {
            test_vio_info("pym_buf.ds_out[%d].width=%d, height=%d", 
                i, pym_buf.ds_out[i].width, pym_buf.ds_out[i].height);
        }
        else {
            PymDumpToFile2plane(file_name, pym_buf.ds_out[i].addr[0],
                pym_buf.ds_out[i].addr[1], size, size / 2,
                pym_buf.ds_out[i].width, pym_buf.ds_out[i].height, pym_buf.ds_out[i].stride_size);
        }

    }
}

/**
 * time_cost: calculate time cost, results can be returned in s/ms/us/ns.
 * @time1: first timespec;
 * @time2: second timespec;
 * @unit: time unit, s/ms/us/ns
 */
int64_t time_cost(struct timespec time1, struct timespec time2, time_calculate_unit_e unit){
    int64_t time_calculate_base = 1000 * 1000;
    switch(unit){
        case SECOND:
            time_calculate_base = 1000 * 1000 * 1000;
            break;
        case MILLISECOND:
            time_calculate_base = 1000 * 1000;
            break;
        case MICROSECOND:
            time_calculate_base = 1000;
            break;
        case NANOSECOND:
            time_calculate_base = 1;
            break;
        default:
            test_vio_warn("Invalid unit(%d), Use ms as default", unit);
            break;
    }
    int64_t time_cost_ns = (time2.tv_sec - time1.tv_sec) * 1000 * 1000 * 1000 + (time2.tv_nsec - time1.tv_nsec);
    return time_cost_ns / time_calculate_base;
}

/**
 * vio_cam_setup: setup vio test, include vio/cam init/start.
 * author: zhonghao.wang
 * @ctx: test context structure;
 * @setup_api_mask: Bitwise specifies the setup apis to call. 
 *                  bit0: vio_init; bit1: cam_init; bit2: vio_start; bit3: cam_start
 */
int vio_cam_setup(vio_test_context_t ctx, int setup_api_mask){
    int ret = 0;
    struct timespec tp_1, tp_2;
    if((ctx.vio_pipe_mask > 0) && (setup_api_mask & BIT(0))){
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
        ret = hb_vio_init(ctx.vpm_cfg_file);
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
        if(ret != 0){
            test_vio_err("hb_vio_init(%s) failed... ret=%d", ctx.vpm_cfg_file, ret);
            goto api_err;
        } else {
            test_vio_info("hb_vio_init(%s) success, time cost %ld ms", ctx.vpm_cfg_file, time_cost(tp_1, tp_2, MILLISECOND));
        }
    }

    if((ctx.cam_port_mask > 0) && (setup_api_mask & BIT(1))){
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
        ret = hb_cam_init(ctx.cam_index, ctx.cam_cfg_file);
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
        if(ret != 0){
            test_vio_err("hb_cam_init(%s) failed... ret=%d", ctx.cam_cfg_file, ret);
            goto api_err;
        } else {
            test_vio_info("hb_cam_init(%s) success, time cost %ld ms", ctx.cam_cfg_file, time_cost(tp_1, tp_2, MILLISECOND));
        }
    }

    if((ctx.vio_pipe_mask > 0) && (setup_api_mask & BIT(2))){
        for(int i = 0; i < MAX_PIPE; i++){
            if(BIT(i) & ctx.vio_pipe_mask){
                clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
                ret = hb_vio_start_pipeline(i);
                clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
                if(ret != 0){
                    test_vio_err("hb_vio_start_pipeline(%d) failed... ret=%d", i, ret);
                    goto api_err;
                } else {
                    test_vio_info("hb_vio_start_pipeline(%d) success, time cost %ld ms", i, time_cost(tp_1, tp_2, MILLISECOND));
                }
            }
        }
    }

    if((ctx.cam_port_mask > 0) && (setup_api_mask & BIT(3))){
        for(int i = 0; i < MAX_PIPE; i++){
            if(BIT(i) & ctx.cam_port_mask){
                clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
                ret = hb_cam_start(i);
                clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
                if(ret != 0){
                    test_vio_err("hb_cam_start(%d) failed... ret=%d", i, ret);
                    goto api_err;
                } else {
                    test_vio_info("hb_cam_start(%d) success, time cost %ld ms", i, time_cost(tp_1, tp_2, MILLISECOND));
                }
            }
        }
    }

api_err:
    return ret;
 
}

/**
 * vio_cam_setup: teardown vio test, include vio/cam stop/deinit.
 * author: zhonghao.wang
 * @ctx: test context structure;
 * @teardown_api_mask: Bitwise specifies the teardown apis to call. 
 *                     bit0: vio_deinit; bit1: cam_deinit; bit2: vio_stop; bit3: cam_stop
 */
int vio_cam_teardown(vio_test_context_t ctx, int teardown_api_mask){
    int ret = 0;
    struct timespec tp_1, tp_2;
    if((ctx.cam_port_mask > 0) && (teardown_api_mask & BIT(3))){
        for(int i = 0; i < MAX_PIPE; i++){
            if(BIT(i) & ctx.cam_port_mask){
                clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
                ret = hb_cam_stop(i);
                clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
                if(ret != 0){
                    test_vio_err("hb_cam_stop(%d) failed... ret=%d", i, ret);
                } else {
                    test_vio_info("hb_cam_stop(%d) success, time cost %ld ms", i, time_cost(tp_1, tp_2, MILLISECOND));
                }
            }
        }
    }

    if((ctx.vio_pipe_mask > 0) && (teardown_api_mask & BIT(2))){
        for(int i = 0; i < MAX_PIPE; i++){
            if(BIT(i) & ctx.vio_pipe_mask){
                clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
                ret = hb_vio_stop_pipeline(i);
                clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
                if(ret != 0){
                    test_vio_err("hb_vio_stop_pipeline(%d) failed... ret=%d", i, ret);
                } else {
                    test_vio_info("hb_vio_stop_pipeline(%d) success, time cost %ld ms", i, time_cost(tp_1, tp_2, MILLISECOND));
                }
            }
        }
    }

    if((ctx.cam_port_mask > 0) && (teardown_api_mask & BIT(1))){
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
        ret = hb_cam_deinit(ctx.cam_index);
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
        if(ret != 0){
            test_vio_err("hb_cam_deinit(%d) failed... ret=%d", ctx.cam_index, ret);
        } else {
            test_vio_info("hb_cam_deinit(%d) success, time cost %ld ms", ctx.cam_index, time_cost(tp_1, tp_2, MILLISECOND));
        }
    }

    if((ctx.vio_pipe_mask > 0) && (teardown_api_mask & BIT(0))){
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
        ret = hb_vio_deinit();
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
        if(ret != 0){
            test_vio_err("hb_vio_deinit() failed... ret=%d", ret);
        } else {
            test_vio_info("hb_vio_deinit() success, time cost %ld ms", time_cost(tp_1, tp_2, MILLISECOND));
        }
    }

    return ret;
}

/**
 * check_frame_info: check frame info (frame_id / timestamp / tv ).
 * author: zhonghao.wang
 * @former_frame_info: frame info of former frame;
 * @current_frame_info: frame info of current frame;
 * @fps: expect fps, use to calculate expect timestamp/tv diff
 * @time_tolerance: time tolerance(us) when compare timestamp/tv
 */
void check_frame_info(image_info_t former_frame_info, image_info_t current_frame_info, int fps, int64_t time_tolerance){
    int frame_diff = current_frame_info.frame_id - former_frame_info.frame_id;
    int64_t expect_timestamp_diff = 1000 * 1000 * 1000 / fps;
    int64_t expect_tv_diff = 1000 * 1000 / fps;
    int64_t timestamp_diff = current_frame_info.time_stamp - former_frame_info.time_stamp;
    int64_t tv_diff = ((current_frame_info.tv.tv_sec - former_frame_info.tv.tv_sec) * 1000 * 1000) + (current_frame_info.tv.tv_usec - former_frame_info.tv.tv_usec);
    if(frame_diff <= 0){
        test_vio_err("pipe %d frame diff = %d, current frame id is %d, former frame id is %d", \
            current_frame_info.pipeline_id, frame_diff, current_frame_info.frame_id, former_frame_info.frame_id);
    } else if ((frame_diff > 1) && (frame_diff <= 3)){
        g_frame_drop_cnt[current_frame_info.pipeline_id] += (frame_diff - 1);
        test_vio_info("pipe %d frame diff = %d, current frame id is %d, former frame id is %d", \
            current_frame_info.pipeline_id, frame_diff, current_frame_info.frame_id, former_frame_info.frame_id);
    } else if (frame_diff > 3){
        g_frame_drop_cnt[current_frame_info.pipeline_id] += (frame_diff - 1);
        test_vio_warn("pipe %d frame diff = %d, current frame id is %d, former frame id is %d", \
            current_frame_info.pipeline_id, frame_diff, current_frame_info.frame_id, former_frame_info.frame_id);
    }

    if (timestamp_diff <= 0){
        test_vio_err("pipe %d frame id %d and %d timestamp diff(%ld) <= 0", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, former_frame_info.frame_id, timestamp_diff);
    } else if ((timestamp_diff > expect_timestamp_diff + (time_tolerance * 1000)) || (timestamp_diff < expect_timestamp_diff - (time_tolerance * 1000))){
        test_vio_warn("pipe %d frame id %d and %d timestamp diff = %ld, expect timestamp diff is %ld", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, former_frame_info.frame_id, timestamp_diff, expect_timestamp_diff);
    }

    if (tv_diff <= 0){
        test_vio_err("pipe %d frame id %d and %d tv diff(%ld) <= 0", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, former_frame_info.frame_id, tv_diff);
    } else if ((tv_diff > expect_tv_diff + time_tolerance) || (tv_diff < expect_tv_diff - time_tolerance)){
        test_vio_warn("pipe %d frame id %d and %d tv diff = %ld, expect tv diff is %ld", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, former_frame_info.frame_id, tv_diff, expect_tv_diff);
    }
    
    
}

/**
 * check_frame_info_usr: check frame info (frame_id / timestamp / tv ), user choose which items to check.
 * author: zhonghao.wang
 * @former_frame_info: frame info of former frame;
 * @current_frame_info: frame info of current frame;
 * @fps: expect fps, use to calculate expect timestamp/tv diff
 * @time_tolerance: time tolerance(us) when compare timestamp/tv
 * @check_mask: choose check items, see info_check_e
 */
void check_frame_info_usr(image_info_t former_frame_info, image_info_t current_frame_info, int fps, int64_t time_tolerance, int check_mask){
    int frame_diff = current_frame_info.frame_id - former_frame_info.frame_id;
    int64_t expect_timestamp_diff = 1000 * 1000 * 1000 / fps;
    int64_t expect_tv_diff = 1000 * 1000 / fps;
    int64_t timestamp_diff = current_frame_info.time_stamp - former_frame_info.time_stamp;
    int64_t tv_diff = ((current_frame_info.tv.tv_sec - former_frame_info.tv.tv_sec) * 1000 * 1000) + 
                                            (current_frame_info.tv.tv_usec - former_frame_info.tv.tv_usec);
    int64_t max_ts_diff = expect_timestamp_diff + (time_tolerance * 1000);
    int64_t min_ts_diff = expect_timestamp_diff - (time_tolerance * 1000);
    int64_t max_tv_diff = expect_tv_diff + time_tolerance;
    int64_t min_tv_diff = expect_tv_diff - time_tolerance;
    if((frame_diff <= 0) && (check_mask & FRAME_DIFF_LE_ZERO)){
        test_vio_err("pipe %d frame diff = %d, current frame id is %d, former frame id is %d", \
            current_frame_info.pipeline_id, frame_diff, current_frame_info.frame_id, former_frame_info.frame_id);
    } else if ((frame_diff > 1) && (frame_diff <= 3) && (check_mask & FRAME_DROP)){
        g_frame_drop_cnt[current_frame_info.pipeline_id] += (frame_diff - 1);
        test_vio_info("pipe %d frame diff = %d, current frame id is %d, former frame id is %d", \
            current_frame_info.pipeline_id, frame_diff, current_frame_info.frame_id, former_frame_info.frame_id);
    } else if ((frame_diff > 3) && (check_mask & FRAME_DROP)){
        g_frame_drop_cnt[current_frame_info.pipeline_id] += (frame_diff - 1);
        test_vio_warn("pipe %d frame diff = %d, current frame id is %d, former frame id is %d", \
            current_frame_info.pipeline_id, frame_diff, current_frame_info.frame_id, former_frame_info.frame_id);
    }

    if ((timestamp_diff <= 0) && (check_mask & TS_DIFF_LE_ZERO)) {
        test_vio_err("pipe %d frame id %d and %d timestamp diff(%ld) <= 0", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, former_frame_info.frame_id, timestamp_diff);
    } else if ((check_mask & TS_JUMP) && ((timestamp_diff > max_ts_diff) || (timestamp_diff < min_ts_diff))){
        test_vio_warn("pipe %d frame id %d and %d timestamp diff = %ld, expect timestamp diff is %ld", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, 
            former_frame_info.frame_id, timestamp_diff, expect_timestamp_diff);
    }

    if ((tv_diff <= 0) && (check_mask & TV_DIFF_LE_ZERO)){
        test_vio_err("pipe %d frame id %d and %d tv diff(%ld) <= 0", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, former_frame_info.frame_id, tv_diff);
    } else if ((check_mask & TV_JUMP) && ((tv_diff > max_tv_diff) || (tv_diff < min_tv_diff))){
        test_vio_warn("pipe %d frame id %d and %d tv diff = %ld, expect tv diff is %ld", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, 
            former_frame_info.frame_id, tv_diff, expect_tv_diff);
    }
    
    
}

/**
 * print_frame_info: print frame info (frame_id / timestamp / tv ).
 * author: zhonghao.wang
 * @data_type: vio data type;
 * @buf: frame buffer;
 */
void print_frame_info(VIO_DATA_TYPE_E data_type, void* buf){
    hb_vio_buffer_t* vio_buf = NULL;
    pym_buffer_v3_t* pym_v3_buf = NULL;
    uint64_t tv_us = 0;
    if(data_type == HB_VIO_PYM_DATA_V3){
        pym_v3_buf = (pym_buffer_v3_t*)buf;
        tv_us = pym_v3_buf->pym_img_info.tv.tv_sec * 1000 * 1000 + pym_v3_buf->pym_img_info.tv.tv_usec;
        test_vio_info("pipe(%d) data_type (%s), frame_id=%d, timestamp=%ld, tv=%ld", \
                pym_v3_buf->pym_img_info.pipeline_id, vio_buf_name[data_type], pym_v3_buf->pym_img_info.frame_id, \
                pym_v3_buf->pym_img_info.time_stamp, tv_us);
        test_vio_verbose("pipe(%d) data_type (%s), frame_id=%d, buf_index %d, fd0 %d, fd1 %d, size0 %d, size1 %d, img_format %d", \
                pym_v3_buf->pym_img_info.pipeline_id, vio_buf_name[data_type], pym_v3_buf->pym_img_info.frame_id, \
                pym_v3_buf->pym_img_info.buf_index, pym_v3_buf->pym_img_info.fd[0], pym_v3_buf->pym_img_info.fd[1], \
                pym_v3_buf->pym_img_info.size[0], pym_v3_buf->pym_img_info.size[1], pym_v3_buf->pym_img_info.img_format);
        for(int i = 0; i < 6; i++){
            test_vio_verbose("pipe(%d) data_type (%s), frame_id=%d, ds[%d] width %d, height %d, stride %d, fd[0] %d, fd[1] %d, addr[0] 0x%lx, addr[1] 0x%lx, paddr[0] 0x%lx, paddr[1] 0x%lx", \
                pym_v3_buf->pym_img_info.pipeline_id, vio_buf_name[data_type], pym_v3_buf->pym_img_info.frame_id, i, \
                pym_v3_buf->ds_out[i].width, pym_v3_buf->ds_out[i].height, pym_v3_buf->ds_out[i].stride_size, \
                pym_v3_buf->ds_out[i].fd[0], pym_v3_buf->ds_out[i].fd[1], (uint64_t)pym_v3_buf->ds_out[i].addr[0], \
                (uint64_t)pym_v3_buf->ds_out[i].addr[1], pym_v3_buf->ds_out[i].paddr[0], pym_v3_buf->ds_out[i].paddr[1]);
        }
        
    } else {
        vio_buf = (hb_vio_buffer_t*)buf;
        tv_us = vio_buf->img_info.tv.tv_sec * 1000 * 1000 + vio_buf->img_info.tv.tv_usec;
        test_vio_info("pipe(%d) data_type (%s), frame_id=%d, timestamp=%ld, tv=%ld", \
                vio_buf->img_info.pipeline_id, vio_buf_name[data_type], vio_buf->img_info.frame_id, \
                vio_buf->img_info.time_stamp, tv_us);
        test_vio_verbose("pipe(%d) data_type (%s), frame_id=%d, buf_index %d, fd0 %d, fd1 %d, size0 %d, size1 %d, img_format %d", \
                vio_buf->img_info.pipeline_id, vio_buf_name[data_type], vio_buf->img_info.frame_id, \
                vio_buf->img_info.buf_index, vio_buf->img_info.fd[0], vio_buf->img_info.fd[1], \
                vio_buf->img_info.size[0], vio_buf->img_info.size[1], vio_buf->img_info.img_format);
        test_vio_verbose("pipe(%d) data_type (%s), frame_id=%d, width %d, height %d, stride %d, fd[0] %d, fd[1] %d, addr[0] 0x%lx, addr[1] 0x%lx, paddr[0] 0x%lx, paddr[1] 0x%lx", \
                vio_buf->img_info.pipeline_id, vio_buf_name[data_type], vio_buf->img_info.frame_id, \
                vio_buf->img_addr.width, vio_buf->img_addr.height,vio_buf->img_addr.stride_size, vio_buf->img_addr.fd[0], vio_buf->img_addr.fd[1], \
                (uint64_t)vio_buf->img_addr.addr[0], (uint64_t)vio_buf->img_addr.addr[1], vio_buf->img_addr.paddr[0], vio_buf->img_addr.paddr[1]);
    }
}

/**
 * fillback_pym: single frame fillback pym.
 * author: zhonghao.wang
 * @pipeline_id: pipeline id you need to get data;
 * @srcBuf: y addr of the image to fillback;
 * @srcBuf1: uv addr of the image to fillback;
 * @output_buf: pym fillback output buf
 */
int fillback_pym(int pipeline_id, char* srcBuf, char* srcBuf1, pym_buffer_v3_t* output_buf){
    int ret = 0;
    int y_size = 0;
    int uv_size = 0;
    hb_vio_buffer_t src_vio_buf;
    ret = hb_vio_get_data(pipeline_id, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_vio_buf);
    if(ret != 0){
        test_vio_err("hb_vio_get_data failed, pipe_id:%d, ret=%d", pipeline_id, ret);
        return ret;
    }
    y_size = src_vio_buf.img_addr.stride_size * src_vio_buf.img_addr.height;
    uv_size = y_size / 2;
    memcpy(src_vio_buf.img_addr.addr[0], srcBuf, y_size);
    memcpy(src_vio_buf.img_addr.addr[1], srcBuf1, uv_size);
    hb_mem_flush_buf_with_vaddr((uint64_t)src_vio_buf.img_addr.addr[0], y_size);
    hb_mem_flush_buf_with_vaddr((uint64_t)src_vio_buf.img_addr.addr[1], uv_size);
    ret = hb_vio_run_pym(pipeline_id, &src_vio_buf);
    if (ret != 0) {
        test_vio_err("hb_vio_run_pym(%d) fail, ret=%d", pipeline_id, ret);
        return ret;
    }
    ret = hb_vio_get_data(pipeline_id, HB_VIO_PYM_DATA_V3, output_buf);
    if (ret != 0) {
        test_vio_err("hb_vio_get_data failed, pipe_id:%d, ret=%d", pipeline_id, ret);
    }
    ret = hb_vio_free_pymbuf(pipeline_id, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_vio_buf);
    if (ret != 0) {
        test_vio_err("hb_vio_free_pymbuf failed, pipe_id:%d, ret=%d", pipeline_id, ret);
    }
    return ret;
    
}

/**
 * fillback_gdc: single frame fillback gdc.
 * author: zhonghao.wang
 * @pipeline_id: pipeline id you need to get data;
 * @srcBuf: y addr of the image to fillback;
 * @srcBuf1: uv addr of the image to fillback;
 * @output_buf: gdc fillback output buf
 */
int fillback_gdc(int pipeline_id, char* srcBuf, char* srcBuf1, int rotate, hb_vio_buffer_t* output_buf){
    int ret = 0;
    int y_size = 0;
    int uv_size = 0;
    hb_vio_buffer_t src_vio_buf;
    ret = hb_vio_get_data(pipeline_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_vio_buf);
    if(ret != 0){
        test_vio_err("hb_vio_get_data failed, pipe_id:%d, ret=%d", pipeline_id, ret);
        return ret;
    }
    y_size = src_vio_buf.img_addr.stride_size * src_vio_buf.img_addr.height;
    uv_size = y_size / 2;
    memcpy(src_vio_buf.img_addr.addr[0], srcBuf, y_size);
    memcpy(src_vio_buf.img_addr.addr[1], srcBuf1, uv_size);
    hb_mem_flush_buf_with_vaddr((uint64_t)src_vio_buf.img_addr.addr[0], y_size);
    hb_mem_flush_buf_with_vaddr((uint64_t)src_vio_buf.img_addr.addr[1], uv_size);
    ret = hb_vio_run_gdc(pipeline_id, &src_vio_buf, output_buf, rotate);
    if (ret != 0) {
        test_vio_err("hb_vio_run_gdc(%d) fail, ret=%d", pipeline_id, ret);
    }
    ret = hb_vio_free_gdcbuf(pipeline_id, &src_vio_buf);
    if (ret != 0) {
        test_vio_err("hb_vio_free_gdcbuf failed, pipe_id:%d, ret=%d", pipeline_id, ret);
    }
    return ret;
    
}

/**
 * alloc_com_buffer: alloc hbmem common buf.
 * @buf: hb mem common buf;
 * @size: size you need to alloc;
 * @cached: if the buf is cached;
 */
int32_t alloc_com_buffer(hb_mem_common_buf_t *buf, uint32_t size, uint32_t cached){
	int32_t ret;
	int64_t alloc_flags = 0;

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN;

	memset(buf, 0, sizeof(hb_mem_common_buf_t));
	if (cached == 1)
		alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	ret = hb_mem_alloc_com_buf(size, alloc_flags, buf);
	if (ret < 0) {
		test_vio_err("hb_mem_alloc_com_buf size %u failed \n", size);
		return ret;
	}

	return ret;
}

/**
 * alloc_graphic_buffer: alloc hbmem graphic buf.
 * @buf: hb mem graphic buf;
 * @width: width of the image;
 * @height: height of the image;
 * @cached: if the buf is cached;
 * @format: image format, see mem_pixel_format_t
 */
int32_t alloc_graphic_buffer(hb_mem_graphic_buf_t *buf, uint32_t width, uint32_t height, uint32_t cached, int32_t format){
	int32_t ret;
	int64_t alloc_flags = 0;
	int32_t stride;

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN;

	memset(buf, 0, sizeof(hb_mem_graphic_buf_t));
	if (cached == 1)
		alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	switch (format) {
	case MEM_PIX_FMT_RAW24:
		stride = width * 3;
		break;
	case MEM_PIX_FMT_RAW16:
		stride = width * 2;
		break;
	case MEM_PIX_FMT_RAW12:
		stride = width * 3 / 2;
		break;
	case MEM_PIX_FMT_RAW8:
		stride = width;
		break;
	default:
		stride = width;
		break;
	}
	ret = hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride, height, buf);
	if (ret < 0) {
		test_vio_err("hb_mem_alloc_graph_buf ret %d failed \n", ret);
		return ret;
	}

	return ret;
}

/**
 * trans_vio_cam_type: trans vio data type to cam.
 * @vio_type: hb mem graphic buf;
 * @cam_type: width of the image;
 */
void trans_vio_cam_type(VIO_DATA_TYPE_E vio_type, CAM_DATA_TYPE_E* cam_type){
    switch(vio_type){
        case HB_VIO_CIM_RAW_DATA: *cam_type = HB_CAM_RAW_DATA; break;
        case HB_VIO_CIM_YUV_DATA: *cam_type = HB_CAM_YUV_DATA; break;
        case HB_VIO_CIM_ROI_DATA: *cam_type = HB_CAM_ROI_DATA; break;
        case HB_VIO_EMBED_DATA: *cam_type = HB_CAM_EMB_DATA; break;
        case HB_VIO_EMBED_INFO: *cam_type = HB_CAM_EMB_INFO; break;
        default:
            test_vio_warn("Cannot transfer this vio type to cam type");
            break;
    }
}

/**
 * free_vio_buf: free vio buffer, support gdc/isp/cam.
 * @type: vio data type of the buffer;
 * @buf: the buf you need to free;
 */
void free_vio_buf(VIO_DATA_TYPE_E type , hb_vio_buffer_t* buf){
    CAM_DATA_TYPE_E cam_data_type = HB_CAM_RAW_DATA;
    int ret = 0;
    if(type > HB_VIO_PYM_DATA_V3){
        trans_vio_cam_type(type, &cam_data_type);
    }
    switch(type){
        case HB_VIO_ISP_YUV_DATA:
        case HB_VIO_ISP_RAW_DATA:
            ret = hb_vio_free_ispbuf(buf->img_info.pipeline_id, buf);
            break;
        case HB_VIO_GDC_DATA:
        case HB_VIO_GDC1_DATA:
            ret = hb_vio_free_gdcbuf(buf->img_info.pipeline_id, buf);
            break;
        case HB_VIO_CIM_YUV_DATA: 
        case HB_VIO_CIM_RAW_DATA:
        case HB_VIO_CIM_ROI_DATA:
        case HB_VIO_EMBED_DATA:
        case HB_VIO_EMBED_INFO:
            ret = hb_cam_free_data(buf->img_info.pipeline_id, cam_data_type, (void*)buf);
            break;
        default:
            test_vio_warn("unknown data type %d to free, do nothing", type);
            break;
    }

    if(ret != 0){
        test_vio_err("free data type %d failed, ret = %d", type, ret);
    }

}

/**
 * calc_fps: calculate fps, and check if it meets the expect fps
 * usage: call this function every frame you get.
 * @pipe_id: pipeline id;
 * @flag: flag to determine first/last/mid frame
 * @expect_fps: expect fps, If the actual fps differs from the expected fps by more than 1, an error will be reported
 */
void calc_fps(int pipe_id, calc_fps_flag_e flag, int expect_fps){
    static struct timespec startTime[MAX_PIPE];
    static struct timespec endTime[MAX_PIPE];
    static struct timespec former_tp[MAX_PIPE];
    static int former_frame_index[MAX_PIPE] = {0};
    static int current_frame_index[MAX_PIPE] = {0};
    struct timespec now_tp;
    float total_fps = 0.0;
    float second_fps = 0.0;
    float total_time = 0.0;
    float second_time = 0.0;
    current_frame_index[pipe_id]++;

    if(flag == FIRST_FRAME){
        clock_gettime(CLOCK_MONOTONIC_RAW, &startTime[pipe_id]);
        former_frame_index[pipe_id] = 1;
        former_tp[pipe_id] = startTime[pipe_id];
    } else if (flag == LAST_FRAME){
        clock_gettime(CLOCK_MONOTONIC_RAW, &endTime[pipe_id]);
        total_time = ((float)time_cost(startTime[pipe_id], endTime[pipe_id], MILLISECOND)) / 1000.0;
        total_fps = ((float)current_frame_index[pipe_id]) / total_time;
        if((expect_fps > 0) && (current_frame_index[pipe_id] >= 500) && 
            ((total_fps < (float)expect_fps - 0.1f) || (total_fps > (float)expect_fps + 0.1f))){
            test_vio_err("pipe %d get %d frame in %.1f seconds, total average fps %.3f error, expect fps %d", 
                        pipe_id, current_frame_index[pipe_id], total_time, total_fps, expect_fps);
        } else {
            test_vio_info("pipe %d get %d frame in %.1f seconds, total average fps %.3f", 
                        pipe_id, current_frame_index[pipe_id], total_time, total_fps);
        }
        
        former_frame_index[pipe_id] = 1;
        current_frame_index[pipe_id] = 0;
    } else {
        clock_gettime(CLOCK_MONOTONIC_RAW, &now_tp);
        if (time_cost(former_tp[pipe_id], now_tp, MILLISECOND) > 1000){
            second_time = ((float)time_cost(former_tp[pipe_id], now_tp, MILLISECOND)) / 1000.0;
            second_fps = ((float)(current_frame_index[pipe_id] - former_frame_index[pipe_id])) / second_time;
            if((expect_fps > 0) && ((second_fps < (float)expect_fps - 1.0f) || (second_fps > (float)expect_fps + 1.0f))){
                test_vio_warn("pipe %d second average fps %.3f, expect fps %d", pipe_id, second_fps, expect_fps);
            } else {
                test_vio_info("pipe %d second average fps %.3f", pipe_id, second_fps);
            }
            
            former_frame_index[pipe_id] = current_frame_index[pipe_id];
            former_tp[pipe_id] = now_tp;
        }

    }
    
}


/**
 * load_file_2_buff: load file to the specified address
 * @path: file path;
 * @filebuff: address to load the file
 * @size: buf size
 */
uint32_t load_file_2_buff(const char *path, char *filebuff, int32_t size)
{
    FILE *file = NULL;
    struct stat statbuf;
    uint32_t size_read = 0;

    file = fopen(path, "r");
    if (NULL == file) {
        test_vio_info("file %s open failed\n", path);
        return -1;
    }
    stat(path, &statbuf);
    if (0 == statbuf.st_size) {
        test_vio_info("read file size is zero:%s, %ld, %d\n", path, statbuf.st_size, size);
        fclose(file);
        return -1;
    }
    size_read = fread(filebuff, 1, size, file);
    fclose(file);
    test_vio_info("file %s read size %u\n", path, size_read);
    return size_read;
}