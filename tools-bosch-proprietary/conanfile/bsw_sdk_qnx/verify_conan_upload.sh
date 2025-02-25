#!/bin/bash

# 默认值
conan_version=""
conan_bsw_sdk_path=""
md5_old_file=""
temp_md5_file="temp_md5.txt"

# 处理命令行参数
while [[ "$#" -gt 0 ]]; do
    case $1 in
        -p|--conan_bsw_sdk_path) conan_bsw_sdk_path="$2"; shift ;;
        -m|--md5_old) md5_old_file="$2"; shift ;;
        -v|--conan_version) conan_version="$2"; shift ;;
        *) echo "Unknown parameter passed: $1"; exit 1 ;;
    esac
    shift
done

# 检查是否提供了必需的参数
if [ -z "$conan_bsw_sdk_path" ] || [ -z "$md5_old_file" ]; then
    echo "Usage: $0 -p <conan_bsw_sdk_path> -m <md5_old_file> [-v <conan_version> | --conan_version <conan_version>]"
    exit 1
fi

# 检查 conan_bsw_sdk_path 文件夹是否为空
if [ ! "$(ls -A "$conan_bsw_sdk_path")" ]; then
    echo "Error: The directory $conan_bsw_sdk_path is empty."
    exit 1
fi
# 如果临时文件存在，先删除它
if [ -f "$temp_md5_file" ]; then
    echo "临时 MD5 文件 $temp_md5_file 存在，删除该文件..."
    rm -f "$temp_md5_file"
fi

# 生成 conan_bsw_sdk 文件夹中所有文件的 MD5 值并保存到临时文件
find "$conan_bsw_sdk_path" -type f -exec md5sum {} \; | while read -r new_md5 file; do
    # 获取文件的相对路径
    relative_path=$(realpath --relative-to="$conan_bsw_sdk_path" "$file")
    echo "$new_md5 $relative_path" >> "$temp_md5_file"
done

# 初始化 find_changed 变量
find_changed=false

# 检查 md5_old_file 是否存在
if [ ! -f "$md5_old_file" ]; then
    echo "Error: MD5 file $md5_old_file does not exist."
    rm -f "$temp_md5_file"  # 清理临时文件
    exit 1
fi
# 遍历临时 MD5 文件中的所有文件
while read -r new_md5 relative_path; do
    # 检查文件是否在 md5_old_file 中存在
    if ! grep -q "$relative_path" "$md5_old_file"; then
        echo "$conan_bsw_sdk_path/$relative_path (文件不存在于 $md5_old_file)"
        find_changed=true
        break  # 中断循环
    else
        # 获取 md5_old_file 中该文件的 MD5 值
        old_md5=$(grep "$relative_path" "$md5_old_file" | awk '{ print $1 }')
        
        # 比较 MD5 值
        if [ "$new_md5" != "$old_md5" ]; then
            echo "$conan_bsw_sdk_path/$relative_path (MD5值不一致)"
            find_changed=true
            break  # 中断循环
        fi
    fi
done < "$temp_md5_file"
if [ "$find_changed" = false ]; then
    while read -r old_md5 relative_path; do
        if ! grep -q "$relative_path" "$temp_md5_file"; then
            echo "$conan_bsw_sdk_path/$relative_path (文件在 $md5_old_file 中存在但在 $temp_md5_file 中不存在)"
            find_changed=true
            break  # 中断循环
        fi
    done < "$md5_old_file"
fi

# 清理临时文件
#rm -f "$temp_md5_file"


# 如果 conan_version 有值，则更新 conanfile.py 中的 version
#if [ -n "$conan_version" ]; then
#    if [ -f "conanfile.py" ]; then
#        echo "更新 conanfile.py 中的 version 为 $conan_version"
#        # 使用 sed 更新 conanfile.py 中的 version 字段
#        sed -i "s/version = \"release_0.2\"/version = \"$conan_version\"/" conanfile.py
#    else
#        echo "Error: conanfile.py 文件不存在。"
#    fi
#fi

# 如果 find_changed 为 true，则执行 auto_conan_pkg.sh
if [ "$find_changed" = true ]; then
    #get conan latest version
    conan_version=$(python  conan_version.py --remote_name pj_j6e_conan_dev_local  --package_base_name bsw_sdk --user_channel bsw/dev)
    echo "conan_version:${conan_version}"
    echo "发现文件变化，执行 auto_conan_pkg.sh"
     conan export-pkg . bsw_sdk_qnx/3.0.1@bsw/dev    --source-folder=/home/zme2szh/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev/tools-bosch-proprietary/conanfile/bsw_sdk_qnx/asw     --force --profile=profiles/bsw_sdk_profile_linux_relwithdebinfo_qnx
     conan export-pkg . bsw_sdk_qnx/"3.0.1@bsw/dev    --source-folder=/home/zme2szh/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev/tools-bosch-proprietary/conanfile/bsw_sdk_qnx/asw     --force --profile=profiles/bsw_sdk_profile_qnx
     #conan upload  bsw_sdk_qnx/3.0.1@bsw/dev --all --force  -r pj_j6e_conan_dev_local   
else
    echo "所有文件都匹配，未发现变化。"
fi


