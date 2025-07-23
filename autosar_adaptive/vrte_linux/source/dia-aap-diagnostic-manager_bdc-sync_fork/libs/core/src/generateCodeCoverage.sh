# \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
#

#!/bin/bash

# set make command
MAKE_COMMAND="make"

# store current directory
cwd=$(pwd)

# change into our build folder (this will not work, if we use an other build directory)
cd build

# build all Google Tests with CodeCoverage
tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_ukernel_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_routines_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_engine_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_doip_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_dynamic_loader_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_props_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_updownload_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_srvhdl_internal_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_security_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_udd_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_ecureset_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_dem_base_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_dem_srvhdl_GTEST"
eval ${tmp_MAKE_COMMAND}

tmp_MAKE_COMMAND=${MAKE_COMMAND}" coverage_dia_coreplugin_command_GTEST"
eval ${tmp_MAKE_COMMAND}

# generate an overall report using generated coverage reports from Tests before
lcov -a coverage_dia_ukernel_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_routines_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_engine_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_doip_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_dynamic_loader_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_props_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_updownload_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_srvhdl_internal_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_security_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_udd_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_ecureset_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_dem_base_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_dem_srvhdl_GTEST_dir.info.cleaned \
     -a coverage_dia_coreplugin_command_GTEST_dir.info.cleaned \
     -o total.info
genhtml -o coverage_all total.info

echo "You can find the coverage report located in: ./build/coverage_all/index.html"

# go back to Start directory
cd ${cwd}
