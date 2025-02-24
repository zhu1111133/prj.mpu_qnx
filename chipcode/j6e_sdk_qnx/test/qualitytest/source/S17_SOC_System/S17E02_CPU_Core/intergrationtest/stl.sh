#!/bin/bash

self_not_found=0
miss_count=0
report_count=0
cf_not_found=0
ncf_not_found=0
cf_str="Info occur ("
log_path="/log/mcu/message"

set -e

sleep 1


for x in $(seq 379 380); do
    if ! grep -q "Stl(module_id: $x) run the selfcheck case successfully" -rn /log/kernel; then
        ((self_not_found++))
    fi
    if dmesg | grep "$x-51-NCF-Occur"; then
        ((miss_count++))
    fi
    if dmesg | grep "$x-53-NCF-Occur"; then
        ((report_count++))
    fi
done

for x in $(seq 419 424); do
    if ! grep -q "Stl(module_id: $x) run the selfcheck case successfully" -rn /log/kernel; then
        ((self_not_found++))
    fi
    if dmesg | grep "$x-51-NCF-Occur"; then
        ((miss_count++))
    fi
    if dmesg | grep "$x-53-NCF-Occur"; then
        ((report_count++))
    fi
done


# MP4
stl_service_tool -F 1 -m 379 -f 21 -c 5
sleep 1
stl_service_tool -F 1 -m 379 -f 21 -c 8
sleep 1
stl_service_tool -F 1 -m 379 -f 21 -c 9
sleep 1
stl_service_tool -F 1 -m 379 -f 21 -c 11
sleep 1
stl_service_tool -F 1 -m 379 -f 21 -c 15
sleep 1
stl_service_tool -F 1 -m 379 -f 21 -c 18
sleep 1
stl_service_tool -F 1 -m 379 -f 21 -c 19
sleep 1
stl_service_tool -F 1 -m 379 -f 21 -c 21
sleep 1

for x in $(seq 23 46); do
    stl_service_tool -F 1 -m 379 -f 21 -c $x
    sleep 1
done

for x in $(seq 47 70); do
    stl_service_tool -F 1 -m 379 -f 21 -c $x
    sleep 1
done

stl_service_tool -F 1 -m 379 -f 21 -c 128 -s 0

#MP2

stl_service_tool -F 1 -m 380 -f 22 -c 5
sleep 1
stl_service_tool -F 1 -m 380 -f 22 -c 8
sleep 1
stl_service_tool -F 1 -m 380 -f 22 -c 9
sleep 1
stl_service_tool -F 1 -m 380 -f 22 -c 11
sleep 1
stl_service_tool -F 1 -m 380 -f 22 -c 15
sleep 1
stl_service_tool -F 1 -m 380 -f 22 -c 18
sleep 1
stl_service_tool -F 1 -m 380 -f 22 -c 19
sleep 1
stl_service_tool -F 1 -m 380 -f 22 -c 21
sleep 1

for x in $(seq 23 44); do
    stl_service_tool -F 1 -m 380 -f 22 -c $x
    sleep 1
done

for x in $(seq 45 66); do
    stl_service_tool -F 1 -m 380 -f 22 -c $x
    sleep 1
done

stl_service_tool -F 1 -m 380 -f 22 -c 96 -s 0

sleep 10

# MP4 Check
if ! grep -q "Info occur (21, 5" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 8" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 9" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 11" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 15" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 18" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 19" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 21" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

for x in $(seq 23 46); do
    if ! grep -q "Info occur (21, $x" $log_path; then
        ((cf_not_found++)); echo "This is line $LINENO $x"
    fi
done

for x in $(seq 47 70); do
    if ! grep -q "Info occur (21, $x" $log_path; then
        ((cf_not_found++)); echo "This is line $LINENO $x"
    fi
done

if ! grep -q "Info occur (21, 128" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

# MP2 Check
if ! grep -q "Info occur (22, 5" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 8" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 9" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 11" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 15" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 18" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 19" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 21" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO"
fi

for x in $(seq 23 44); do
    if ! grep -q "Info occur (22, $x" $log_path; then
        ((cf_not_found++)); echo "This is line $LINENO"
    fi
done

for x in $(seq 45 66); do
    if ! grep -q "Info occur (22, $x" $log_path; then
        ((cf_not_found++)); echo "This is line $LINENO $x"
    fi
done

if ! grep -q "Info occur (22, 96" $log_path; then
    ((cf_not_found++)); echo "This is line $LINENO $x"
fi

#Core CF
stl_service_tool -F 1 -m 419 -f 21 -c 122
sleep 1
stl_service_tool -F 1 -m 419 -f 21 -c 120
sleep 1
stl_service_tool -F 1 -m 419 -f 21 -c 114
sleep 1

stl_service_tool -F 1 -m 420 -f 21 -c 121
sleep 1
stl_service_tool -F 1 -m 420 -f 21 -c 119
sleep 1
stl_service_tool -F 1 -m 420 -f 21 -c 113
sleep 1


stl_service_tool -F 1 -m 421 -f 21 -c 96
sleep 1
stl_service_tool -F 1 -m 421 -f 21 -c 94
sleep 1
stl_service_tool -F 1 -m 421 -f 21 -c 88
sleep 1

stl_service_tool -F 1 -m 422 -f 21 -c 95
sleep 1
stl_service_tool -F 1 -m 422 -f 21 -c 93
sleep 1
stl_service_tool -F 1 -m 422 -f 21 -c 87
sleep 1

stl_service_tool -F 1 -m 423 -f 22 -c 92
sleep 1
stl_service_tool -F 1 -m 423 -f 22 -c 90
sleep 1
stl_service_tool -F 1 -m 423 -f 22 -c 84
sleep 1

stl_service_tool -F 1 -m 424 -f 22 -c 91
sleep 1
stl_service_tool -F 1 -m 424 -f 22 -c 89
sleep 1
stl_service_tool -F 1 -m 424 -f 22 -c 83

sleep 1

#Core CF Check
if ! grep -q "Info occur (21, 122" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 120" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 114" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 121" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 119" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 113" $log_path; then
    echo "This is line $LINENO"
fi


if ! grep -q "Info occur (21, 96" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 94" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 88" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 95" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 93" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (21, 87" $log_path; then
    echo "This is line $LINENO"
fi


if ! grep -q "Info occur (22, 92" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 90" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 84" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 91" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 89" $log_path; then
    echo "This is line $LINENO"
fi

if ! grep -q "Info occur (22, 83" $log_path; then
    echo "This is line $LINENO"
fi

for x in $(seq 1 10); do
    # NCF
    stl_service_tool -F 1 -m 419 -f 21 -c 118
    sleep 0.1
    stl_service_tool -F 1 -m 420 -f 21 -c 116
    sleep 0.1
    stl_service_tool -F 1 -m 421 -f 21 -c 92
    sleep 0.1
    stl_service_tool -F 1 -m 422 -f 21 -c 90
    sleep 0.1
    stl_service_tool -F 1 -m 423 -f 22 -c 88
    sleep 0.1
    stl_service_tool -F 1 -m 424 -f 22 -c 86
    sleep 0.1

    if ! dmesg | grep -q "NCF-Fixed (21, 118"; then
        ((ncf_not_found++))
    fi

    if ! dmesg | grep -q "NCF-Fixed (21, 116"; then
        ((ncf_not_found++))
    fi

    if ! dmesg | grep -q "NCF-Fixed (21, 92"; then
        ((ncf_not_found++))
    fi

    if ! dmesg | grep -q "NCF-Fixed (21, 90"; then
        ((ncf_not_found++))
    fi

    if ! dmesg | grep -q "NCF-Fixed (22, 88"; then
        ((ncf_not_found++))
    fi

    if ! dmesg | grep -q "NCF-Fixed (22, 86"; then
        ((ncf_not_found++))
    fi

done


if [ "$self_not_found" -ne 0 ]; then
    echo "self_not_found Error $self_not_found"
    exit 1
else
    echo "The self-check run successfully."
fi

if [ "$miss_count" -ne 0 ]; then
    echo "miss_count Error $miss_count"
    exit 1
else
    echo "The miss_count run successfully."
fi

if [ "$report_count" -ne 0 ]; then
    echo "report_count Error $miss_count"
    exit 1
else
    echo "The report_count run successfully."
fi

if [ "$ncf_not_found" -ne 0 ]; then
    echo "ncf_not_found Error $ncf_not_found"
    exit 1
else
    echo "The ncf run successfully."
fi

if [ "$cf_not_found" -ne 0 ]; then
    echo "cf_not_found Error $cf_not_found"
    exit 1
else
    echo "The cf run successfully."
fi

exit 0