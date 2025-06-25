#!/bin/bash
out_put_file=$1

set -x

bpu_parse() {
    file="parse.log"
    model_key="hrt_model_exec"
    out_putstr="";
    multi_batch_flg=0;
    while IFS= read -r line
    do
        if echo "$line" | grep -q "$model_key"; then
            IFS=' '
            read -r -a array <<< "$line"
            out_putstr=$(echo "${array[2]}" | awk -v tgt="/model/" '{split($0, arr, tgt); print tgt arr[2]}')
            if echo "$out_putstr" | grep -q "multi_batch_model"; then
                multi_batch_flg=1
            else
                multi_batch_flg=0
            fi
        else
            IFS=' '
            read -r -a array <<< "$line"
            fps=${array[3]}
            if [[ "$multi_batch_flg" -eq 1 ]]; then
                fps=$(echo "scale=6; $fps*8" | bc)
            fi
            out_putstr="$out_putstr: $fps FPS"
            echo $out_putstr >> $out_put_file
            out_putstr=""
        fi
    done < "$file"
}

bpu_bench_func() {
    echo "-----------------------bpu bench begin-----------------------" >> $out_put_file
    cd script
    chmod +x *.sh
    bash ./multi_model_fps.sh ../model/ > bpu.log 2>&1
    cat bpu.log | grep -E "hrt_model_exec|rate" > parse.log
    bpu_parse
    rm parse.log bpu.log
    cd $BENCH_MARK_PATH
    echo "-----------------------bpu bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}
bpu_bench_func
