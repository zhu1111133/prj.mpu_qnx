#!/bin/bash

############################################### PARAMS Check ##################################################################
# p_test_flag:
#      0 --- Start with fault and cycle the fault recovery test
#      1 --- Start normally and cycle the fault recovery test
p_test_flag=0
# testcase run time n s
p_run_time=20
# power off when fault boot
p_power_off_fault=1
# testcase used pipeline num
p_pipeline_num=11
# testcase used rx index
p_case_index=1
# loop recov testcase power off num
p_loop_power_off_num=1
# fault in rx0 rx1 rx4
p_multi_rx_recov_flag=0

# Parse command line arguments and update parameter values
function func_parse_params() {
	for i in "$@"
	do
		case $i in
			-t=*|--test_flag=*)
			p_test_flag="${i#*=}"
			shift
			;;
			-r=*|--run_time=*)
			p_run_time="${i#*=}"
			shift
			;;
			-f=*|--power_off_fault=*)
			p_power_off_fault="${i#*=}"
			shift
			;;
			-p=*|--pipeline_num=*)
			p_pipeline_num="${i#*=}"
			shift
			;;
			-i=*|--case_index=*)
			p_case_index="${i#*=}"
			shift
			;;
			-l=*|--loop_power_off_num=*)
			p_loop_power_off_num="${i#*=}"
			shift
			;;
            -m=*|--multi_rx_recov_flag=*)
            p_multi_rx_recov_flag="${i#*=}"
            shift
            ;;
			*)
			echo "Illegal input parameter: $i"
			exit 1
			;;
		esac
	done
}

func_parse_params "$@"

echo "p_test_flag $p_test_flag"
echo "p_run_time $p_run_time"
echo "p_power_off_fault $p_power_off_fault"
echo "p_pipeline_num $p_pipeline_num"
echo "p_case_index $p_case_index"
echo "p_loop_power_off_num $p_loop_power_off_num"
echo "p_multi_rx_recov_flag $p_multi_rx_recov_flag"

if [ "$p_test_flag" -ne 0 ] && [ "$p_test_flag" -ne 1 ]; then
    echo "p_test_flag param error, please check -t=n n=0 or n=1 "
    exit 1
fi

if [ "$p_power_off_fault" -gt 4 ]; then
    echo "p_power_off_fault param error, please check -f=n  0 < n < 5 "
    exit 1
fi

if [ "$p_run_time" -lt 20 ]; then
    echo "p_run_time param error, please check -r=n n>=20 "
    exit 1
fi

if [ "$p_case_index" -ne 0 ] && [ "$p_case_index" -ne 1 ]; then
    echo "p_case_index param error, please check -i=n n=0 or n=1 "
    exit 1
fi

if [ "$p_loop_power_off_num" -gt 4 ]; then
    echo "p_loop_power_off_num param error, please check -l=n  0 < n < 5 "
    exit 1
fi

board_name=$(cat /sys/class/boardinfo/board_name)
board_name=${board_name/J6E/J6M}
if [[ $board_name == J6M_EVM_V1.0 ]]; then
    rx0_i2c_bus=0
    rx1_i2c_bus=1
    rx4_i2c_bus=2
# matrix testcase
elif [[ $board_name == J6M_Matrix_V1.1 ]]; then
    rx0_i2c_bus=0
    rx1_i2c_bus=2
    rx4_i2c_bus=3
else
    echo "[$(func_get_timestamp)]: Unknown board name in testcase option"
    exit 1
fi


############################################################ Testcase Change ##################################################################
test_fps=30
bin_name="hbn_camera_test"
#11v case test cmd
cmd_11v_rx014_matrix_senyun_0="/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh matrix 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_RECOV r$p_run_time e T4000"
cmd_11v_rx014_matrix_hk_0="/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh matrix 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_RECOV 2 r$p_run_time e T4000"
cmd_11v_rx014_evm_senyun_0="/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_RECOV r$p_run_time e T4000"
cmd_11v_rx014_evm_hk_0="/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_RECOV 2 r$p_run_time e T4000"

#11v max96722
cmd_11v_rx014_max96722_evm_hk_1="/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_CPHY_4xISX031_RX4_DPHY_SYNC_RECOV_MAX96722 r$p_run_time e T4000"


#4v RX1 case test cmd (RX1 4 × ovx3c)
cmd_4v_rx1_matrix_hk_0="/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 4v_raw_cim1_ddr_1080p_ovx3c_sync_recov r$p_run_time e T4000"
cmd_4v_rx1_evm_hk_0="/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 4v_raw_cim1_ddr_1080p_ovx3c_sync_recov r$p_run_time e T4000"

#4v RX4 case test cmd (RX4 4 × isx031)
cmd_4v_rx4_matrix_hk_1="/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh matrix 4V_4xISX031_RX4_HK r$p_run_time e T4000"
cmd_4v_rx4_evm_hk_1="/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 4V_4xISX031_RX4_HK r$p_run_time e T4000"

############################################################ J6E params ##################################################################
test_fps=30
rx_array=(0 1 4)
rx_info_array_matrix=(
    "rx0 0 0x28"
    "rx1 2 0x28"
    "rx2 "
    "rx3 "
    "rx4 3 0x28"
)
rx_info_array_evm=(
    "rx0 0 0x28"
    "rx1 1 0x28"
    "rx2 "
    "rx3 "
    "rx4 2 0x28"
)

poc_combination_type=(
    0x1e 0x1d 0x1b 0x17               # Disconnect route 1
    0x1c 0x1a 0x16 0x19 0x15 0x13     # Disconnect route 2
    0x18 0x14 0x12 0x11               # Disconnect route 3
    0x10                              # Disconnect route 3
)

evm_rx4_gpio=(431 432)
matrixv1p1_rx4_gpio=(427 428)

poc_power_off_one_channel=(0x1e 0x1d 0x1b 0x17)             # Disconnect route 1

poc_power_off_two_channel=(0x1c 0x1a 0x16 0x19 0x15 0x13)   # Disconnect route 2

poc_power_off_three_channel=(0x18 0x14 0x12 0x11)            # Disconnect route 3

poc_power_off_four_channel=(0x10)                            # Disconnect route 3

sensor_senyun_addr=40
sensor_hk_addr=42

############################################################ function ##################################################################
function func_get_timestamp() {
    cat /proc/uptime | awk '{print $1}'
}

function func_exit_kill_testcase() {
    pids=$(ps -a | grep $bin_name | grep -v grep | awk '{print $1}')

    if [ -n "$pids" ]; then
        kill $pids
        echo "[$(func_get_timestamp)]kill $bin_name pid: $pids"
    fi
}

function func_get_random_rx_i2c_num() {

    local board_name_s=$(cat /sys/class/boardinfo/board_name)
    board_name_s=${board_name_s/J6E/J6M}
    local index
    local rx_info
    local name
    local i2c_num
    local addr

    #11v testcase
    if [ "$p_pipeline_num" -eq 11 ]; then
        index=$((RANDOM % ${#rx_array[@]}))
    #4v testcase
    elif [ "$p_pipeline_num" -eq 4 ]; then
        #4v testcase0
        if [ "$p_case_index" -eq 0 ]; then
            index=1
        #4v testcase1
        elif [ "$p_case_index" -eq 1 ]; then
            index=2
        else
            echo "p_case_index is not support, param p_case_index error, please check -i"
            exit 1
        fi
    else
        echo "p_pipeline_num is not support  param p_pipeline_num error, please check -p"
        exit 1
    fi

    if [[ $board_name_s == J6M_Matrix_V1.1 ]]; then
        rx_info=${rx_info_array_matrix[rx_array[index]]}
    elif [[ $board_name_s == J6M_EVM_V1.0 ]]; then
        rx_info=${rx_info_array_evm[rx_array[index]]}
    else
        echo "[$(func_get_timestamp)] Fail: Unknown board name in func_get_random_rx_i2c_num"
        exit 1
    fi
    read -r name i2c_num addr <<< "$rx_info"
    echo "$i2c_num"
}

function func_get_random_poc_val() {
    local power_off_ch_num=$1
    local idx
    local val

    if [ "$power_off_ch_num" -eq 1 ]; then
        idx=$((RANDOM % ${#poc_power_off_one_channel[@]}))
        val=${poc_power_off_one_channel[idx]}
    elif [ "$power_off_ch_num" -eq 2 ]; then
        idx=$((RANDOM % ${#poc_power_off_two_channel[@]}))
        val=${poc_power_off_two_channel[idx]}
    elif [ "$power_off_ch_num" -eq 3 ]; then
        idx=$((RANDOM % ${#poc_power_off_three_channel[@]}))
        val=${poc_power_off_three_channel[idx]}
    elif [ "$power_off_ch_num" -eq 4 ]; then
        val=${poc_power_off_four_channel[0]}
    else
        idx=$((RANDOM % ${#poc_combination_type[@]}))
        val=${poc_combination_type[idx]}
    fi

    echo "$val"
}

function func_set_poc_en() {
    local i2c_num=$1
    local poc_val=$2
    local regval

    i2ctransfer -y -f $i2c_num w2@0x28 0x01 $poc_val
    regval=$(i2cget -y $i2c_num 0x28 0x01)
    if [[ $regval -ne $poc_val ]];then
        echo "[$(func_get_timestamp)] Fail: regval:$regval poc_val$poc_val in func_set_poc_en"
        exit 1
    else
        echo "[$(func_get_timestamp)] **command: i2ctransfer -y -f $i2c_num w2@0x28 0x01 $poc_val success**"
    fi
}

function func_i2c_write_real() {
    i2c_write_val1=$1
    i2c_write_val2=$2

    low4_val1=$(( i2c_write_val1 & 0x0F ))  # val1 low 4bit 1000
    low4_val2=$(( i2c_write_val2 & 0x0F ))  # val2 low 4bit 0100

    for i in {0..3}; do
        if (( ((low4_val1 >> i) & 1) == 1 && ((low4_val2 >> i) & 1) == 0 )); then
            return 0
        fi
    done
    return 1
}

function func_set_poc_en_continuous() {
    local i2c_num=$1
    local poc_val=$2
    local sleep_time=$3
    local val_old
    local set_val
    local xor_val
    local i2c_write_flag

    val_old=$(i2cget -y $i2c_num 0x28 0x01)
    # echo "[$(func_get_timestamp)] val_old: $val_old  poc_val: $poc_val "
    func_i2c_write_real $val_old $poc_val
    i2c_write_flag=$?
    if [ "$i2c_write_flag" -eq 0 ]; then
        xor_val=$(($val_old ^ 0x1f))
        set_val=$(($poc_val & ~$xor_val))
        i2ctransfer -y -f $i2c_num w2@0x28 0x01 $set_val
        hex_set_val=$(printf "%x" $set_val)
        echo "[$(func_get_timestamp)]####################command: i2ctransfer -y -f $i2c_num w2@0x28 0x01 0x$hex_set_val success"
    fi
    # regval=$(i2cget -y $i2c_num 0x28 0x01)
    # echo "###########regval:$regval"
    sleep $sleep_time
}

function func_power_down_loop_fixed_i2c() {
    local power_off_num=$1
    local i2c_num_tmp=$2
    local loop_cnt=10000
    local i2c_write_flag

    poc_val_tmp=$(func_get_random_poc_val $power_off_num)
    echo "[$(func_get_timestamp)] i2c_num_tmp $i2c_num_tmp  poc_val_tmp $poc_val_tmp"

    i2ctransfer -y -f $i2c_num_tmp w2@0x28 0x01 0x10

    for j in $(seq 1 "$loop_cnt");
    do
        func_set_poc_en_continuous $i2c_num_tmp $poc_val_tmp 0.002
    done
}

function func_power_down_loop() {
    local power_off_num=$1
    local loop_cnt=10000

    i2c_num_start=$(func_get_random_rx_i2c_num)
    poc_val_start=$(func_get_random_poc_val $power_off_num)

    echo "[$(func_get_timestamp)] i2c_num_start $i2c_num_start  poc_val_start $poc_val_start"
    i2ctransfer -y -f $i2c_num_start w2@0x28 0x01 0x10

    for j in $(seq 1 "$loop_cnt");
    do
        func_set_poc_en_continuous $i2c_num_start $poc_val_start 0.002
    done
}

function func_check_vin_flow_och_fps() {
    test_cnt=0
    check_num=5

    while [[ "$test_cnt" -lt $check_num ]]; do
        rx_och0=($(awk '/vin/ {print $9}' /sys/class/vps/flow/fps))
        fps_zero=true

        # echo "##############################"
        # printf "%s\n" "${rx_och0[@]}"
        # echo "##############################"

        for fps in "${rx_och0[@]}"; do
            if [[ "$fps" -eq 0 ]]; then
                fps_zero=true
                echo "******************************"
                printf "%s\n" "${rx_och0[@]}"
                echo "******************************"
                break  # Once fps is found to be 0, exit the inner loop
            else
                fps_zero=false
            fi
        done

        if [[ "$fps_zero" == true ]]; then
            echo "[$(func_get_timestamp)] FPS 为 0, 等待 1 秒..."
            sleep 1
            ((test_cnt++))
        else
            echo "[$(func_get_timestamp)] ##################check vin flow och fps success###############################"
            test_cnt=0
            return 0
        fi
    done
    # If the test cnt reaches $check num
    test_cnt=0
    func_exit_kill_testcase

    echo "[$(func_get_timestamp)] Fail: test_cnt is $check_num, func_check_vin_flow_och_fps fail."
    return 1
}

function func_wait_flow_open() {
    local flow_num=$1

    while true
    do
        pid_run=$(ps -a | grep $bin_name | grep -v grep | awk '{print $1}')

        if [[ -n "$pid_run" ]]; then
            rx_count=$(cat /sys/class/vps/flow/fps | grep "vin" | wc -l)
            if [[ "$rx_count" -ge $flow_num ]]; then
                return 0
            fi
        else
            echo "[$(func_get_timestamp)] Fail: func_wait_flow_open: failed wait flow open num: $flow_num"
            return 1
        fi
    done
}

function func_get_rx4_poc_gpio() {

    if [[ $board_name_s == J6M_Matrix_V1.1 ]]; then
        gpio_array="${matrixv1p1_rx4_gpio[@]}"
    elif [[ $board_name_s == J6M_EVM_V1.0 ]]; then
        gpio_array="${evm_rx4_gpio[@]}"
    else
        echo "[$(func_get_timestamp)] Fail: Unknown board name in func_get_random_rx_i2c_num"
        exit 1
    fi
    gpio=( $gpio_array )
    gpio_path="/sys/class/gpio/gpio${gpio[0]}"
    if [ ! -d "$gpio_path" ]; then
        echo ${gpio[0]} > /sys/class/gpio/export
    fi
    gpio_path="/sys/class/gpio/gpio${gpio[1]}"
    if [ ! -d "$gpio_path" ]; then
        echo ${gpio[1]} > /sys/class/gpio/export
    fi
    echo out > /sys/class/gpio/gpio${gpio[0]}/direction
    echo out > /sys/class/gpio/gpio${gpio[1]}/direction
    echo 0 > /sys/class/gpio/gpio${gpio[0]}/value
    echo 0 > /sys/class/gpio/gpio${gpio[1]}/value
    echo 1 > /sys/class/gpio/gpio${gpio[0]}/value
    echo 1 > /sys/class/gpio/gpio${gpio[1]}/value
}

function func_get_rx4_sensor() {
    local rx_info
    local name
    local i2c_num
    local addr

    if [[ $board_name_s == J6M_Matrix_V1.1 ]]; then
        rx_info=${rx_info_array_matrix[4]}
    elif [[ $board_name_s == J6M_EVM_V1.0 ]]; then
        rx_info=${rx_info_array_evm[4]}
    else
        echo "[$(func_get_timestamp)] Fail: Unknown board name in func_get_random_rx_i2c_num"
        exit 1
    fi
    read -r name i2c_num addr <<< "$rx_info"
    i2ctransfer -y -f $i2c_num w2@0x28 0x01 0x10
    sleep 0.5
    i2ctransfer -y -f $i2c_num w2@0x28 0x01 0x11
    sleep 0.5
    output=$(i2cdetect -r -y "$i2c_num")
    device_addresses=()
    while IFS= read -r line; do
        # Extract valid addresses using awk (excluding "--" and empty addresses)
        # The extraction starts from the second column and is added to the array for each valid address
        addresses=$(echo "$line" | awk '{for(i=2;i<=NF;i++) if ($i !~ /--|^$/) print $i}')

        # Adds the extracted address to the array
        for addr in $addresses; do
            if [[ "$addr" != "" ]]; then
                device_addresses+=("$addr")
            fi
        done
    done <<< "$output"

    for addr in "${device_addresses[@]}"; do
        if [ "$addr" == "$sensor_senyun_addr" ]; then
            echo "rx4: sensor_senyun $addr"
            return $sensor_senyun_addr
        elif [ "$addr" == "$sensor_hk_addr" ]; then
            echo "rx4: sensor_hk $addr"
            return $sensor_hk_addr
        fi
    done

}

function func_get_rx4_sensor_type() {
    local board_name_s=$(cat /sys/class/boardinfo/board_name)
    board_name_s=${board_name_s/J6E/J6M}
    local rx_info
    local name
    local i2c_num
    local addr

    func_get_rx4_poc_gpio
    if [[ $board_name_s == J6M_Matrix_V1.1 ]]; then
        rx_info=${rx_info_array_matrix[4]}
    elif [[ $board_name_s == J6M_EVM_V1.0 ]]; then
        rx_info=${rx_info_array_evm[4]}
    else
        echo "[$(func_get_timestamp)] Fail: Unknown board name in func_get_random_rx_i2c_num"
        exit 1
    fi
    read -r name i2c_num addr <<< "$rx_info"
    # one detect
    func_get_rx4_sensor
    ret=$?
    if [[ "$ret" != "$sensor_hk_addr" && "$ret" != "$sensor_senyun_addr" ]]; then
        # sensor hk addr or sensor senyun addr was not detected
        i2ctransfer -y -f $i2c_num w4@0x27 0x00 0x10 0x11 0x11
        i2ctransfer -y -f $i2c_num w4@0x27 0x00 0x11 0x11 0x11
        i2ctransfer -y -f $i2c_num w3@0x27 0x00 0x18 0x0f
        # two detect
        func_get_rx4_sensor
        ret=$?
    fi

    return $ret
}

function func_check_coredump_partition_full() {
    # Set the threshold for the check, for example 90% indicates full
    threshold=98
    df_output=$(df -h /log/coredump)

    # Skip ahead and check the usage of each partition
    while read -r line; do
        # Skip the first header line
        if [[ "$line" == Filesystem* ]]; then
            continue
        fi
        # Get usage (expressed in %)
        usage=$(echo "$line" | awk '{print $5}' | sed 's/%//')
        # Check whether the usage exceeds the threshold
        if [ "$usage" -ge "$threshold" ]; then
            return 1
        fi
    done <<< "$df_output"

    return 0
}
############################################################ main ##################################################################

echo " "
echo " "
echo "[$(func_get_timestamp)]######################################################"
echo "[$(func_get_timestamp)]########################test start####################"
echo "[$(func_get_timestamp)]######################################################"

# Gets the rx4 sensor type
func_get_rx4_sensor_type
rx4_sensor_type=$?

# Record whether the partition where coredump resides is full
func_check_coredump_partition_full
is_full=$?
if [ "$is_full" -ne 0 ]; then
    echo "[$(func_get_timestamp)]Fail:coredump partition is full please delete files."
    exit 1
fi
# Record the number of coredump files
directory="/log/coredump"
coredump_cnt_old=$(find "$directory" -type f | wc -l)

if [[ "$p_test_flag" -eq 0 ]]; then
    echo "****************************************"
    echo "[$(func_get_timestamp)]i2c fault operater"
    echo "****************************************"
    if [ "$p_multi_rx_recov_flag" -eq 1 ] && [ "$p_power_off_fault" -eq 3 ]; then
        func_power_down_loop_fixed_i2c 1 $rx0_i2c_bus &
        i2c_pid_0=$!
        echo "[$(func_get_timestamp)] rx0 power_down_loop thread[$i2c_pid_0]: working!"

        func_power_down_loop_fixed_i2c 1 $rx1_i2c_bus &
        i2c_pid_1=$!
        echo "[$(func_get_timestamp)] rx1 power_down_loop thread[$i2c_pid_1]: working!"

        func_power_down_loop_fixed_i2c 1 $rx4_i2c_bus &
        i2c_pid_2=$!
        echo "[$(func_get_timestamp)] rx4 power_down_loop thread[$i2c_pid_2]: working!"
    else
        echo "[$(func_get_timestamp)] CASE: 0 --- Start with fault and cycle the fault recovery test START !"
        func_power_down_loop $p_power_off_fault &
        i2c_pid=$!
        echo "[$(func_get_timestamp)] power_down_loop thread[$i2c_pid]: working!"
    fi
elif [[ "$p_test_flag" -eq 1 ]]; then
    echo "[$(func_get_timestamp)] CASE: 1 --- Start normally and cycle the fault recovery test START !"
else
    echo "[$(func_get_timestamp)] testflag error,Please entere correct testflag"
    echo "########p_test_flag:"
    echo "######## 0 --- Start with fault and cycle the fault recovery test"
    echo "######## 1 --- Start normally and cycle the fault recovery test"
fi

# evm testcase
board_name=$(cat /sys/class/boardinfo/board_name)
board_name=${board_name/J6E/J6M}
start_time=$(func_get_timestamp)
if [[ $board_name == J6M_EVM_V1.0 ]]; then
    if [[ $rx4_sensor_type == $sensor_senyun_addr ]]; then
        eval "$cmd_11v_rx014_evm_senyun_0 &"
    elif [ $rx4_sensor_type == $sensor_hk_addr ]; then
        #11v testcase
        if [ "$p_pipeline_num" -eq 11 ]; then
            #11v testcase0
            if [ "$p_case_index" -eq 0 ]; then
                eval "$cmd_11v_rx014_evm_hk_0 &"
            #11v testcase1
            elif [ "$p_case_index" -eq 1 ]; then
                eval "$cmd_11v_rx014_max96722_evm_hk_1 &"
            else
                echo "p_case_index is not support. param p_case_index error, please check -i "
                exit 1
            fi
        #4v testcase
        elif [ "$p_pipeline_num" -eq 4 ]; then
            #4v testcase0
            if [ "$p_case_index" -eq 0 ]; then
                eval "$cmd_4v_rx1_evm_hk_0 &"
            #4v testcase1
            elif [ "$p_case_index" -eq 1 ]; then
                eval "$cmd_4v_rx4_evm_hk_1 &"
            else
                echo "p_case_index is not support. param p_case_index error, please check -i "
                exit 1
            fi
        else
            echo "p_pipeline_num is not support. param p_pipeline_num error, please check -p"
            exit 1
        fi
    fi

# matrix testcase
elif [[ $board_name == J6M_Matrix_V1.1 ]]; then
    if [[ $rx4_sensor_type == $sensor_senyun_addr ]]; then
        eval "$cmd_11v_rx014_matrix_senyun_0 &"
    elif [ $rx4_sensor_type == $sensor_hk_addr ]; then
        #11v testcase
        if [ "$p_pipeline_num" -eq 11 ]; then
            eval "$cmd_11v_rx014_matrix_hk_0 &"
        #4v testcase
        elif [ "$p_pipeline_num" -eq 4 ]; then
            #4v testcase0
            if [ "$p_case_index" -eq 0 ]; then
                eval "$cmd_4v_rx1_matrix_hk_0 &"
            #4v testcase1
            elif [ "$p_case_index" -eq 1 ]; then
                eval "$cmd_4v_rx4_matrix_hk_1 &"
            else
                echo "p_case_index is not support."
                exit 1
            fi
        else
            echo "p_pipeline_num is not support."
            exit 1
        fi

    fi
else
    echo "[$(func_get_timestamp)]: Unknown board name in testcase option"
    exit 1
fi
sleep 1
if [ "$p_test_flag" -eq 0 ]; then
    # Check that all streams except poc power down have been initialized
    func_wait_flow_open 1
    if [ "$p_multi_rx_recov_flag" -eq 1 ] && [ "$p_power_off_fault" -eq 3 ]; then
        kill -9 $i2c_pid_0
        echo "[$(func_get_timestamp)] kill i2c_pid_0 $i2c_pid_0, rx0 power_down_loop thread[$i2c_pid_0]: exit."
        kill -9 $i2c_pid_1
        echo "[$(func_get_timestamp)] kill i2c_pid_1 $i2c_pid_1, rx1 power_down_loop thread[$i2c_pid_1]: exit."
        kill -9 $i2c_pid_2
        echo "[$(func_get_timestamp)] kill i2c_pid_2 $i2c_pid_2, rx4 power_down_loop thread[$i2c_pid_2]: exit."
    else
        kill -9 $i2c_pid
        echo "[$(func_get_timestamp)] kill i2c_pid $i2c_pid, power_down_loop thread[$i2c_pid]: exit."
    fi
fi

# In the case of faulty startup, check whether the number of pipelines can be restored
# If the startup is normal, check whether the pipeline meets expectations
func_wait_flow_open $p_pipeline_num
echo "[$(func_get_timestamp)]p_pipeline_num[$p_pipeline_num] open success."

rx_och0=($(awk '/vin/ {print $9}' /sys/class/vps/flow/fps))
rx_och0=($(awk '/vin/ {print $9}' /sys/class/vps/flow/fps))
sleep 1.1
func_check_vin_flow_och_fps
result=$?
if [ "$result" -eq 0 ]; then
    echo "[$(func_get_timestamp)] testcase init start success."
    if [ "$p_test_flag" -eq 0 ]; then
        echo "[$(func_get_timestamp)] ####The fault startup test case has passed!####"
    fi
else
    echo "[$(func_get_timestamp)] Fail: testcase init start fail."
    exit 1
fi

echo "****************************************"
echo "[$(func_get_timestamp)]loop recovery test start"
echo "****************************************"

pass_cnt=0
test_num=0
recov_time=$p_loop_power_off_num
exit_time=$((recov_time + 4))
recov_flag=0
echo "[$(func_get_timestamp)] loop test param: power_off_chnum:$p_loop_power_off_num recov_time$recov_time"

while true
do
    loop_time=$(func_get_timestamp)
    echo "loop_time $loop_time start_time:$start_time"
    remaining_time=$(echo "scale=2; $p_run_time - ($loop_time - $start_time)" | bc)
    echo "remaining_time $remaining_time exit_time:$exit_time"
    if (( $(echo "$remaining_time <= $exit_time" | bc -l) )); then
        break
    fi
    if [ "$p_multi_rx_recov_flag" -eq 1 ] && [ "$p_loop_power_off_num" -eq 3 ]; then
        rx0_poc_val=$(func_get_random_poc_val 1)
        rx1_poc_val=$(func_get_random_poc_val 1)
        rx4_poc_val=$(func_get_random_poc_val 1)
        ((test_num++))
        #poc power down
        func_set_poc_en $rx0_i2c_bus $rx0_poc_val
        func_set_poc_en $rx1_i2c_bus $rx1_poc_val
        func_set_poc_en $rx4_i2c_bus $rx4_poc_val
    else
        rx_i2c_num=$(func_get_random_rx_i2c_num)
        rx_poc_val=$(func_get_random_poc_val $p_loop_power_off_num)
        ((test_num++))
        #poc power down
        func_set_poc_en $rx_i2c_num $rx_poc_val
    fi
    rx_och0_test=($(awk '/vin/ {print $9}' /sys/class/vps/flow/fps))
    rx_och0_test=($(awk '/vin/ {print $9}' /sys/class/vps/flow/fps))
    sleep 1.5
    rx_och0_test=($(awk '/vin/ {print $9}' /sys/class/vps/flow/fps))
	echo "****************************************"
	echo "poc down"
	echo "${rx_och0_test[@]}"
	echo "****************************************"
    #poc power up
     if [ "$p_multi_rx_recov_flag" -eq 1 ] && [ "$p_loop_power_off_num" -eq 3 ]; then
        func_set_poc_en $rx0_i2c_bus 0x1f
        func_set_poc_en $rx1_i2c_bus 0x1f
        func_set_poc_en $rx4_i2c_bus 0x1f
    else
        func_set_poc_en $rx_i2c_num 0x1f
    fi
    rx_och0=($(awk '/vin/ {print $9}' /sys/class/vps/flow/fps))
    rx_och0=($(awk '/vin/ {print $9}' /sys/class/vps/flow/fps))
    sleep $recov_time
    #echk recov process
    func_check_vin_flow_och_fps
    result=$?
    if [ "$result" -eq 0 ]; then
        coredump_cnt_new=$(find "$directory" -type f | wc -l)
        if [ "$coredump_cnt_new" -ne "$coredump_cnt_old" ]; then
            echo "[$(func_get_timestamp)] Fail: tesetcase coredump!"
            echo "[$(func_get_timestamp)] coredump_cnt_new $coredump_cnt_new  coredump_cnt_old $coredump_cnt_old"
            func_exit_kill_testcase
            exit 2
        fi
        ((pass_cnt++))
        echo "[$(func_get_timestamp)] testcase init start success. test_num: $test_num"
    else
        echo "[$(func_get_timestamp)] Fail: testcase init start fail. test_num: $test_num"
        echo "[$(func_get_timestamp)] **************END*******************"

        func_exit_kill_testcase
        exit 1
    fi
    #check recov done
    time_start=$(func_get_timestamp)
    while true
    do
        rx_och0=($(awk '/vin/ {print $9}' /sys/class/vps/flow/fps))
        for value in "${rx_och0[@]}"; do
            if [[ "$value" -lt "$((test_fps - 1))" ]]; then
                # echo "###### value $value "
                sleep 0.55
                recov_flag=0
                break
            else
                # echo "***** value $value "
                recov_flag=1
            fi
        done
        if [[ "$recov_flag" -eq 1 ]]; then
            echo "[$(func_get_timestamp)] recov_flag $recov_flag time_cost $time_cost recov success"
            break
        fi
        time_cur=$(func_get_timestamp)
        time_cost=$(echo "scale=2; $time_cur - $time_start" | bc)
        if (($(echo "$time_cost >= 8" | bc -l)));then
            pids=$(ps -a | grep $bin_name | grep -v grep | awk '{print $1}')
            if [ -z "$pids" ]; then
                break;
            else
                echo "[$(func_get_timestamp)] Fail: time_cost $time_cost not recov"
                func_exit_kill_testcase
                exit 1
            fi
        fi
    done
    echo "****************************************"
    echo "poc up"
    echo "${rx_och0[@]}"
    echo "****************************************"
done

while true
do
    # Wait for the process to execute deinit normally
    pids=$(ps -a | grep $bin_name | grep -v grep | awk '{print $1}')
    if [ -z "$pids" ]; then
        break;
    fi
done

coredump_cnt_new=$(find "$directory" -type f | wc -l)
if [ "$coredump_cnt_new" -ne "$coredump_cnt_old" ]; then
    echo "[$(func_get_timestamp)] Fail: tesetcase coredump!"
    echo "[$(func_get_timestamp)] coredump_cnt_new $coredump_cnt_new  coredump_cnt_old $coredump_cnt_old"
    exit 1
fi

if [ "$pass_cnt" -eq "$test_num" ]; then
    echo "[$(func_get_timestamp)] Alll tesetcase passed! "
    echo "[$(func_get_timestamp)] pass_cnt $pass_cnt  test_num $test_num"
    echo "[$(func_get_timestamp)] **************END*******************"
    echo 0
fi


