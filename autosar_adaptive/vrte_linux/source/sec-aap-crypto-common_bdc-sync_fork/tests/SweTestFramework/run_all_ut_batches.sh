#!/bin/sh
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************

RESULT_FILE=ut/function-cluster-unittest_reports.txt
logger() {
    echo "${*}"
    echo "${*}" >> $RESULT_FILE
}

# Execute all UTs
# add lib folder to LD_LIBRARY_PATH
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:$(pwd)/../../lib
ALL_TEST_START=$(date +%s)
# UTs are executed in parallel batches with one OS process per batch.
# Each batch of UTs is listed in the files uts1, uts2, ...
# Each batch process is executed in a separate directory and creates
# its own MON.txt files, if run with CTC coverage option. This is needed
# because the access to the MON.txt files is not thead/process save.
# In the end all MON.txt files are concatenated together, see below.
for uts in uts*
do
    # Execute batch of UTs in background.
    echo "Start UTs in batch: $uts"
    # Create and enter the run dir for the batch.
    mkdir -p "ut/${uts}_run"
    cd "ut/${uts}_run"
    # WORKAROUND. We need a *.bin file for one of ur UTs. But we 
    # do not know in which batch it is. So we copy it for now
    # to all folders
    cp ../*.bin .
    # Create symlinks to the *BinUt executable in the run dir.
    # The core UTs script files expect these in the run dir.
    find .. -type f -name "*BinUt" -exec ln -s {} . \;
    # Batch of UTs file name is handed over as first parameter.
    ../../run_ut_batch.sh "${uts}" &
    cd ../..
done

# Wait for all batches of UTs to be finished.
for uts in uts*
do
    while ! test -f "ut/${uts}_run/${uts}_done"
    do
        sleep 1
    done

    # Move all xml reports of the finished uts_run to the ut dir.
    # Note that direct call of "mv" is at least one order of magnitude faster
    # than the "find ut/${uts}_run -name "*.xml" -exec mv {} ut/ \;" command
    # Therefore: As long as we do not have too many files, "mv" can be taken directly
    mv ut/${uts}_run/*.xml ut/
    #find ut/${uts}_run -name "*.xml" -exec mv {} ut/ \;
done
ALL_TEST_END=$(date +%s)
echo ""
logger "unit test execution time before file copying: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""

# Collect reports of all batches of UTs.
for uts in uts*
do
    cat ut/${uts}_run/${uts}_reports >> $RESULT_FILE
    # Create single MON.txt file form the batches.
    if [ -f ut/${uts}_run/MON.txt ]
    then
        cat ut/${uts}_run/MON.txt >> ut/MON.txt
    fi
done

ALL_TEST_END=$(date +%s)
echo ""
logger "Overall unit test execution time: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""
