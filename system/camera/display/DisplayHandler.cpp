#include "DisplayHandler.hpp"
#include "logger.hpp"
#include "hb_mem_mgr.h"
#include "idu_interface.h"
#include "hbn_idu_cfg.h"
#include "hb_camera_interface.h"
#include "logger.hpp"

#define LAYER_INDEX 0U

DisplayHandler::DisplayHandler(uint32_t iduIdx, std::string cfgPath) :
    mIduIdx(iduIdx),
    mCfgPath(cfgPath+"/idu_config.json")
{
    init();
}

DisplayHandler::~DisplayHandler()
{

}

void DisplayHandler::init()
{
    int32_t ret = 0;

    ret = hb_disp_init_dev_cfg(mIduIdx, mCfgPath.c_str());
    if (ret < 0) {
        loge("hb_disp_init_dev_cfg failed, ret: %d", ret);
        return;
    }

    ret = hb_disp_get_output_cfg_id(&output_cfg, mIduIdx);
	if (ret) {
		loge("failed to get idu%d output config[%d]\n", mIduIdx, ret);
		return;
	}

    ret = hb_disp_start_id(mIduIdx);
    if (ret < 0) {
        loge("hb_disp_start_id failed, ret: %d", ret);
        return;
    }
}

void DisplayHandler::deInit()
{
    int32_t ret = hb_disp_stop_id(mIduIdx);
    if (ret < 0) {
        loge("hb_disp_stop_id failed, ret: %d", ret);
        return;
    }

    ret = hb_disp_close_id(mIduIdx);
    if (ret < 0) {
        loge("hb_disp_close_id failed, ret: %d", ret);
        return;
    }
}

void DisplayHandler::update(void *buf)
{
    int32_t ret = 0, disp_done = 0;
    
    ret = hb_disp_set_video_bufaddr_id(mIduIdx, LAYER_INDEX, buf, nullptr);
    if (ret < 0) {
        loge("hb_disp_set_video_bufaddr_id failed, ret: %d", ret);
        return;
    }

    if (output_cfg.oneshot_en) {
        ret = hb_disp_set_disp_oneshot_trigger_id(mIduIdx);
        if (ret) {
            loge("failed to set idu%d oneshot[%d]\n", mIduIdx, ret);
            return;
        }
        do {
            disp_done = hb_disp_get_display_done_id(mIduIdx);
        }while (disp_done == 0);

        if (disp_done < 0) {
            loge("failed to get idu%d oneshot done[%d]\n", mIduIdx, disp_done);
            return;
        }
    } else {
        ret = hb_disp_get_disp_done_sync_id(mIduIdx, 1);
        if (ret) {
            loge("failed to wait idu%d vsync [%d]\n", mIduIdx, ret);
            return;
        }
    }
}