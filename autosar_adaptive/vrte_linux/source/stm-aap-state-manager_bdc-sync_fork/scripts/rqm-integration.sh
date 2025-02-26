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

# Create list of cpp files.
find tests/VRTE_UT -name "*_UT.cpp" > List_of_cpp.txt

BASE_PATH="$( cd "$( dirname "${BASH_SOURCE[0]}" )/.." >/dev/null 2>&1 && pwd )"
cd $BASE_PATH

# Check that this directory name is present in teamarea.json
if ! grep -q "$(basename $BASE_PATH)" _misc/test-runner/rqmautomation/teamarea.json; then
    echo "ERROR: \"$(basename $BASE_PATH)\" not in _misc/test-runner/rqmautomation/teamarea.json"
    exit 1
fi

# Fix script deliverables
dos2unix ./_misc/test-runner/rqmautomation/rqm_ts_create.py
chmod +x ./_misc/test-runner/rqmautomation/rqm_ts_create.py

# Request password without displaying it.
echo -n "Password for user \"$USER\": " && read -s password

# Start rqm script
./_misc/test-runner/rqmautomation/rqm_ts_create.py $USER $password List_of_cpp.txt
success=$?

# Check log.xml for a possible permission problem.
if grep -q "Permission Denied" _misc/test-runner/rqmautomation/generated_xml/tc_id_log.xml; then
    echo "ERROR: Permission Denied"
    echo ""
    echo "$USER does not have required permission."
    exit 1
fi

exit $success
