#!/bin/bash

# This script is used to check if the FlatConfigParser and the JSONParser are in sync.
# Compare the output files with i.e. BeyondCompare.
#
# Precondition:
# 1) Activate the define DIA_ENABLE_DBG_TRACE in dia_trace.h
# 2) Rebuild via cmb
# 3) Run the CT
#
# After running the script you will find the files JSONParser.txt and FlatConfigParser.txt
# in your root folder. You can compare both text files with a compare tool of your choice
# e.g. BeyondCompare.
#
# @copyright 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
python ./tools/log_tools/extract_lines.py ./_ct/_test_reports/ct_logs/rb_dm2.log 'EXTFLATCFG' ./JSONParser.txt --switch_snippet 'Data from DoIp_FlatCfg' --output_file2 ./FlatConfigParser.txt
