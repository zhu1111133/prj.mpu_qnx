#!/bin/sh
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************

RESULT_FILE=ct/function-cluster-comptest_reports.txt
logger() {
    echo "${*}"
    echo "${*}" >> $RESULT_FILE
}

# Execute all UTs
# add lib folder to LD_LIBRARY_PATH
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:$(pwd)/../../lib
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib/_ct_libs/lib
ALL_TEST_START=$(date +%s)
# UTs are executed in parallel batches with one OS process per batch.
# Each batch of UTs is listed in the files uts1, uts2, ...
# Each batch process is executed in a separate directory and creates
# its own MON.txt files, if run with CTC coverage option. This is needed
# because the access to the MON.txt files is not thead/process save.
# In the end all MON.txt files are concatenated together, see below.
for cts in cts*
do
    # Execute batch of UTs in background.
    echo "Start CTs in batch: $cts"
    # Create and enter the run dir for the batch.
    mkdir -p "ct/${cts}_run"
    cd "ct/${cts}_run"
    # Create symlinks to the *BinUt executable in the run dir.
    # The core UTs script files expect these in the run dir.
    find .. -type f -name "gtest*" -exec ln -s {} . \;
    # Batch of UTs file name is handed over as first parameter.
    ../../run_ct_batch.sh "${cts}" &
    cd ../..
done

# Wait for all batches of UTs to be finished.
for cts in cts*
do
    while ! test -f "ct/${cts}_run/${cts}_done"
    do
        sleep 1
    done

    # Move all xml reports of the finished uts_run to the ut dir.
    # Note that direct call of "mv" is at least one order of magnitude faster
    # than the "find ut/${uts}_run -name "*.xml" -exec mv {} ut/ \;" command
    # Therefore: As long as we do not have too many files, "mv" can be taken directly
    mv ct/${cts}_run/*.xml ct/
    #find ut/${uts}_run -name "*.xml" -exec mv {} ut/ \;
done
ALL_TEST_END=$(date +%s)
echo ""
logger "component test execution time before file copying: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""

# Collect reports of all batches of UTs.
for cts in cts*
do
    cat ct/${cts}_run/${cts}_reports >> $RESULT_FILE
    # Create single MON.txt file form the batches.
    if [ -f ct/${cts}_run/MON.txt ]
    then
        cat ct/${cts}_run/MON.txt >> ct/MON.txt
    fi
done

ALL_TEST_END=$(date +%s)
echo ""
logger "Overall component test execution time: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""
