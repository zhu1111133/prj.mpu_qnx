#!/bin/sh

APP_PATH="/sys/kernel/debug/kutf_tests/dcs/dcs_integration/shader_core_num_count/0"
KUTF_MODULE="kutf"
HOBOT_KUTF_DCS_INTEGRATION_TEST_MODULE="hobot_kutf_dcs_integration_test"

modprobe $KUTF_MODULE
modprobe $HOBOT_KUTF_DCS_INTEGRATION_TEST_MODULE

TEST_RUN=$(cat "$APP_PATH/run")

echo -n "echo"
echo -e "Return Message:\n******RunMessageStart******\n\n$TEST_RUN\n\n******RunMessageEnd******\n"

echo "$TEST_RUN" | grep "KUTF_RESULT_PASS"

rmmod $HOBOT_KUTF_DCS_INTEGRATION_TEST_MODULE
rmmod $KUTF_MODULE