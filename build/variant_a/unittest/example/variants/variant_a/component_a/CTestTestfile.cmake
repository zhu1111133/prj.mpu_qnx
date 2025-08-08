# CMake generated Testfile for 
# Source directory: /home/tao6hc/git_repo/mpc4/prj.mpu_qnx/unittest/example/variants/variant_a/component_a
# Build directory: /home/tao6hc/git_repo/mpc4/prj.mpu_qnx/build/variant_a/unittest/example/variants/variant_a/component_a
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[component_a_example]=] "/home/tao6hc/.local/lib/python3.10/site-packages/cmake/data/bin/cmake" "-Dexecutable=/home/tao6hc/git_repo/mpc4/prj.mpu_qnx/build/variant_a/bin/component_a_example" "-Dtestname=" "-DgtestXmlDir=/home/tao6hc/git_repo/mpc4/prj.mpu_qnx/build/variant_a/../test_output/component_a_example/component_a_example.xml" "-P" "/home/tao6hc/.conan/data/sofa_quality/0.0.2/sofa/testing/package/ce471e962abee8269323c481ec2dba277b87fc3b/cmake/../configs/gtest/unittestrunner.cmake")
set_tests_properties([=[component_a_example]=] PROPERTIES  LABELS "GTEST_GENERIC" WORKING_DIRECTORY "/home/tao6hc/git_repo/mpc4/prj.mpu_qnx/build/variant_a" _BACKTRACE_TRIPLES "/home/tao6hc/.conan/data/sofa_quality/0.0.2/sofa/testing/package/ce471e962abee8269323c481ec2dba277b87fc3b/cmake/modules/functions.cmake;118;add_test;/home/tao6hc/git_repo/mpc4/prj.mpu_qnx/unittest/example/variants/variant_a/component_a/CMakeLists.txt;3;add_gtest;/home/tao6hc/git_repo/mpc4/prj.mpu_qnx/unittest/example/variants/variant_a/component_a/CMakeLists.txt;0;")
