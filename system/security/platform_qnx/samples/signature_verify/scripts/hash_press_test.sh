#!/bin/bash
if [ -f GetHash_test_log.txt ]; then
    rm GetHash_test_log.txt
fi
success_count=0
fail_count=0
total_tests=0
total_time=0
min_time=999999999
max_time=0
target_tests=10000
time_values=()

while [ $total_tests -lt $target_tests ]; do
    ((total_tests++))
    result=$(./rsaverify GetHash 0 /map/J6E/J6E_SWUPDATE-develop-202412110430CST-Jetour_D01-zip.zip)

    if [[ $result == *"0x63f3ea6149e63900a77145e39e9acd6fe67dddeee80490ef3492e318ccef7210"* ]]; then
        time_taken=$(echo "$result" | grep 'Time taken' | awk -F ':' '{print $2}' | tr -d '[:space:]' | sed 's/milliseconds//')
        echo "Time taken: $time_taken milliseconds"
        time_values+=($time_taken)
        if [ $time_taken -gt $max_time ]; then
            max_time=$time_taken
        fi
        if [ $time_taken -lt $min_time ]; then
            min_time=$time_taken
        fi
        total_time=$((total_time + time_taken))
        echo "" >> GetHash_test_log.txt
        echo "Test #$total_tests result:">> GetHash_test_log.txt
        echo "$result" >> GetHash_test_log.txt
        echo "Test #$total_tests successful"
        ((success_count++))
    else
        echo "Test #$total_tests failed"
        ((fail_count++))
    fi
done

average_time=$((total_time / success_count))

echo "Total tests: $total_tests"
echo "Total successful tests: $success_count"
echo "Total failed tests: $fail_count"
echo "Longest time taken: $max_time milliseconds"
echo "Shortest time taken: $min_time milliseconds"
echo "Average time taken: $average_time milliseconds"