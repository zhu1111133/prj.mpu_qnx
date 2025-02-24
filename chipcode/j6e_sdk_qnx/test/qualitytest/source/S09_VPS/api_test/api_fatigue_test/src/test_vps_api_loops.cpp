#include <gtest/gtest.h>
#include <getopt.h>
#include <iostream>

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpfhl_interface.h"
#include "hb_videostitch_interface.h"
#include "hb_mem_mgr.h"

#include "vio_log.h"
#include "test_vps_api_loops.h"
#include "cJSON.h"

class VPSApiFatigueTest : public  ::testing::Test {
    protected:
        virtual void SetUp() {
            test_vio_info("vps api fatigue test start.");
        }
        virtual void TearDown() {
            test_vio_info("vps api fatigue test stop.");
        }

};

TEST_F(VPSApiFatigueTest, cam_init_deinit_loops) {
    test_vio_info("vps api fatigue test: cam_init_deinit_loops");
    ASSERT_EQ(hb_vio_init(vpm_cfg_file), TEST_SUCCESS);
    for(int i = 0; i < test_loops; i++){
        test_vio_info("loop cnt %d", i);
        ASSERT_EQ(hb_cam_init(DEFAULT_CAM_INDEX, cam_cfg_file), TEST_SUCCESS);
        ASSERT_EQ(hb_cam_deinit(DEFAULT_CAM_INDEX), TEST_SUCCESS);
    }
    ASSERT_EQ(hb_vio_deinit(), TEST_SUCCESS);
}

TEST_F(VPSApiFatigueTest, cam_start_stop_loops) {
    test_vio_info("vps api fatigue test: cam_start_stop_loops");
    ASSERT_EQ(hb_vio_init(vpm_cfg_file), TEST_SUCCESS);
    ASSERT_EQ(hb_cam_init(DEFAULT_CAM_INDEX, cam_cfg_file), TEST_SUCCESS);
    for(int j = 0; j < MAX_PIPE; j++){
        if(pipe_mask & BIT(j)){
            ASSERT_EQ(hb_vio_start_pipeline(j), TEST_SUCCESS);
        }
    }

    for(int i = 0; i < test_loops; i++){
        test_vio_info("loop cnt %d", i);
        for(int j = 0; j < MAX_PIPE; j++){
            if(pipe_mask & BIT(j)){
                ASSERT_EQ(hb_cam_start(j), TEST_SUCCESS);
            }
        }

        for(int j = 0; j < MAX_PIPE; j++){
            if(pipe_mask & BIT(j)){
                ASSERT_EQ(hb_cam_stop(j), TEST_SUCCESS);
            }
        }
    }
    for(int j = 0; j < MAX_PIPE; j++){
        if(pipe_mask & BIT(j)){
            ASSERT_EQ(hb_vio_stop_pipeline(j), TEST_SUCCESS);
        }
    }
    ASSERT_EQ(hb_cam_deinit(DEFAULT_CAM_INDEX), TEST_SUCCESS);
    ASSERT_EQ(hb_vio_deinit(), TEST_SUCCESS);
}

TEST_F(VPSApiFatigueTest, cam_init_start_stop_deinit_loops) {
    test_vio_info("vps api fatigue test: cam_init_start_stop_deinit_loops");
    ASSERT_EQ(hb_vio_init(vpm_cfg_file), TEST_SUCCESS);
    
    for(int i = 0; i < test_loops; i++){
        test_vio_info("loop cnt %d", i);
        ASSERT_EQ(hb_cam_init(DEFAULT_CAM_INDEX, cam_cfg_file), TEST_SUCCESS);
        for(int j = 0; j < MAX_PIPE; j++){
            if(pipe_mask & BIT(j)){
                ASSERT_EQ(hb_vio_start_pipeline(j), TEST_SUCCESS);
            }
        }
        
        for(int j = 0; j < MAX_PIPE; j++){
            if(pipe_mask & BIT(j)){
                ASSERT_EQ(hb_cam_start(j), TEST_SUCCESS);
            }
        }

        for(int j = 0; j < MAX_PIPE; j++){
            if(pipe_mask & BIT(j)){
                ASSERT_EQ(hb_cam_stop(j), TEST_SUCCESS);
            }
        }

        for(int j = 0; j < MAX_PIPE; j++){
            if(pipe_mask & BIT(j)){
                ASSERT_EQ(hb_vio_stop_pipeline(j), TEST_SUCCESS);
            }
        }
        
        ASSERT_EQ(hb_cam_deinit(DEFAULT_CAM_INDEX), TEST_SUCCESS);
    }
    ASSERT_EQ(hb_vio_deinit(), TEST_SUCCESS);
}

TEST_F(VPSApiFatigueTest, vio_init_deinit_loops) {
    test_vio_info("vps api fatigue test: vio_init_deinit_loops");
    for(int i = 0; i < test_loops; i++){
        test_vio_info("loop cnt %d", i);
        ASSERT_EQ(hb_vio_init(vpm_cfg_file), TEST_SUCCESS);
        ASSERT_EQ(hb_vio_deinit(), TEST_SUCCESS);
    }
}

TEST_F(VPSApiFatigueTest, vio_start_stop_loops) {
    test_vio_info("vps api fatigue test: vio_start_stop_loops");
    ASSERT_EQ(hb_vio_init(vpm_cfg_file), TEST_SUCCESS);
    ASSERT_EQ(hb_cam_init(DEFAULT_CAM_INDEX, cam_cfg_file), TEST_SUCCESS);
    for(int i = 0; i < test_loops; i++){
        test_vio_info("loop cnt %d", i);
        for(int j = 0; j < MAX_PIPE; j++){
            if(pipe_mask & BIT(j)){
                ASSERT_EQ(hb_vio_start_pipeline(j), TEST_SUCCESS);
            }
        }

        for(int j = 0; j < MAX_PIPE; j++){
            if(pipe_mask & BIT(j)){
                ASSERT_EQ(hb_vio_stop_pipeline(j), TEST_SUCCESS);
            }
        }
    }
    ASSERT_EQ(hb_cam_deinit(DEFAULT_CAM_INDEX), TEST_SUCCESS);
    ASSERT_EQ(hb_vio_deinit(), TEST_SUCCESS);
}

TEST_F(VPSApiFatigueTest, vio_init_start_stop_deinit_loops) {
    test_vio_info("vps api fatigue test: vio_init_start_stop_deinit_loops");
    for(int i = 0; i < test_loops; i++){
        test_vio_info("loop cnt %d", i);
        ASSERT_EQ(hb_vio_init(vpm_cfg_file), TEST_SUCCESS);
        ASSERT_EQ(hb_cam_init(DEFAULT_CAM_INDEX, cam_cfg_file), TEST_SUCCESS);
        
            for(int j = 0; j < MAX_PIPE; j++){
                if(pipe_mask & BIT(j)){
                    ASSERT_EQ(hb_vio_start_pipeline(j), TEST_SUCCESS);
                }
            }

            for(int j = 0; j < MAX_PIPE; j++){
                if(pipe_mask & BIT(j)){
                    ASSERT_EQ(hb_cam_start(j), TEST_SUCCESS);
                }
            }

            for(int j = 0; j < MAX_PIPE; j++){
                if(pipe_mask & BIT(j)){
                    ASSERT_EQ(hb_cam_stop(j), TEST_SUCCESS);
                }
            }

            for(int j = 0; j < MAX_PIPE; j++){
                if(pipe_mask & BIT(j)){
                    ASSERT_EQ(hb_vio_stop_pipeline(j), TEST_SUCCESS);
                }
            }
        
        ASSERT_EQ(hb_cam_deinit(DEFAULT_CAM_INDEX), TEST_SUCCESS);
        ASSERT_EQ(hb_vio_deinit(), TEST_SUCCESS);
    }
}

TEST_F(VPSApiFatigueTest, stitch_init_deinit_loops) {
    test_vio_info("vps api fatigue test: stitch_init_deinit_loops");
    for(int i = 0; i < test_loops; i++){
        test_vio_info("loop cnt %d", i);
        ASSERT_EQ(hb_videostitch_init(), TEST_SUCCESS);
        ASSERT_EQ(hb_videostitch_deinit(), TEST_SUCCESS);
    }
}

TEST_F(VPSApiFatigueTest, sth_vpfhl_init_deinit_loops) {
    test_vio_info("vps api fatigue test: sth_vpfhl_init_deinit_loops");
    hbn_vnode_handle_t handle = 0;
    for(int i = 0; i < test_loops; i++){
        test_vio_info("loop cnt %d", i);
        handle = sthInit(0);
        ASSERT_GT(handle, 0);
        ASSERT_EQ(sthDeinit(handle), TEST_SUCCESS);
    }
}

TEST_F(VPSApiFatigueTest, pym_init_deinit_loops) {
    test_vio_info("vps api fatigue test: pym_init_deinit_loops");
    hbn_vnode_handle_t handle = 0;
#ifdef J6E_SOC
    int pym_num = 3;
    uint32_t pym_hw_list[3] = {0, 1, 4};
#else
    #ifdef J6P_SOC
        int pym_num = 6;
        uint32_t pym_hw_list[6] = {0, 1, 2, 3, 4, 5};
    #else
        #error Unable to confirm SOC type
    #endif 
#endif
    for(int i = 0; i < pym_num; i++){
        for(int j = 0; j < test_loops; j++){
            handle = pymInit(pym_hw_list[i]);
            ASSERT_GT(handle, 0);
            ASSERT_EQ(pymDeinit(handle), TEST_SUCCESS);
        }
    }
}

TEST_F(VPSApiFatigueTest, gdc_init_deinit_loops) {
    test_vio_info("vps api fatigue test: gdc_init_deinit_loops");
    hbn_vnode_handle_t handle = 0;
#ifdef J6E_SOC
    int gdc_num = 1;
    uint32_t gdc_hw_list[1] = {0};
#else
    #ifdef J6P_SOC
        int gdc_num = 2;
        uint32_t gdc_hw_list[2] = {0, 1};
    #else
        #error Unable to confirm SOC type
    #endif 
#endif
    for(int i = 0; i < gdc_num; i++){
        for(int j = 0; j < test_loops; j++){
            handle = gdcInit(gdc_hw_list[i]);
            ASSERT_GT(handle, 0);
            ASSERT_EQ(gdcDeinit(handle), TEST_SUCCESS);
        }
    }
}