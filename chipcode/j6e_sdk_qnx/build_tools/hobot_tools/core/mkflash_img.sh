#!/bin/bash

# ==============================================
# 分区配置（修改这里定义您的分区布局）
# 格式：分区名 大小(字节) 起始偏移(字节)
# 最多支持19个分区
# ==============================================
PART_ORDER=("fpt" "recovery" "misc" "HB_APDP" "keystorage" "HSM_FW" "HSM_FW_bak" "HSM_RCA" "HSM_RCA_bak" "keyimage" "keyimage_bak" "SBL" "SBL_bak" "scp_a" "scp_b" "spl_a" "spl_b" "MCU_a" "MCU_b")
declare -A PARTITIONS=(
    ["fpt"]="262144 0"       
    ["recovery"]="6029312 262144"   
    ["misc"]="262144 6291456"
    ["HB_APDP"]="262144 6553600"
    ["keystorage"]="524288 6815744"
    ["HSM_FW"]="524288 7340032"
    ["HSM_FW_bak"]="524288 7864320"
    ["HSM_RCA"]="262144 8388608"
    ["HSM_RCA_bak"]="262144 8650752"
    ["keyimage"]="262144 8912896"
    ["keyimage_bak"]="262144 9175040"
    ["SBL"]="524288 9437184"
    ["SBL_bak"]="524288 9961472"
    ["scp_a"]="524288 10485760"
    ["scp_b"]="524288 11010048"
    ["spl_a"]="786432 11534336"
    ["spl_b"]="786432 12320768"
    ["MCU_a"]="6815744 13107200"
    ["MCU_b"]="6815744 19922944"
    ["reserved1"]="2097152 26738688"
    # 可以继续添加更多分区...
    # ["partition4"]="大小 偏移"
    # ...
    # ["partition19"]="大小 偏移"
)

# ==============================================
# 主程序开始
# ==============================================

# 检查分区数量
PART_COUNT=${#PARTITIONS[@]}
echo "当前分区数量：$PART_COUNT"
if [ "$PART_COUNT" -gt 20 ]; then
    echo "错误：最多支持20个分区，当前定义了$PART_COUNT个" >&2
    exit 1
fi

# 检查参数数量
if [ $# -ne $PART_COUNT + 1 ]; then
    echo "用法: $0 <镜像1> <镜像2> ... <镜像$PART_COUNT>" >&2
    echo "当前需要$PART_COUNT个参数，但收到$#个" >&2
    exit 1
fi




# 计算总大小
TOTAL_SIZE=0
for part in "${!PARTITIONS[@]}"; do
    size=$(echo "${PARTITIONS[$part]}" | awk '{print $1}')
    TOTAL_SIZE=$((TOTAL_SIZE + size))
done

# 创建输出文件
OUTPUT_FILE="$1"
echo "创建输出文件: $OUTPUT_FILE (总大小: $((TOTAL_SIZE/1024/1024))MB)"

# 初始化全0文件
if ! dd if=/dev/zero of="$OUTPUT_FILE" count=1 bs="$TOTAL_SIZE" status=none; then
    echo "错误：无法创建输出文件" >&2
    exit 1
fi


# 处理每个分区
images=("$@")
PART_INDEX=0
#for part in "${!PARTITIONS[@]}"; do
#for part in "${!PARTITIONS[@]}"; do
for part in "${PART_ORDER[@]}"; do
    size=$(echo "${PARTITIONS[$part]}" | awk '{print $1}')
    offset=$(echo "${PARTITIONS[$part]}" | awk '{print $2}')
#    image="${!((PART_INDEX+1))}"
    image="${images[$((PART_INDEX)) + 1]}"
    
    echo -n "处理分区[$PART_INDEX] $part (大小: $((size/1024))KB @ $((offset/1024))KB):$image $PART_INDEX"
    
    # NULL处理
    if [ "$image" == "NULL" ]; then
        PART_INDEX=$((PART_INDEX+1))
        continue
    fi
    
    # 检查文件是否存在
    if [ ! -f "$image" ]; then
        echo "错误：镜像文件不存在 [$image]" >&2
        exit 1
    fi
    
    # 检查文件大小
    file_size=$(stat -c%s "$image")
    if [ "$file_size" -gt "$size" ]; then
        echo "错误：镜像文件 [$image] 大小($((file_size/1024))KB)超过分区大小($((size/1024))KB)" >&2
        exit 1
    fi
    
    # 写入镜像
    echo -n "写入镜像($((file_size/1024))KB)"
    if ! dd if="$image" of="$OUTPUT_FILE" bs=1 seek="$offset" conv=notrunc status=none; then
        echo "错误：写入镜像失败" >&2
        exit 1
    fi
    
    # 填充剩余空间
    remaining=$((size - file_size))
    if [ "$remaining" -gt 0 ]; then
        echo -n " + 填充0x00($((remaining/1024))KB)"
        if ! dd if=/dev/zero bs=1 count="$remaining" | 
             dd of="$OUTPUT_FILE" bs=1 seek=$((offset + file_size)) conv=notrunc status=none; then
            echo "错误：填充0x00失败" >&2
            exit 1
        fi
    fi
    
    echo " [完成]"
    PART_INDEX=$((PART_INDEX+1))
done


exit 0