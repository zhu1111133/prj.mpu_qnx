function dependon()
{
    #for m in $@
    #do
    #    local path=$(grep -r "/$m/build.sh$" $ROOT_MODULES_PATH)

    #    echo "+++++++++++++++++"
    #    echo "begin to build $m"
    #    $path || exit 1
    #    echo "end build $m"
    #    echo "+++++++++++++++++"
    #done
    #unset m
    echo "depend on '$@'"
}

function buildopt()
{
    if [ -z "$1" ];then
        if [ "$TARGET_BIT" = "32" ]; then
            echo "build all_32"
            all_32
        else
            echo "build all"
            all
        fi
    else
        case $1 in
        all)
            if [ "$TARGET_BIT" = "32" ]; then
                echo "You are using 32bit compiler..."
                echo "Usage: $0 [all_32|clean]"
                exit 1
            fi
            echo "build all"
            all
            ;;
        all_32)
            if [ "$TARGET_BIT" = "64" ]; then
                echo "You are using 64bit compiler..."
                echo "Usage: $0 [all|clean]"
                exit 1
            fi
            echo "build all_32"
            all_32
            ;;
        clean)
            echo "build clean"
            clean
            ;;
        *)
            echo "Usage: $0 [all|all_32|clean]"
            exit 1
            ;;
        esac
    fi
}

function getmodules()
{
    if [ ! -f "$1" ];then
        echo "Error: $1 doesnot a FILE"
        exit 1
    fi
    local mfile="$1"
    local MANIFEST="${TARGET_OUT_DIR}/.${mfile##*/}"
    mkdir -p $TARGET_OUT_DIR

    sort -u $mfile > $MANIFEST

    ## format
    sed -i 's/\\/\//g' $MANIFEST > /dev/null
    sed -i '/^[[:space:]]*$/d' $MANIFEST > /dev/null
    sed -i '/^[[:space:]]*[#]/d' $MANIFEST > /dev/null

    while read line;
    do
        local str=$line
        local firstc=${str:0:1}
        local rpath=${str:1}
        echo "$str, $firstc, $rpath"

        if [ "$firstc" = "-" ];then
            excludes+=" -path $(cd ${ROOT_PATH}/$rpath;pwd) -a -prune -o "
        else
            srcs+=" $(cd ${ROOT_PATH}/$rpath && pwd) "
        fi
    done < $MANIFEST

    echo "find $srcs $excludes -name "build.sh" -print"
    find $srcs $excludes -name "build.sh" -print >> $ROOT_MODULES_PATH || {
        echo "Error: Cmd find result:$?, failed"
        exit 1
    }
    rm -rf $MANIFEST
}

function getdependname() {
    local modules=$1
    for f in $(cat $modules|sort)
    do
        local dirname=${f%/*}
        #dirname=${dirname##*/}
        dirname=${dirname:${#ROOT_PATH}}
        dirname=${dirname:1}
        for line in $(cat $f | grep "^dependon ")
        do
            if [ "$line" != "dependon" ];then
                echo "$dirname:$line" >> $ROOT_XDEPENDX_PATH
            fi
        done
        echo "$dirname" >> $ROOT_XDEPEND_PATH
    done
    unset line
    unset f
}

function check_depends() {
    if [ ! -f $ROOT_XDEPENDX_PATH ];then
        return
    fi
    for line in $(cat $ROOT_XDEPENDX_PATH)
    do
        src=${line%:*}
        dep=${line#*:}
        result=$(grep "^$dep$" $ROOT_XDEPEND_PATH)
        if [ $? -ne 0 ];then
            echo "Error: Cannot find $src dependency $dep"
            exit 1
        fi
    done
    unset line
}

function isleaf() {
    local line
    local leaf=$1
    if [ ! -f $ROOT_XDEPENDX_PATH ];then
        return 0
    fi
    local srcs=$(cat $ROOT_XDEPENDX_PATH)
    if [ -z "$srcs" ];then
        return 0
    fi
    for line in $srcs
    do
        src=${line%:*}
        if [ "$src" = "$leaf" ];then
            return 1
        fi
    done
    
    return 0
}

function delleaf()
{
    local line
    local leaf=$1
    if [ ! -f $ROOT_XDEPENDX_PATH ];then
        return 0
    fi
    local srcs=$(cat $ROOT_XDEPENDX_PATH)
    if [ -z "$srcs" ];then
        return 0
    fi
    for line in $srcs
    do
        local dep=${line#*:}
        if [ "$dep" = "$leaf" ];then
            sed -i "/^${line//\//\\\/}$/d" $ROOT_XDEPENDX_PATH
        fi
    done
}

function generate_build() {
    local line
    local unknown=true
    local modulename=$1
    local action=$2

    if [ ! -f $ROOT_XDEPEND_PATH ];then
        echo "Error: Cannot find $ROOT_XDEPEND_PATH"
        exit 1
    fi
    echo "write to $ROOT_XBUILD_PATH"
    build_srcs=$ROOT_XBUILD_PATH
    echo "#!/bin/bash" >> $build_srcs
    echo "" >> $build_srcs
    echo "export ROOT_XBUILD_SRC_PATH=$ROOT_XBUILD_SRC_PATH" >> $build_srcs

    while ((1==1))
    do
        local srcs=$(cat $ROOT_XDEPEND_PATH)
        if [ -z "$srcs" ];then
            break
        fi
        for line in $srcs
        do
            isleaf $line
            if [ $? -eq 0 ];then
                local dir=$(grep -r "/$line/build.sh$" $ROOT_MODULES_PATH)
                dir=${dir%/*}
                if [ "$modulename" = "all" ];then
                    echo -e "echo \"******************************\"" >> $build_srcs
                    echo -e "echo \"begin to build $line\"" >> $build_srcs
                    echo -e "cd $dir" >> $build_srcs
                    echo -e "./build.sh $action || exit 1" >> $build_srcs
                    echo -e "echo \"end build $line\"" >> $build_srcs
                    echo -e "echo \"******************************\"" >> $build_srcs
                    unknown=false
                else
                    #local dirname=${dir##*/}
                    local dirname=${dir:${#ROOT_PATH}}
                    dirname=${dirname:1}
                    if [ "$dirname" = "$1" ];then
                        echo "if [ \"$dirname\" = \"\$1\" ];then" >> $build_srcs
                        echo -e "\techo \"******************************\"" >> $build_srcs
                        echo -e "\techo \"begin to build $line\"" >> $build_srcs
                        echo -e "\tcd $dir" >> $build_srcs
                        echo -e "\t./build.sh $action || exit 1" >> $build_srcs
                        echo -e "\techo \"end build $line\"" >> $build_srcs
                        echo -e "\techo \"******************************\"" >> $build_srcs
                        echo "fi" >> $build_srcs
                        unknown=false
                    else
                        tmpdirname=$dirname
                        while ((1==1))
                        do
                            result=$(grep "$tmpdirname$" $ROOT_XDEPENDX_PATH)
                            if [ $? -eq 0 ]; then
                                src=${result%:*}
                                if [ "$src" = "$1" ];then
                                    echo -e "echo \"******************************\"" >> $build_srcs
                                    echo -e "echo \"begin to build $line\"" >> $build_srcs
                                    echo -e "cd $dir" >> $build_srcs
                                    echo -e "./build.sh $action || exit 1" >> $build_srcs
                                    echo -e "echo \"end build $line\"" >> $build_srcs
                                    echo -e "echo \"******************************\"" >> $build_srcs
                                    unknown=false
                                    break
                                else
                                    tmpdirname=$src
                                fi
                            else
                                break
                            fi
                        done
                    fi
                fi
                delleaf $line
                sed -i "/^${line//\//\\\/}$/d" $ROOT_XDEPEND_PATH
            else
                if [ "$line" = "$1" ];then
                    tmpdirname=$line
                    while ((1==1))
                    do
                        result=$(grep "^$tmpdirname" $ROOT_XDEPENDX_PATH)
                        if [ $? -eq 0 ]; then
                            local dep=${result#*:}
                            isleaf $dep
                            if [ $? -eq 0 ]; then
                                local dir=$(grep -r "/$dep/build.sh$" $ROOT_MODULES_PATH)
                                dir=${dir%/*}
                                echo -e "echo \"******************************\"" >> $build_srcs
                                echo -e "echo \"begin to build $dep\"" >> $build_srcs
                                echo -e "cd $dir" >> $build_srcs
                                echo -e "./build.sh $action || exit 1" >> $build_srcs
                                echo -e "echo \"end build $dep\"" >> $build_srcs
                                echo -e "echo \"******************************\"" >> $build_srcs
                                unknown=false
                            
                                delleaf $dep
                                sed -i "/^${dep//\//\\\/}$/d" $ROOT_XDEPEND_PATH
                                break
                            else
                                tmpdirname=$dep
                            fi
                        else
                            break
                        fi
                    done
                fi
            fi
        done
    done

    if $unknown ;then
        echo "Unknown module: $1"
        return 1
    fi
}

