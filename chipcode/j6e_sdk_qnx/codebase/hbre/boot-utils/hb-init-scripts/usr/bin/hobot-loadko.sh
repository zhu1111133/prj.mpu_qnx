#!/bin/bash
#

load_and_configure_vdsp_modules()
{
	modprobe hobot_vdsp
}

load_lantin_modules()
{
	if [ -e "/dev/lantin_log" ]; then
		modprobe lantin_vptp &
		modprobe lantin_profiling &
	fi
}

# For optimizing boottime, temporarily divide into two. Modifications need to be compatible with J6E and J6P
load_modules_j6e()
{
	modprobe hobot_watchdog
	modprobe i2c-mux
	modprobe i2c-dev
	modprobe regmap-i2c
	modprobe gpio-pca953x
	modprobe dwc3-of-simple &
	modprobe bpu_hw_io_j6 &
	modprobe bpu_stl &
	modprobe hobot_videosys &
	modprobe hobot_vpu &
	modprobe hobot_jpu &
	modprobe hobot_eth_j6 &
	modprobe hobot_mdmac &

	modprobe hobot_vio_common
	modprobe hobot_vio_stl &
	modprobe hobot_camsys &
	modprobe hobot_pym_jplus
	modprobe hobot_pym_stl &
	modprobe hobot_vin_vnode &
	modprobe hobot_cim
	modprobe hobot_cim_stl &
	modprobe hobot_mipiphy &
	modprobe hobot_mipicsi &
	modprobe hobot_mipidbg &
	modprobe hobot_mipidev &
	modprobe hobot_mipistl &
	modprobe hobot_vin_vcon &
	modprobe hobot_sensor &
	modprobe hobot_deserial &
	modprobe hobot_lpwm &
	modprobe hobot_lpwm_stl &
	modprobe hobot_isp &
	modprobe hobot_ynr
	modprobe hobot_ynr_stl &
	modprobe hobot_stitch
	modprobe hobot_stitch_stl &
	modprobe hobot_gdc
	modprobe hobot_gdc_stl &
	modprobe spidev &
	modprobe hobot-spi &
	modprobe mtd &
	grep -q hobotboot.secureboot=1 /proc/cmdline && modprobe hobot_vspi &
	grep -q hobotboot.secureboot=1 /proc/cmdline || modprobe hobot_vspi_debug &
	modprobe ddr_perf_monitor &
	modprobe hobot_ide_wrapper
	modprobe hobot_idu_drm
	modprobe hobot_idu_vnode &
	/usr/bin/hobot-gpu-module-ctl.sh -c 1 &
	load_and_configure_vdsp_modules &
	modprobe security_drv &
	modprobe boardinfo &
	modprobe arm_dsu_pmu &
	modprobe hb_a78_stl &
	modprobe hb_a78_sbist &
	modprobe qga_msgfwd &
	modprobe hb_idu_stl_drv
	modprobe hb_mipi_csi_tx_stl_drv
	modprobe hb_mipi_dsi_stl_drv
	modprobe j6x_suspend_mode &

	soc_name=$(cat /sys/class/boardinfo/soc_name)

	if [ "$soc_name" == "J6P" ]; then
		modprobe hb_pvt &
		modprobe l2dma_stl &
	fi
	load_lantin_modules &
}

# For optimizing boottime, temporarily divide into two. Modifications need to be compatible with J6E and J6P
load_modules_j6p()
{
	modprobe hobot_watchdog
	modprobe i2c-mux &
	modprobe gpio-pca953x
	modprobe dwc3-of-simple &
	modprobe bpu_hw_io_j6 &
	modprobe bpu_stl &
	modprobe hobot_videosys &
	modprobe hobot_vpu &
	modprobe hobot_jpu &
	modprobe hobot_eth_j6 &
	modprobe hobot_mdmac &

	modprobe hobot_vio_common &
	modprobe hobot_vio_stl &
	modprobe hobot_camsys &
	modprobe hobot_pym_jplus
	modprobe hobot_pym_stl &
	modprobe hobot_vin_vnode &
	modprobe hobot_cim &
	modprobe hobot_cim_stl &
	modprobe hobot_mipiphy &
	modprobe hobot_mipicsi &
	modprobe hobot_mipidbg &
	modprobe hobot_mipidev &
	modprobe hobot_mipistl &
	modprobe hobot_vin_vcon &
	modprobe hobot_sensor &
	modprobe hobot_deserial &
	modprobe hobot_lpwm &
	modprobe hobot_lpwm_stl &
	modprobe hobot_isp &
	modprobe hobot_ynr &
	modprobe hobot_ynr_stl &
	modprobe hobot_stitch &
	modprobe hobot_stitch_stl &
	modprobe hobot_gdc &
	modprobe hobot_gdc_stl &
	modprobe spidev &
	modprobe hobot-spi &
	modprobe mtd &
	grep -q hobotboot.secureboot=1 /proc/cmdline && modprobe hobot_vspi &
	grep -q hobotboot.secureboot=1 /proc/cmdline || modprobe hobot_vspi_debug &
	modprobe ddr_perf_monitor &
	modprobe hobot_ide_wrapper &
	modprobe hobot_idu_drm &
	modprobe hobot_idu_vnode &
	/usr/bin/hobot-gpu-module-ctl.sh -c 1 &
	load_and_configure_vdsp_modules &
	modprobe security_drv &
	modprobe boardinfo &
	modprobe arm_dsu_pmu &
	modprobe hb_a78_stl &
	modprobe hb_a78_sbist &
	modprobe qga_msgfwd &
	modprobe hb_idu_stl_drv &
	modprobe hb_mipi_csi_tx_stl_drv &
	modprobe j6x_suspend_mode &

	soc_name=$(cat /sys/class/boardinfo/soc_name)

	if [ "$soc_name" == "J6P" ]; then
		modprobe hb_pvt &
		modprobe l2dma_stl &
	fi

	if [ "$soc_name" == "J6E" ] || [ "$soc_name" == "J6M" ]; then
		modprobe hb_mipi_dsi_stl_drv &
	fi

	load_lantin_modules &
}

# config in release version
grep release /etc/version -wq && {
	echo 1 > /proc/sys/kernel/dmesg_restrict &
	echo 2 > /proc/sys/kernel/unprivileged_bpf_disabled &
	echo 2 > /proc/sys/net/core/bpf_jit_harden &
	echo 2 > /proc/sys/kernel/randomize_va_space &
	wait
}

echo "load_ko_begin"
soc_name=$(cat /sys/class/boardinfo/soc_name)
if [ "${soc_name}" == "J6P" ]; then
	load_modules_j6p
else
	load_modules_j6e
fi
wait
echo "load_ko_end"

# Triggle all cpu backtrace on hung-task detection
echo 1 > /proc/sys/kernel/hung_task_all_cpu_backtrace &
# Triggle all cpu backtrace on softlockup detection
echo 1 > /proc/sys/kernel/softlockup_all_cpu_backtrace &
# Triggle all cpu backtrace on Oops
echo 1 > /proc/sys/kernel/oops_all_cpu_backtrace &
# Triggle panic on RCU stall
echo 1 > /proc/sys/kernel/panic_on_rcu_stall &
wait
