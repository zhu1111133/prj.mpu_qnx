#include "StitchHandler.hpp"
#include "logger.hpp"

StitchHandler::StitchHandler()
{
    std::ignore = Init();
}

StitchHandler::~StitchHandler()
{
    Deinit();
}

bool StitchHandler::Init(){
    hb_mem_module_open();
    int32_t ret = hb_videostitch_init();
    if (ret < 0) {
        loge("hb_videostitch_init faild, ret = %d\n", ret);
        return false;
    }
    return true;
}

void StitchHandler::Deinit(){
    int32_t ret = hb_videostitch_deinit();
    if (ret < 0) {
        loge("hb_videostitch_deinit faild, ret = %d\n", ret);
        return;
    }
}

bool StitchHandler::ParseCfg(std::string cfg_file, stitch_test_ctx_t &test_ctx){
    if (stitch_cfg_parser(cfg_file.c_str(), &test_ctx) != 0) {
        loge("parser stitch cfg file faild, cfg_file = %s\n", cfg_file.c_str());
        return false;
    }
    return true;
}


bool StitchHandler::Stitch(const std::vector<std::pair<pym_buffer_v3_t, uint32_t>> &src_bufs, stitch_test_ctx_t &test_ctx, hb_mem_graphic_buf_t &dst_buf){
    uint32_t size_y = 0;
    if(src_bufs.size() != test_ctx.src_nums){
        loge("stitch num error, src_bufs.size = %d, test_ctx.src_nums = %d\n", src_bufs.size(), test_ctx.src_nums);
        return false;
    }

    test_ctx.mode_ctrl.working_mode = STITCH_MODE_EXTERNAL_BUF;
    int32_t ret = hb_videostitch_set_cfg(test_ctx.mode_ctrl, test_ctx.roi_num, test_ctx.roi_cfg, &test_ctx.lut_table, NULL);
    if (ret < 0) {
        loge("hb_videostitch_set_cfg faild, ret = %d\n", ret);
        return false;
    }

    for(int i = 0; i < src_bufs.size(); i++){
        size_y = src_bufs[i].first.ds_out[src_bufs[i].second].height * src_bufs[i].first.ds_out[src_bufs[i].second].stride_size;
        test_ctx.src_frames[i].pic_id = 0;
        test_ctx.src_frames[i].buf_index = 0;
        test_ctx.src_frames[i].virt_y_addr = (char *)src_bufs[i].first.ds_out[src_bufs[i].second].addr[0];
        if(src_bufs[i].first.ds_out[src_bufs[i].second].addr[1] == nullptr){
            test_ctx.src_frames[i].virt_uv_addr = (char *)src_bufs[i].first.ds_out[src_bufs[i].second].addr[0] + size_y;
        }else{
            test_ctx.src_frames[i].virt_uv_addr = (char *)src_bufs[i].first.ds_out[src_bufs[i].second].addr[1];
        }
        test_ctx.src_frames[i].y_size = size_y;
        test_ctx.src_frames[i].uv_size = size_y >> 1;
    }

    hb_mem_flush_buf_with_vaddr((uint64_t)dst_buf.virt_addr[0], dst_buf.size[0]);
    hb_mem_flush_buf_with_vaddr((uint64_t)dst_buf.virt_addr[1], dst_buf.size[1]);
    test_ctx.dst_frame.virt_y_addr = (char *)dst_buf.virt_addr[0];
    test_ctx.dst_frame.virt_uv_addr = (char *)dst_buf.virt_addr[1];
    test_ctx.dst_frame.y_size = dst_buf.size[0];
    test_ctx.dst_frame.uv_size = dst_buf.size[1];
    
    ret = hb_videostitch_blending_process(test_ctx.src_nums, test_ctx.src_frames, &test_ctx.dst_frame);
    if (ret < 0) {
        loge("hb_videostitch_blending_processe faild, ret = %d\n", ret);
        return false;
    }
    hb_mem_flush_buf_with_vaddr((uint64_t)dst_buf.virt_addr[0], dst_buf.size[0]);
    hb_mem_flush_buf_with_vaddr((uint64_t)dst_buf.virt_addr[1], dst_buf.size[1]);
    return true;
}

