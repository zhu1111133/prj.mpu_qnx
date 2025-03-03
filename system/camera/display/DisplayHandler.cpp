#include "DisplayHandler.hpp"
#include "logger.hpp"
#include "hb_mem_mgr.h"
#include "idu_interface.h"
#include "hbn_idu_cfg.h"
#include "hb_camera_interface.h"

DisplayHandler::DisplayHandler(uint32_t iduIdx, std::string cfgPath) :
    mIduIdx(iduIdx),
    mCfgPath(cfgPath),
    mPipeId(0)
{
    init();
}

DisplayHandler::~DisplayHandler()
{
    hb_vio_stop_pipeline(mPipeId);
    hb_vio_deinit();
}

void DisplayHandler::init()
{
    hb_mem_module_open();
    std::string dispCfgPath = mCfgPath + "/display_vio_config.json";
    int32_t ret = hb_vio_init(dispCfgPath.c_str());
    if (ret) {
        loge("failed to init vio %s[%d]", mCfgPath.c_str(), ret);
        return;
    }
    ret = hb_vio_start_pipeline(mPipeId); //TODO what is this pipe_id
    if (ret) {
        loge("failed to start pipeline[%d]", ret);
        hb_vio_deinit();
        return;
    }


#if 0
    // display(TX) 0/1
    int32_t ret = hb_disp_init_dev_cfg(mIduIdx, mCfgPath.c_str());
    if(ret) LogE << "hb_disp_init_dev_cfg failed" << ret;
#endif

}

void DisplayHandler::update(void *buf, uint32_t size)
{


    // TODO: load buf into mDispBuf
    // 1. memcpy buf into hb_vio_buffer_t
    // 2. map buf to hb_vio_buffer_t???
    // 3. get camera buf directly into pym
    // read_yuv420_file(src_pic, mDispBuf.img_addr.addr[0], mDispBuf.img_addr.addr[1], mDispBuf.img_info.size[0]);

    int32_t ret = hb_vio_run_pym(mPipeId, &mDispBuf);
    if (ret < 0) {
        hb_vio_free_pymbuf(mPipeId, HB_VIO_PYM_FEEDBACK_SRC_DATA, &mDispBuf);
        loge("pipe(%u)hb_vio_run_pym failed", mPipeId);
        return;
    }

    ret = hb_vio_free_pymbuf(mPipeId, HB_VIO_PYM_FEEDBACK_SRC_DATA, &mDispBuf);
    if (ret < 0) {
        loge("pipe(%u)pym frame%d src buf%d free failed.", mPipeId,
                  mDispBuf.img_info.frame_id, mDispBuf.img_info.buf_index);
    }

#if 0
    LogW << "display size" << size;
    channel_base_cfg_t ichn_cfg[IDU_ICHN_NUM] = {0};
    output_cfg_t output_cfg = {0};

    uint32_t i, k;
    int32_t ret = 0;

    for (i = 0; i < IDU_ICHN_NUM; i++) {
        memset(&ichn_cfg[i], 0, sizeof(channel_base_cfg_t));
        ret = hb_disp_get_channel_cfg_id(i, &ichn_cfg[i], mIduIdx);
        if (ret) {
            loge("failed to get channel%d config[%d]", i, ret);
            return;
        }
        if (ichn_cfg[i].enable != 1) {
            continue;
        }

        ret = hb_disp_check_video_bufaddr_valid_id(size, i, mIduIdx);
        if (ret) {
            loge("failed to check channel%d buffer vaild[%d]", i, ret);
            return;
        }

    }

    logi("[Step 1] Get output cfg");
    ret = hb_disp_get_output_cfg_id(&output_cfg, mIduIdx);
    if (ret) {
        loge("failed to get idu%d output config[%d]", mIduIdx, ret);
        return;
    }

    if ((output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable) && !output_cfg.wb_cfg.enable) {
        if (output_cfg.enable) {
            // once update, flash the screen one time
            // for ( k = 0; k < param->loop_cnt; k++) {
                for (i = 0; i < IDU_ICHN_NUM; i++){
                    if (ichn_cfg[i].enable != 1) {
                        continue;
                    }
                    //TODO need to check whether the channels could use the same buffer, currently we only use the 1st channel
                    ret = hb_disp_set_video_bufaddr_id(mIduIdx, i, buf[0], buf[1]);
                    if (ret) {
                        loge("failed to set channel%d buffer[%d]", i, ret);
                        return;
                    }
                }

                if (k == 0) {
                    ret = hb_disp_start_id(mIduIdx);
                    if (ret) {
                        loge("failed to start idu%d [%d]", mIduIdx, ret);
                        return;
                    }
                }

                ret = hb_disp_get_disp_done_sync_id(mIduIdx, 1);
                if (ret) {
                    loge("failed to wait idu%d vsync [%d]", mIduIdx, ret);
                    return;
                }

            // }
        } else {
            ret = hb_disp_start_id(mIduIdx);
            if (ret) {
                loge("failed to start idu%d [%d]", mIduIdx, ret);
                return;
            }
        }
    }

    ret = hb_disp_stop_id(mIduIdx);
    if (ret) {
        loge("failed to stop idu%d [%d]", mIduIdx, ret);
        return;
    }
#endif
}

void* DisplayHandler::getBuffer()
{
    int32_t ret = hb_vio_get_data(mPipeId, HB_VIO_PYM_FEEDBACK_SRC_DATA, &mDispBuf);
    if (ret < 0) {
        loge("Pipe(%u)can't get fd src buf, retry...", mPipeId);
        return nullptr;
    }
    return &mDispBuf;
}