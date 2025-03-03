#!/bin/bash
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

clear

export LD_LIBRARY_PATH=.:$LD_LIBRARY_PATH
BASE_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null && pwd )"
OUTOUT_DIR=${BASE_DIR}/_build
component_arr=(fgm sm cm eh osm plugin)
declare -A component_map=(["fgm"]=fgm ["sm"]=sm\
                          ["cm"]=cm ["eh"]=eh\
                          ["osm"]=osm ["plugin"]=plugin)

###########################################################################
sub_usage()
{
    echo "Usage: $0 [component_name]..."
    echo " component_name:"
    echo " all - run all components"
    echo " fgm - functiongroupmanager"
    echo " sm  - startupmanager"
    echo " cm  - componentmanager"
    echo " eh  - eventhandler"
    echo " osm - operationalstatemanager"
    echo " plugin - pluginmanager"
    echo " e.g: $0 fgm"
    echo "      $0 fgm cm sm"
}
ut_component_name_arr=()
run_all_flag=1
for i in "$@"; do
    case $i in
        -h|--help)
            sub_usage
            exit 1
        ;;
        *)
            if [[ " ${component_arr[@]} " =~ " ${i} " ]]; then
                ut_component_name_arr+=(${component_map[${i}]})
                run_all_flag=0
            elif [[ "${i}" = "all" ]]; then
                run_all_flag=1
            else
               echo "Error! invalid param or component name '$i'"
               sub_usage
               exit 1
            fi
        ;;
    esac
    shift
done

cd "$OUTOUT_DIR/tests/VRTE_UT"
if [ "$run_all_flag" -eq 1 ];then
    ctest -VV
else
    for component_name in "${ut_component_name_arr[@]}"; do
        ctest -VV -R utest_$component_name
    done
fi

if [ "$?" != "0" ]
then
    exit 1
fi
