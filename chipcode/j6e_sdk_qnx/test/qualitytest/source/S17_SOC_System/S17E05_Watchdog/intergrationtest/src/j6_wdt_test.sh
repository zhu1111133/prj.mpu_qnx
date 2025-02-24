#!/bin/sh
cmd=$1
set -e

if ! lsmod | grep -q hobot_watchdog; then
    modprobe hobot_watchdog
fi

case $cmd in
    "init_wdt")
        ls /dev/watchdog*;
        ls /sys/devices/platform/soc/*wdt;
        ;;

    "window_wdt_ok")
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -o 34 -m 1290 -p 1500 -x 3 -e;
        ;;

    "window_wdt_early")
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -o 34 -m 1290 -p 1200 -x 3 -e;
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -o 34 -m 1290 -p 3000 -x 3 -e;
        ;;

    "window_wdt_late")
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -o 34 -m 1290 -p 3000 -x 3 -e;
        ;;

    "test_mode")
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 4 -o 0 -m 1290 -p 1200 -x 3 -e;
        FIRST_IRQ_COUNT=`cat /proc/driver/watchdog/watchdog4/stat | grep 'internal irq' | awk -F ':' '{print $2}'`;
        echo "NINT mode irq counters before enable: $FIRST_IRQ_COUNT";
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 4 -o 2 -m 1290 -p 2000 -x 3 -e;
        SECOND_IRQ_COUNT=`cat /proc/driver/watchdog/watchdog4/stat | grep 'internal irq' | awk -F ':' '{print $2}'`;
        echo "NINT mode irq counters after enable: $SECOND_IRQ_COUNT";
        if [ $FIRST_IRQ_COUNT -ne $SECOND_IRQ_COUNT ]; then
            echo "Failed"
            exit 1
        fi
        FIRST_IRQ_COUNT=`cat /proc/driver/watchdog/watchdog4/stat | grep 'internal irq' | awk -F ':' '{print $2}'`;
        echo "INT mode irq counters before enable: $FIRST_IRQ_COUNT";
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 4 -o 34 -m 1290 -p 2000 -x 3 -e;
        SECOND_IRQ_COUNT=`cat /proc/driver/watchdog/watchdog4/stat | grep 'internal irq' | awk -F ':' '{print $2}'`;
        echo "INT mode irq counters after enable: $SECOND_IRQ_COUNT";
        DELTA=$((SECOND_IRQ_COUNT -  FIRST_IRQ_COUNT));
        echo "irq counter increased: $DELTA";
        if [ "$DELTA" -eq "3" ]; then
            echo "Success"
            exit 0
        else
            echo "Failed"
            exit 1
        fi
        ;;

    "ftti")
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 5 -o 0 -m 40 -p 20 -x 3 -e;
        cat /sys/devices/platform/soc/308f0000.wdt/timeout | grep 40
        ;;

    "irq_monitor")
        insmod /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/lock_irq_test.ko timer_expire=100000
        ;;

    "kthread_monitor")
        insmod /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/lock_kthread_test.ko timer_expire=100000 loop=1
        ;;

    "secure_wdt")
        insmod /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/bl31_entry_check.ko timer_expire=100000
        ;;

    "start_and_stop")
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -o 0 -m 1290 -e -s;
        FIRST_TIMELEFT=`cat /sys/devices/platform/soc/30130000.wdt/timeleft`;
        echo "timeleft before stop: $FIRST_TIMELEFT"
        usleep 50;
        SECOND_TIMELEFT=`cat /sys/devices/platform/soc/30130000.wdt/timeleft`;
        echo "timeleft after stop $SECOND_TIMELEFT"
        if [ $FIRST_TIMELEFT -ne $SECOND_TIMELEFT ]; then echo "Failed"; fi;
        FIRST_TIMELEFT=$SECOND_TIMELEFT;
        echo "timeleft before delay: $FIRST_TIMELEFT"
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -c;
        sleep 1;
        SECOND_TIMELEFT=`cat /sys/devices/platform/soc/30130000.wdt/timeleft`;
        echo "timeleft after delay: $SECOND_TIMELEFT"
        if [ $FIRST_TIMELEFT -gt $SECOND_TIMELEFT ]; then echo "Success"; else echo "Failed"; fi;
		/app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -k;
        ;;

    "pause_and_proceed")
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -o 0 -m 1290 -e -q;
        FIRST_TIMELEFT=`cat /sys/devices/platform/soc/30130000.wdt/timeleft`;
        echo "timeleft before pause: $FIRST_TIMELEFT"
        usleep 50;
        SECOND_TIMELEFT=`cat /sys/devices/platform/soc/30130000.wdt/timeleft`;
        echo "timeleft after pause $SECOND_TIMELEFT"
        if [ $FIRST_TIMELEFT -ne $SECOND_TIMELEFT ]; then echo "Failed"; fi;
        FIRST_TIMELEFT=$SECOND_TIMELEFT;
        echo "timeleft before delay: $FIRST_TIMELEFT"
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -c;
        sleep 1;
        SECOND_TIMELEFT=`cat /sys/devices/platform/soc/30130000.wdt/timeleft`;
        echo "timeleft after delay: $SECOND_TIMELEFT"
        if [ $FIRST_TIMELEFT -gt $SECOND_TIMELEFT ]; then echo "Success"; else echo "Failed"; fi;
        /app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -k -q;
        ;;

    "ioctl")
       	/app/testcase/S17_SOC_System/S17E05_Watchdog/bin/watchdog-test -n 3 -o 0 -m 1290 -p 1200 -x 5 -e -s -c -q -g -l -f -u > ~/wdt_temp.log;
        grep -nr "/dev/watchdog3 get status: 0x"  ~/wdt_temp.log;
        grep -nr "/dev/watchdog3 timeout set to" ~/wdt_temp.log;
        grep -nr "/dev/watchdog3 timeleft" ~/wdt_temp.log;
        grep -nr "mode set to 0." ~/wdt_temp.log;
        grep -nr "get mode: 0." ~/wdt_temp.log;
        grep -nr "/dev/watchdog3 proceed success." ~/wdt_temp.log;
        grep -nr "/dev/watchdog3 paused success." ~/wdt_temp.log;
        grep -nr "/dev/watchdog3 start success." ~/wdt_temp.log;
        grep -nr "/dev/watchdog3 stop success." ~/wdt_temp.log;
        grep -nr "restart success." ~/wdt_temp.log;
        cat /sys/devices/platform/soc/30130000.wdt/timeout | grep 1290;
        cat /sys/devices/platform/soc/30130000.wdt/mode | grep "HW_RESET";
        rm ~/wdt_temp.log;
        ;;

    "sysfs")
        cat /sys/devices/platform/soc/*wdt/timeout
        cat /sys/devices/platform/soc/*wdt/timeleft
        cat /sys/devices/platform/soc/*wdt/usage
        cat /sys/devices/platform/soc/*wdt/status
        ;;

    "clk_cmp")
        WDG_CLK=`cat /sys/devices/platform/soc/30110000.wdt/clk_rate`;
        echo "watchdog clk rate: $WDG_CLK"
        CPU_CLK=`cat /sys/devices/system/cpu/cpufreq/policy0/scaling_cur_freq`;
        echo "cpu clk rate: $WDG_CLK"
        if [ "$WDG_CLK" -eq "$CPU_CLK" ]; then
            exit 1
        else
            exit 0
        fi
        ;;

    *)
        echo "Unknown command: $cmd"
        exit 1
        ;;
esac
