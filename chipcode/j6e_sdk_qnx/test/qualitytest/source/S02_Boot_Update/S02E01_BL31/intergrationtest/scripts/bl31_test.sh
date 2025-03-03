#!/bin/bash

if [ ! -f "/sys/kernel/bl31/bl31_test" ]; then
    insmod /app/testcase/S02_Boot_Update/S02E01_BL31/bin/bl31_test.ko
fi

if [[ ! -f "/proc/sdei-backtrace-api-test" && -f /app/testcase/S02_Boot_Update/S02E01_BL31/bin/sdei_test.ko ]]; then
    insmod /app/testcase/S02_Boot_Update/S02E01_BL31/bin/sdei_test.ko
fi

testcase=$1

function err_return () {
    ret=$?

    echo "$testcase failed! ret $ret"
    exit 1
}

set -e

case $testcase in
    "bl31_initialize_test")
        cat /sys/kernel/bl31/bl31_test
        ;;
    "bl31_ipi_test")
        sleep 5
        echo bl31_ipi_test > /sys/kernel/bl31/bl31_test
        sleep 5
        ;;
    "bl31_firewall_lock_test")
        echo bl31_firewall_lock_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_psci_cpu_on_off_test")
        echo 0 > /sys/devices/system/cpu/cpu1/online
        sleep 1
        echo 1 > /sys/devices/system/cpu/cpu1/online
        echo bl31_psci_cpu_on_off_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_psci_cpu_idle_test")
        echo bl31_psci_cpu_idle_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_coldboot_time_limit_test")
        echo bl31_boot_time_limit_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_warmboot_time_limit_test")
        systemctl suspend
        sleep 15
        echo bl31_boot_time_limit_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_mmu_switch_test")
        echo bl31_mmu_switch_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_mmu_cache_test")
        echo bl31_mmu_cache_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_backtrace_test")
        echo bl31_backtrace_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_mmu_stackoverflow_test")
        echo bl31_mmu_stackoverflow_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_scmi_extension_pro_test")
        cat /sys/kernel/debug/reboot_reason/reboot_reason
        ;;
    "bl31_scmi_clock_test")
        echo bl31_scmi_clock_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_firewall_read_back_test")
        echo bl31_firewall_read_back_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_ramdump_test")
        insmod /app/testcase/S02_Boot_Update/S02E01_BL31/bin/ramdump_helper.ko
        /app/testcase/S02_Boot_Update/S02E01_BL31/bin/ramdump_test
        ;;
    "bl31_sdei_backtrace_test")
        cat /proc/sdei-backtrace-api-test
        ;;
    "bl31_firewall_setup_test")
        devmem 0xa0100000 32 | grep -E '0x12345678|0xdeadbeef'
        devmem 0x301403b0 32
        devmem 0x301403b0 32 0x3
        devmem 0x301403b0 32
        devmem 0x30100000
        ;;
    "bl31_firewall_id_remap_test")
        devmem 0x37010000 32
        devmem 0x37081E8C 32 0xf3f2f1f0
        devmem 0x37081E90 32 0x0000f5f4
        devmem 0x37080070 32 0x0000003F
        devmem 0x37010000 32
        ;;
    "bl31_uart_test")
        grep -q "BL31" /proc/bl31_debug/log
        ;;
    "bl31_scmi_power_domain_test")
        cpu_core=$(grep -c processor /proc/cpuinfo)
        if [ "$cpu_core" -lt 2 ]; then
            echo "$testcase failed, current core num is $cpu_core"
            exit 1
        fi
        ;;
    "bl31_scmi_shutdown_test")
        reboot -p
        ;;
    "bl31_scmi_reset_test")
        reboot
        ;;
    "bl31_scmi_timeout_test")
        echo bl31_scmi_timeout_test > /sys/kernel/bl31/bl31_test
        ;;
    "bl31_boot_optee_test")
        if ! ls -l /dev | grep tee; then
            echo "$testcase failed, no /dev/tee* device"
            exit 1
        fi
        ;;
    *)
        echo "Unknown testcase"
        exit 1
        ;;
esac

if [ $? != 0 ]; then
    err_return
fi

echo "$testcase pass"
exit 0
