#!/bin/bash

#
# Loop API calls, kill and restart the process during the cycle, repeat 10 time.
# Author: fanxin.wang
# License: 
# Copyright: 

#Set TESTLOGLEVE
export TESTLOGLEVEL=3

# Model TAG
TAG="display_api"

# Import common_log.sh script
source common_log.sh

# Define default valus if possible
WORKDIR="/userdata/"

#######################################
# Desc: help info
# Globals:
#   None
# Arguments:
#   None
# Outputs:
#   None
#######################################
function help_info() {
  params=(
    "-a Loop API calls, init_dev_cfg - start - stop - close"
    "-b Loop API calls, layer_on_id - layer_off_id"
    "-c Loop API calls, set_output_cfg_id - get_output_cfg_id"
    "-d Loop API calls, set_upscaling_cfg_id - get_upscaling_cfg_id"
    "-e Loop API calls, set_channel_cfg_id - get_channel_cfg_id"
    "-f Loop API calls, set_timing_id"
    "-g Loop API calls, set_gamma_cfg_id - get_gamma_cfg_id"
    "-A Loop API calls, set_layer_cfg_id"
    "-B Loop API calls, out_upscale_id"
    "-C Loop API calls, check_video_bufaddr_valid_id - set_video_bufaddr_id - get_display_done_id"
    "-D Loop API calls, check_video_bufaddr_valid_id - set_video_bufaddr_id - get_video_display_done_id"
  )
  for param in "${params[@]}"; do
    test_info "$LINENO $param"
  done
}

#######################################
# Desc: run test type by different input value
# Globals:
#   None
# Arguments:
#   test_type: abcdefg...
# Outputs:
#   None
#######################################

function run_case() {
  test_type=$1
  if [[ -z $1 ]]; then
    test_err "Please provide a test type."
    exit 1
  fi
  if [[ ${test_type} == "a" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_init_dev_start_stop_close &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_init_dev_start_stop_close
    done
  elif [[ ${test_type} == "b" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_layer_on_layer_off_id &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_layer_on_layer_off_id
    done
  elif [[ ${test_type} == "c" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_get_output_cfg_id &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_get_output_cfg_id
    done
  elif [[ ${test_type} == "d" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_get_upscaling_cfg_id &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_get_upscaling_cfg_id
    done
  elif [[ ${test_type} == "e" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_get_channel_cfg_id &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_get_channel_cfg_id
    done
  elif [[ ${test_type} == "f" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_timing_id &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_timing_id
    done
  elif [[ ${test_type} == "g" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_get_gamma_id &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_get_gamma_id
    done
  elif [[ ${test_type} == "A" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_layer_cfg_id &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_set_layer_cfg_id
    done
  elif [[ ${test_type} == "B" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_out_upscale_id &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_out_upscale_id
    done
  elif [[ ${test_type} == "C" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_check_video_bufaddr_valid_id &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_check_video_bufaddr_valid_id
    done
  elif [[ ${test_type} == "D" ]]; then
    for i in `seq 10`; do
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_check_video_bufaddr_valid_id_sync &
      sleep 10
      kill -9 `ps | grep display_api_test | grep -v grep | awk '{print $1}'`
      ${WORKDIR}/display_api_test --gtest_filter=TEST_DISPLAY_API.loop_check_video_bufaddr_valid_id_sync
    done
  fi
}

function main(){
  while getopts "abcdefghABCD" opt; do
    case $opt in
      a)
        run_case "a"
        wait
        ;;
      b)
        run_case "b"
        wait
        ;;
      c)
        run_case "c"
        wait
        ;;
      d)
        run_case "d"
        wait
        ;;
      e)
        run_case "e"
        wait
        ;;
      f)
        run_case "f"
        wait
        ;;
      g)
        run_case "g"
        wait
        ;;
      A)
        run_case "A"
        wait
        ;;
      B)
        run_case "B"
        wait
        ;;
      C)
        run_case "C"
        wait
        ;;
      D)  
        run_case "D"
        wait
        ;;
      h)
        help_info
        wait
        ;;
      ?)
        test_info "you don't choose case to run, exit!!!"
        help_info
        exit 1
        ;;
    esac
  done
}

main "$@"