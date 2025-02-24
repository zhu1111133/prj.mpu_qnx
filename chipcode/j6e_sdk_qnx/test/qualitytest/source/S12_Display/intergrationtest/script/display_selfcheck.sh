#!/bin/bash

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_nv12_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_nv12_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_nv21_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_nv21_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_nv16_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_nv16_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_nv61_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_nv61_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_yuv420p_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_yuv420p_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_yuyv_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_yuyv_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_yvyu_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_yvyu_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_uyvy_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_uyvy_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_vyuy_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_vyuy_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_argb_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_argb_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_nv61_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_nv61_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_rgb888_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_rgb888_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_bright_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_bright_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_contrast_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_contrast_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_hue_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_hue_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_saturation_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_saturation_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_alpha_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_alpha_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane1_nv12_wb_nv12_640x480_oneshot -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane1_nv12_wb_nv12_640x480_oneshot Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c plane6_tile_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo plane6_tile_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c bg_ver_wb_nv12_1280x720_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo bg_ver_wb_nv12_1280x720_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c flipx_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo flipx_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c flipy_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo flipy_wb_nv12_640x480_1fps Result: $result;done;

/app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -D -a vnode_fpga -c flipxy_wb_nv12_640x480_1fps -l 3 -M
if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
for i in [1 2 3];do echo flipxy_wb_nv12_640x480_1fps Result: $result;done;