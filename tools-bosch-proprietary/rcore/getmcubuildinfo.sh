#!/bin/bash

# 检查是否提供了文件参数
if [ -z "$1" ]; then
  echo "Usage: $0 path/to/buildinfo.h"
  exit 1
fi

# 读取输入文件
BUILDINFO_FILE="$1"

# 从指定的 buildinfo.h 文件中提取相关信息
SW_VERSION=$(grep '#define SW_VERSION' "$BUILDINFO_FILE" | awk '{print $3}' | tr -d '"')
BUILD_YEAR=$(grep '#define BUILD_YEAR' "$BUILDINFO_FILE" | awk '{print $3}')
BUILD_MONTH=$(grep '#define BUILD_MONTH' "$BUILDINFO_FILE" | awk '{print $3}')
BUILD_DAY=$(grep '#define BUILD_DAY' "$BUILDINFO_FILE" | awk '{print $3}')
BUILD_HOUR=$(grep '#define BUILD_HOUR' "$BUILDINFO_FILE" | awk '{print $3}')
BUILD_MINUTE=$(grep '#define BUILD_MINUTE' "$BUILDINFO_FILE" | awk '{print $3}')

# 格式化输出，补零处理
printf -v FORMATTED_BUILD_MONTH "%02d" $BUILD_MONTH
printf -v FORMATTED_BUILD_DAY "%02d" $BUILD_DAY
printf -v FORMATTED_BUILD_HOUR "%02d" $BUILD_HOUR
printf -v FORMATTED_BUILD_MINUTE "%02d" $BUILD_MINUTE

# 生成最终的字符串
#OUTPUT="${SW_VERSION}-${BUILD_YEAR}${FORMATTED_BUILD_MONTH}${FORMATTED_BUILD_DAY}${FORMATTED_BUILD_HOUR}${FORMATTED_BUILD_MINUTE}CST"
#Pull request #1505: MTCHJX-23885:update app swversion with timestam
OUTPUT="${SW_VERSION}"
# 输出结果
echo $OUTPUT

