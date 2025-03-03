#!/bin/sh
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************

RESULT_FILE=VRTE_CT/function-cluster-comptest_reports.txt
logger() {
    echo "${*}"
    echo "${*}" >> $RESULT_FILE
}

# Execute all CTs
# export ecucfg env var
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/ct/dummy_ucms_bin
# add lib folder to LD_LIBRARY_PATH
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:$(pwd)/../../lib
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib/_ct_libs/lib
ALL_TEST_START=$(date +%s)
# CTs are executed in parallel batches with one OS process per batch.
# Each batch of CTs is listed in the files cts1, cts2, ...
for cts in cts*
do
    # Execute batch of CTs in background.
    echo "Start CTs in batch: $cts"
    # Create and enter the run dir for the batch.
    mkdir -p "VRTE_CT/${cts}_run"
    cd "VRTE_CT/${cts}_run"
    # Create symlinks to the *BinUt executable in the run dir.
    # The core CTs script files expect these in the run dir.
    find .. -type f -name "*_CT" -exec ln -s {} . \;
    # Batch of CTs file name is handed over as first parameter.
    ../../run_ct_batch.sh "${cts}" &
    cd ../..
done

# Wait for all batches of CTs to be finished.
for cts in cts*
do
    while ! test -f "VRTE_CT/${cts}_run/${cts}_done"
    do
        sleep 1
    done

    # Move all xml reports of the finished cts_run to the ct dir.
    # Note that direct call of "mv" is at least one order of magnitude faster
    # than the "find ct/${cts}_run -name "*.xml" -exec mv {} ct/ \;" command
    # Therefore: As long as we do not have too many files, "mv" can be taken directly
    mv VRTE_CT/${cts}_run/*.xml VRTE_CT/
done
ALL_TEST_END=$(date +%s)
echo ""
logger "component test execution time before file copying: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""

# Collect reports of all batches of CTs.
for cts in cts*
do
    cat VRTE_CT/${cts}_run/${cts}_reports >> $RESULT_FILE
done

ALL_TEST_END=$(date +%s)
echo ""
logger "Overall component test execution time: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""
