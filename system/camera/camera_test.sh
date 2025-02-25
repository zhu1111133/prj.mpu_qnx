#!/bin/bash

camera_type=1 # 0: horizon, 1: jetour
board_type=0 # 0: platform, 1: jetour first 96717, 2: jetour second 96717

show_help() {
    echo "usage: $1 [OPTION]"
    echo "\t-c\tcamera type:"
    echo "\t\t1: Jetour camera(default)"
    echo "\t\t0: Horizon"
    echo "\t-s\tstart camera_test"
    echo "\t-k\tstop camera_test"
    echo "\t-h\tshow this message and exit"
}

enable_camera_link() {
    #enable TX0 link
    /var/busybox/i2ctransfer -f -y 3 w3@0x42 0x00 0x10 0x00
    #enable TX1 link
    /var/busybox/i2ctransfer -f -y 3 w3@0x40 0x00 0x10 0x00
    #MAX96793 enable link
    /var/busybox/i2ctransfer -f -y 4 w3@0x42 0x00 0x10 0x00
}

disable_camera_link() {
    #disable TX0 link
    /var/busybox/i2ctransfer -f -y 3 w3@0x42 0x00 0x10 0x40
    #disable TX1 link
    /var/busybox/i2ctransfer -f -y 3 w3@0x40 0x00 0x10 0x40
    #MAX96793 disable link
    /var/busybox/i2ctransfer -f -y 4 w3@0x42 0x00 0x10 0x40
}

start_camera_test() {
    mount -o rw,remount /usr/hobot

    # setup server env
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/usr/hobot/lib/weston:/usr/hobot/lib:/usr/hobot/lib/sensor
    mkdir -p /run/user/0
    mkdir -p /usr/share/X11/xkb
    export XDG_RUNTIME_DIR=/run/user/0
    export LIBSEATD_BACKEND=seatd

    /usr/bin/seatd &

    if [ $board_type -eq 0 ]; then
        # platform borad output into two 96717
        /usr/hobot/bin/weston --backend=drm -c /opt/app/camera/bin/cfg/weston_hdmi01.ini --continue-without-input &
    elif [ $board_type -eq 1 ]; then
        # jetour borad only output into first 96717
        /usr/hobot/bin/weston --backend=drm -c /opt/app/camera/bin/cfg/weston_hdmi0.ini --continue-without-input &
    elif [ $board_type -eq 2 ]; then
        # jetour borad only output into second 96717
        /usr/hobot/bin/weston --backend=drm -c /opt/app/camera/bin/cfg/weston_hdmi1.ini --continue-without-input &
    fi

    # setup client env
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/usr/lib/
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/app/diag/etc/ecu-cfg_mdiag
    export PROCESSIDENTIFIER=Proc_Exe_CameraTest
    export MALLOC_LOCK_RETRY=0
    export DLT_PIPE_DIR=/data/
    export EXECUTABLE_VERSION=1.0.0-0
    export WAYLAND_DISPLAY=/run/user/0/wayland-1
    /usr/bin/dmesg -n 1
    /opt/app/camera/bin/Exe_CameraTest --win_width=2560 --win_height=1310 --winsys_type=4 --camera_type=$camera_type --board_type=$board_type --camera_list="(10,9,8,7,6,5,4,3,2,1,0)" &
}

kill_camera_test() {
    pkill weston
    echo "kill weston"
    pkill seatd
    echo "kill seatd"
    pkill Exe_CameraTest
    echo "kill Exe_CameraTest"
}


# parse arguments
while getopts "c:b:skh" opt; do
    case $opt in
    c)
        echo "camera type: $OPTARG"
        camera_type=$OPTARG
        ;;
    b)
        echo "board type: $OPTARG"
        board_type=$OPTARG
        ;;
    h)
        show_help $0
        exit 1
        ;;
    s)
        enable_camera_link
        start_camera_test
        exit 1
        ;;
    k)
        kill_camera_test
        disable_camera_link
        exit 1
        ;;
    ?)
        echo "Invalid option: -$OPTARG index:$OPTIND"
        show_help $0
        exit 1
        ;;
    esac
done