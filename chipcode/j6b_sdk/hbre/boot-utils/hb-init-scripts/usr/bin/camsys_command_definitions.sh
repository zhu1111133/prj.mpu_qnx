#!/bin/bash

# Command definitions
#VPF
register_command "cam_fps" \
                 "cat /sys/class/vps/flow/fps" \
                 "查看数据流帧率" \
                 "vpf"
register_command "cam_path_stat" \
                 "cat /sys/class/vps/flow/path_stat" \
                 "查看通路信息" \
                 "vpf"
register_command "cam_frame_done_log" \
                 "echo -n 'func vio_frame_done {parameters}p' >/sys/kernel/debug/dynamic_debug/control" \
                 "开启/关闭vio_frame_done事件日志" \
                 "vpf" \
                 "参数：[+/-]"
#SENSOR
register_command "sensor_cfg" \
                 "cat /sys/class/misc/port_{parameters}/status/cfg" \
                 "查看sensor 配置信息" \
                 "sensor" \
                 "参数：[0, 23]"
register_command "sensor_info" \
                 "cat /sys/class/misc/port_{parameters}/status/info" \
                 "查看sensor 状态信息" \
                 "sensor" \
                 "参数：[0, 23]"
register_command "sensor_iparam" \
                 "cat /sys/class/misc/port_{parameters}/status/iparam" \
                 "查看sensor iparam信息" \
                 "sensor" \
                 "参数：[0, 23]"
register_command "sensor_fps" \
                 "cat /sys/class/misc/port_{parameters}/status/fps" \
                 "查看sensor fps信息" \
                 "sensor" \
                 "参数：[0, 23]"
register_command "sensor_fps_record" \
                 "cat /sys/class/misc/port_{parameters}/status/fps_record" \
                 "查看sensor fps_record信息" \
                 "sensor" \
                 "参数：[0, 23]"
register_command "sensor_frame" \
                 "cat /sys/class/misc/port_{parameters}/status/frame" \
                 "查看sensor frame信息" \
                 "sensor" \
                 "参数：[0, 23]"

#DES
register_command "deserial_stat" \
                 "cat /sys/class/misc/deserial_{parameters}/status/info" \
                 "查看deserial 状态信息" \
                 "deserial" \
                 "参数：[0, 5]"


#MIPI RX
register_command "mipi0_stat" \
                 "cat /sys/class/vps/mipi_host0/status/cfg" \
                 "查看mipi0 状态信息 " \
                 "mipi"

register_command "mipi1_stat" \
                 "cat /sys/class/vps/mipi_host1/status/cfg" \
                 "查看mipi1 状态信息" \
                 "mipi"

register_command "mipi4_stat" \
                 "cat /sys/class/vps/mipi_host4/status/cfg" \
                 "查看mipi4 状态信息" \
                 "mipi"


#CIM
register_command "cim0_stat" \
                 "cat /sys/devices/platform/soc/37430000.cim/cim_stat" \
                 "查看cim0 状态信息" \
                 "cim"

register_command "cim1_stat" \
                 "cat /sys/devices/platform/soc/37630000.cim/cim_stat" \
                 "查看cim1 状态信息" \
                 "cim"

register_command "cim4_stat" \
                 "cat /sys/devices/platform/soc/37c30000.cim/cim_stat" \
                 "查看cim4 状态信息" \
                 "cim"

register_command "cim_sync_stat" \
                 "cat /sys/devices/platform/soc/37430000.cim/cim_sync" \
                 "查看帧同步状态" \
                 "cim"

register_command "cim_isr_log" \
                 "echo -n 'func cim_handle_interrupt {parameters}p' >/sys/kernel/debug/dynamic_debug/control" \
                 "开启/关闭cim isr中断日志" \
                 "cim" \
                 "参数：[+/-]"


#ISP
register_command "isp0_stat"  \
                 "cat /proc/hb_isp" \
                 "查看ISP0 状态信息" \
                 "isp"
register_command "isp1_stat"  \
                 "cat /proc/hb_isp_hw1" \
                 "查看ISP1 状态信息" \
                 "isp"
register_command "isp0_loading"  \
                 "cat /sys/class/vps/isp0_src/loading" \
                 "查看ISP0 当前工作负载" \
                 "isp"
register_command "isp1_loading"  \
                 "cat /sys/class/vps/isp1_src/loading" \
                 "查看ISP1 当前工作负载" \
                 "isp"
register_command "isp_calib_info"  \
                 "cat /sys/class/misc/ac_isp/param/calib_info" \
                 "查看ISP calib 信息" \
                 "isp"

#ynr
register_command "ynr1_stat"  \
                 "cat /sys/class/vps/ynr1_src/switch2d3d" \
                 "查看YNR1 NR2d\NR3d状态信息" \
                 "ynr"
register_command "ynr_isr_log" \
                 "echo -n 'func hobot_ynr_isr {parameters}p' >/sys/kernel/debug/dynamic_debug/control" \
                 "开启/关闭ynr isr中断日志" \
                 "ynr" \
                 "参数：[+/-]"

#PYM
register_command "pym0_stat"  \
                 "cat /sys/class/vps/pym0_src/pym_stat" \
                 "查看pym0 状态信息" \
                 "pym"
register_command "pym1_stat"  \
                 "cat /sys/class/vps/pym1_src/pym_stat" \
                 "查看pym1 状态信息" \
                 "pym"
register_command "pym4_stat"  \
                 "cat /sys/class/vps/pym4_src/pym_stat" \
                 "查看pym4 状态信息" \
                 "pym"
register_command "pym0_loading"  \
                 "cat /sys/class/vps/pym0_src/loading" \
                 "查看pym0 当前工作负载" \
                 "pym"
register_command "pym1_loading"  \
                 "cat /sys/class/vps/pym1_src/loading" \
                 "查看pym1 当前工作负载" \
                 "pym"
register_command "pym4_loading"  \
                 "cat /sys/class/vps/pym4_src/loading" \
                 "查看pym4 当前工作负载" \
                 "pym"
register_command "pym_frame_work_log" \
                 "echo -n 'func pym_frame_work {parameters}p' >/sys/kernel/debug/dynamic_debug/control" \
                 "开启/关闭pym frame_work日志" \
                 "pym" \
                 "参数：[+/-]"

#stitch
register_command "stitch0_loading"  \
                 "cat /sys/class/vps/stitch0_ich0/loading" \
                 "查看stitch0 当前工作负载" \
                 "stitch"
register_command "stitch_isr_log" \
                 "echo -n 'func sth_handle_interrupt {parameters}p' >/sys/kernel/debug/dynamic_debug/control" \
                 "开启/关闭stitch isr中断日志" \
                 "stitch" \
                 "参数：[+/-]"

#gdc
register_command "gdc0_loading"  \
                 "cat /sys/class/vps/gdc0_src/loading" \
                 "查看gdc0 当前工作负载" \
                 "gdc"
register_command "gdc_isr_log" \
                 "echo -n 'func gdc_handle_interrupt {parameters}p' >/sys/kernel/debug/dynamic_debug/control" \
                 "开启/关闭gdc isr中断日志" \
                 "gdc" \
                 "参数：[+/-]"

#LPWM
register_command "lpwm0_stat"  \
                 "cat /sys/devices/platform/soc/370f0000.lpwm0/lpwm_config_info" \
                 "查看lpwm0 状态信息" \
                 "lpwm"
register_command "lpwm1_stat"  \
                 "cat /sys/devices/platform/soc/370f1000.lpwm1/lpwm_config_info" \
                 "查看lpwm1 状态信息" \
                 "lpwm"
register_command "lpwm2_stat"  \
                 "cat /sys/devices/platform/soc/370f2000.lpwm2/lpwm_config_info" \
                 "查看lpwm2 状态信息" \
                 "lpwm"

register_command "lpwm0_trigger_source"  \
                 "echo {parameters} > /sys/devices/platform/soc/370f0000.lpwm0/trigger_source" \
                 "设置lpwm0 trigger source" \
                 "lpwm" \
                 "参数：[0, 10]"
register_command "lpwm1_trigger_source"  \
                 "echo {parameters} > /sys/devices/platform/soc/370f1000.lpwm1/trigger_source" \
                 "设置lpwm1 trigger source" \
                 "lpwm" \
                 "参数：[0, 10]"
register_command "lpwm2_trigger_source"  \
                 "echo {parameters} > /sys/devices/platform/soc/370f2000.lpwm2/trigger_source" \
                 "设置lpwm2 trigger source" \
                 "lpwm" \
                 "参数：[0, 10]"



#IDU
register_command "idu0_stat"  \
                 "cat /sys/kernel/debug/idu_hw0/config" \
                 "查看idu0 状态信息" \
                 "idu"
register_command "idu1_stat"  \
                 "cat /sys/kernel/debug/idu_hw1/config" \
                 "查看idu1 状态信息" \
                 "idu"

#MIPI TX
register_command "csi0_stat"  \
                 "cat /sys/kernel/debug/mipi_csi_dev0/config" \
                 "查看mipi csi dev0 状态信息" \
                 "mipi"
register_command "csi1_stat"  \
                 "cat /sys/kernel/debug/mipi_csi_dev1/config" \
                 "查看mipi csi dev1 状态信息" \
                 "mipi"
register_command "dsi0_stat"  \
                 "cat /sys/kernel/debug/mipi_dsi_host0/config" \
                 "查看mipi dsi dev0 状态信息" \
                 "mipi"
register_command "dsi1_stat"  \
                 "cat /sys/kernel/debug/mipi_dsi_host1/config" \
                 "查看mipi dsi dev1 状态信息" \
                 "mipi"

#CODEC
register_command "vpu_venc_stat"  \
                 "cat /sys/kernel/debug/vpu/venc" \
                 "查看venc 状态信息" \
                 "codec"
register_command "vpu_vdec_stat"  \
                 "cat /sys/kernel/debug/vpu/vdec" \
                 "查看vdec 状态信息" \
                 "codec"
register_command "jpu_jenc_stat"  \
                 "cat /sys/kernel/debug/jpu/jenc" \
                 "查看jenc 状态信息" \
                 "codec"
register_command "jpu_jdec_stat"  \
                 "cat /sys/kernel/debug/jpu/jdec" \
                 "查看jdec 状态信息" \
                 "codec"

#ION/HBMEM
register_command "ion_cma_stat"  \
                 "cat /sys/kernel/debug/ion/heaps/ion_cma" \
                 "查看ion_cma 分区信息" \
                 "ion"
register_command "ion_cma_reserved_stat"  \
                 "cat /sys/kernel/debug/ion/heaps/cma_reserved" \
                 "查看cma_reserved 分区信息" \
                 "ion"
register_command "ion_carveout_stat"  \
                 "cat /sys/kernel/debug/ion/heaps/carveout" \
                 "查看carveout 分区信息" \
                 "ion"
register_command "ion_all_heap_info_stat"  \
                 "cat /sys/kernel/debug/ion/heaps/all_heap_info" \
                 "查看all_heap_info 分区信息" \
                 "ion"

#globaltime
register_command "globaltime"  \
                 "cat /sys/devices/platform/soc/soc:globaltime/globaltime" \
                 "查看globaltime 信息" \
                 "globaltime"
register_command "phcindex"  \
                 "cat /sys/devices/platform/soc/soc:globaltime/phcindex" \
                 "查看phcindex 信息" \
                 "phcindex"