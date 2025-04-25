#!/bin/bash

set -e

# 打印帮助信息
print_help() {
    echo "用法: ./deploy_python.sh [选项]"
    echo "选项:"
    echo "  -h    打印帮助信息"
    echo "  -v  打印脚本版本号"
    echo "示例:"
    echo "  ./deploy_python.sh.sh -v 1.0.c"
}

generate_horizon_bin() {
    echo "-------------------${new_version}------------------------------"
    rm -rf build 
    rm -rf dist
    rm -rf *.spec

    pyinstaller -F horizon/mk_otapackage.py -p ./
    sed -i 's/datas=\[\]/datas=\[("horizon","horizon")\]/' ./mk_otapackage.spec
    pyinstaller ./mk_otapackage.spec
    
    cp ./dist/mk_otapackage ./horizon/mk_otapackage
    echo "---------------------${new_version}----------------------------"
}

generate_package_bin() {
    new_version=$2

    echo "-------------------${new_version}------------------------------"
    rm -rf build 
    rm -rf dist
    rm -rf *.spec
    sed -i 's/ToolVersion = "[^"]\+"/ToolVersion = "'"$new_version"'"/' package_generate.py

    pyinstaller -F package_generate.py -p ./
    sed -i 's/datas=\[\]/datas=\[("manifest","manifest"),("horizon","horizon")\]/' ./package_generate.spec
    pyinstaller ./package_generate.spec
    
    cp ./dist/package_generate ./package_generate
    ./package_generate -h
    echo "---------------------${new_version}----------------------------"
}


generate_delta_bin() {
    new_version=$2
    echo "-------------------${new_version}------------------------------"
    rm -rf build 
    rm -rf dist
    rm -rf *.spec
    sed -i 's/ToolVersion = "[^"]\+"/ToolVersion = "'"$new_version"'"/' delta_pkg_generate.py

    pyinstaller -F delta_pkg_generate.py -p ./
    sed -i 's/datas=\[\]/datas=\[("manifest","manifest"),("horizon","horizon")\]/' ./delta_pkg_generate.spec
    pyinstaller ./delta_pkg_generate.spec

    cp ./dist/delta_pkg_generate ./delta_pkg_generate
    ./delta_pkg_generate -h
    echo "---------------------${new_version}----------------------------"
}

generate_rsa_bin() {
    new_version=$2
    echo "-------------------${new_version}------------------------------"
    rm -rf build 
    rm -rf dist
    rm -rf *.spec

    pyinstaller -F package_rsa_generate.py -p ./
    pyinstaller ./package_rsa_generate.spec

    cp ./dist/package_rsa_generate ./package_rsa_generate
    ./package_rsa_generate -h
    echo "---------------------${new_version}----------------------------"
}


generate_clean() {
    rm -rf *.spec
}

# 执行脚本逻辑
main() {
    # 解析命令行参数
    while [[ $# -gt 0 ]]; do
        case "$1" in
            -h)
                print_help
                exit 0
                ;;
            -v)
                echo "========================================="
                echo "脚本版本号: version=$2"
                echo "========================================="
                generate_horizon_bin "$@"
                generate_package_bin "$@"
                generate_delta_bin "$@"
                generate_rsa_bin "$@"
                generate_clean "$@"
                echo "生成成功"
                exit 0
                ;;
            *)
                echo "无效的选项: $1"
                print_help
                exit 1
                ;;
        esac
        shift
    done

    # 在这里写入脚本的实际逻辑
}

# 调用主函数
main "$@"







