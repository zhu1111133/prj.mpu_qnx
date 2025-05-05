#!/bin/bash

camera_type=-1 # 0: horizon, 1: jetour, 2: zeekr, 3: dongfeng
board_mode=0 # 0: 7v output to tx0 and 4v output to tx1, 1: 11v output to tx0, 2: 11v output to tx1
board_type=-1 # 0: horizon, 1: jetour, 2: zeekr, 3: dongfeng
os_name=$(uname -s)
start_flag=false
kill_flag=false

show_help() {
    echo "usage: $1 [OPTION]"
    echo -e "\t-t <board type>:"
    echo -e "\t\t1: Jetour board(default)"
    echo -e "\t\t2: Zeekr board"
    echo -e "\t\t3: Dongfeng board"
    echo -e "\t\t0: Horizon board"
    echo -e "\t-c <camera type>:"
    echo -e "\t\t1: Jetour camera(default)"
    echo -e "\t\t2: Zeekr camera"
    echo -e "\t\t3: Dongfeng camera"
    echo -e "\t\t0: Horizon camera"
    echo -e "\t-b <board mode>:"
    echo -e "\t\t0: 7v output to tx0 and 4v output to tx1(default)"
    echo -e "\t\t1: 11v output to tx0"
    echo -e "\t\t2: 11v output to tx1"
    echo -e "\t-s\tstart camera_test"
    echo -e "\t-k\tstop camera_test"
    echo -e "\t-h\tshow this message and exit"
}

enable_camera_link_linux() {

    if(($board_type == 3)); then
        echo "enable display link"
        echo 1 > /sys/kernel/debug/csi_panel0/enable_link
        echo "enable bypass link"
        i2ctransfer -y -f 4 w3@0x42 0x0 0x10 0x00
        i2ctransfer -y -f 4 w3@0x40 0x0 0x10 0x00
    else
        #enable TX0 link
        /var/busybox/i2ctransfer -f -y 3 w3@0x42 0x00 0x10 0x00
        #enable TX1 link
        /var/busybox/i2ctransfer -f -y 3 w3@0x40 0x00 0x10 0x00
        #MAX96793 enable link
        /var/busybox/i2ctransfer -f -y 4 w3@0x42 0x00 0x10 0x00
    fi
}

disable_camera_link_linux() {
    if(($board_type == 3)); then
        echo "disable display link"
        echo 0 > /sys/kernel/debug/csi_panel0/enable_link
        echo "disable bypass link"
        i2ctransfer -y -f 4 w3@0x42 0x0 0x10 0x40
        i2ctransfer -y -f 4 w3@0x40 0x0 0x10 0x40
    else
        #disable TX0 link
        /var/busybox/i2ctransfer -f -y 3 w3@0x42 0x00 0x10 0x40
        #disable TX1 link
        /var/busybox/i2ctransfer -f -y 3 w3@0x40 0x00 0x10 0x40
        #MAX96793 disable link
        /var/busybox/i2ctransfer -f -y 4 w3@0x42 0x00 0x10 0x40
    fi
}

enable_camera_link_qnx() {
    #enable TX0 link
    /system/bin/i2ctransfer -f -y 3 w3@0x42 0x00 0x10 0x00
    #enable TX1 link
    /system/bin/i2ctransfer -f -y 3 w3@0x40 0x00 0x10 0x00
    #MAX96793 enable link
    /system/bin/i2ctransfer -f -y 4 w3@0x42 0x00 0x10 0x00
}

disable_camera_link_qnx() {
    #disable TX0 link
    /system/bin/i2ctransfer -f -y 3 w3@0x42 0x00 0x10 0x40
    #disable TX1 link
    /system/bin/i2ctransfer -f -y 3 w3@0x40 0x00 0x10 0x40
    #MAX96793 disable link
    /system/bin/i2ctransfer -f -y 4 w3@0x42 0x00 0x10 0x40
}


start_camera_test_linux() {
    mount -o rw,remount /usr/hobot

    # setup server env
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/usr/hobot/lib/weston:/usr/hobot/lib:/usr/hobot/lib/sensor
    mkdir -p /run/user/0
    mkdir -p /usr/share/X11/xkb
    export XDG_RUNTIME_DIR=/run/user/0
    export LIBSEATD_BACKEND=seatd

    /usr/bin/seatd &

    config_patch=/opt/app/camera/bin/cfg

    if(($board_type == 0)); then
        # horizon board
        config_patch=/opt/app/camera/bin/cfg/horizon
    elif(($board_type == 1)); then
        # jetour board
        config_patch=/opt/app/camera/bin/cfg/jtour
    elif(($board_type == 2)); then
        # zeekr board
        config_patch=/opt/app/camera/bin/cfg/zeekr
    elif(($board_type == 3)); then
        # dongfeng board
        config_patch=/opt/app/camera/bin/cfg/dongfeng
    fi

    if [ $board_mode -eq 0 ]; then
        # platform borad output into two 96717
        /usr/hobot/bin/weston --backend=drm -c $config_patch/weston_hdmi01.ini --continue-without-input &
    elif [ $board_mode -eq 1 ]; then
        # jetour borad only output into first 96717
        /usr/hobot/bin/weston --backend=drm -c $config_patch/weston_hdmi0.ini --continue-without-input &
    elif [ $board_mode -eq 2 ]; then
        # jetour borad only output into second 96717
        /usr/hobot/bin/weston --backend=drm -c $config_patch/weston_hdmi1.ini --continue-without-input &
    fi

    # setup client env
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/usr/lib/
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/app/diag/etc/ecu-cfg_mdiag
    export PROCESSIDENTIFIER=Proc_Exe_CameraTest
    export MALLOC_LOCK_RETRY=0
    export DLT_PIPE_DIR=/data/
    export EXECUTABLE_VERSION=1.0.0-0
    export WAYLAND_DISPLAY=/run/user/0/wayland-1

    # close uart log for bypass sync issue
    /usr/bin/dmesg -n 1

    if(($board_type == 3)); then
        /opt/app/camera/bin/Exe_CameraTest --win_width=1920 --win_height=1080 --winsys_type=4 --board_type=$board_type --camera_type=$camera_type --board_mode=$board_mode --camera_list="(10,9,8,7,6,5,4,3,2,1,0)" &
    else
        /opt/app/camera/bin/Exe_CameraTest --win_width=2560 --win_height=1310 --winsys_type=4 --board_type=$board_type --camera_type=$camera_type --board_mode=$board_mode --camera_list="(10,9,8,7,6,5,4,3,2,1,0)" &
    fi
}

kill_camera_test_linux() {
    pkill weston
    echo "kill weston"
    pkill seatd
    echo "kill seatd"
    pkill Exe_CameraTest
    echo "kill Exe_CameraTest"
}

setup_screen_env(){
    screen -c /system/usr/lib/graphics/j6e/graphics.conf
}

start_camera_test_qnx() {
   
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/usr/hobot/lib/weston:/usr/hobot/lib:/usr/hobot/lib/sensor
    

    # setup client env
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/usr/lib/
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/app/diag/etc/ecu-cfg_mdiag
    export PROCESSIDENTIFIER=Proc_Exe_CameraTest
    export MALLOC_LOCK_RETRY=0
    export DLT_PIPE_DIR=/data/
    export EXECUTABLE_VERSION=1.0.0-0
    export WAYLAND_DISPLAY=/run/user/0/wayland-1
    setup_screen_env

    # /opt/app/camera/bin/Exe_CameraTest --win_width=2560 --win_height=1310 --winsys_type=4 --camera_type=1 --board_mode=0 --camera_list="(10,9,8,7,6,5,4,3,2,1,0)" &
    /opt/app/camera/bin/Exe_CameraTest --win_width=2560 --win_height=1310 --winsys_type=4 --board_type=$board_type --camera_type=$camera_type --board_mode=$board_mode --camera_list="(3,4,5,6,7,8,9,10,0,1,2)" &
}

kill_camera_test_qnx() {
    slay Exe_CameraTest
    echo "kill Exe_CameraTest"
}

setup_option() {
    if [ $board_type -eq -1 ] && [ $camera_type -eq -1 ]; then
        board_type=1
        camera_type=1
    elif [ $board_type -eq -1 ]; then
        board_type=$camera_type
    elif [ $camera_type -eq -1 ]; then
        camera_type=$board_type
    fi

    echo "board type: $board_type"
    echo "camera type: $camera_type"
    echo "board mode: $board_mode"
}

run_cmd() {
    case $os_name in
    "Linux")
        if [ "$kill_flag" = "true" ]; then
            kill_camera_test_linux
            disable_camera_link_linux
        fi

        if [ "$start_flag" = "true" ]; then
            enable_camera_link_linux
            start_camera_test_linux
        fi
        ;;
    "QNX")
        if [ "$kill_flag" = "true" ]; then
            kill_camera_test_qnx
            disable_camera_link_qnx
        fi

        if [ "$start_flag" = "true" ]; then
            enable_camera_link_qnx
            start_camera_test_qnx
        fi
        ;;
    *)
        cho "Unsupported OS: $os_name"
        ;;
    esac
    
}

# parse arguments
while getopts "t:c:b:skh" opt; do
    case $opt in
    t)
        board_type=$OPTARG
        ;;
    c)
        camera_type=$OPTARG
        ;;
    b)
        board_mode=$OPTARG
        ;;
    h)
        show_help $0
        exit 1
        ;;
    s)
        start_flag=true;
        ;;
    k)
        kill_flag=true;
        ;;
    ?)
        echo "Invalid option: -$OPTARG index:$OPTIND"
        show_help $0
        exit 1
        ;;
    esac
done

setup_option
run_cmd