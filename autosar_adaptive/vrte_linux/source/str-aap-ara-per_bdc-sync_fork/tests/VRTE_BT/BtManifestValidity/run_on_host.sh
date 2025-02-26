#!/bin/bash
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

MAIN_TEST_NAME="BtManifestValidity"

# Root directory of the project
PROJECT_ROOT_DIR=$(git rev-parse --show-toplevel)

# Path to the test (from root and from _build)
TEST_PATH=tests/VRTE_BT/BtManifestValidity

# Output directory where this test stores logs and files
OUT_DIR=${PROJECT_ROOT_DIR}/_build/${TEST_PATH}/

# Base directory where the manifests are located (in subfolders)
MANIFEST_BASE_DIR=${PROJECT_ROOT_DIR}/${TEST_PATH}/manifest/ar_21_11

# Folder where the result junit shall be stored
BT_REPORT_DIR=${PROJECT_ROOT_DIR}/_test_reports/_bt_reports

# Name of the result junit file
RESULT_FILE_NAME=${MAIN_TEST_NAME}.xml

# Path to the dsl file
DSL_FILE_PATH=${PROJECT_ROOT_DIR}/studioartifacts/dsls/STR.ecucfgdsl

# Holds the number of successful/failed tests
TEST_COUNT=0
TEST_COUNT_SUCCESS=0
TEST_COUNT_FAIL=0

# Holds the results of all testcases
RESULT=""

# Store one line of result
function logResult() {
    L_NAME=$1
    L_RESULT=$2
    L_DURATION=$3
    L_MESSAGE=$4

    if [ "${L_RESULT}" = "passed" ]; then
        RESULT+="    <testcase name=\"${L_NAME}\" status=\"run\" result=\"completed\" time=\"${L_DURATION}\" timestamp=\"$(date '+%Y-%M-%dT%H:%M:%S')\" classname=\"${MAIN_TEST_NAME}\"/>\$"
        TEST_COUNT_SUCCESS=$((TEST_COUNT_SUCCESS+1))
    else
        RESULT+="    <testcase name=\"${L_NAME}\" status=\"run\" result=\"failed\" time=\"${L_DURATION}\" timestamp=\"$(date '+%Y-%M-%dT%H:%M:%S')\" classname=\"${MAIN_TEST_NAME}\">\$"
        RESULT+="        <failure message=\"${L_MESSAGE}\" type=\"failure\">${L_MESSAGE}</failure>\$"
        RESULT+="    </testcase>\$"
        TEST_COUNT_FAIL=$((TEST_COUNT_FAIL+1))
    fi
}

# Executes the test
function runTest() {
    T_NAME=$1
    T_MANIFEST=$2
    T_ERRORS=$3

    echo -n "Running test '${T_NAME}'"
    TEST_COUNT=$((TEST_COUNT+1))

    # Check if the folder for the manifests exists
    MANIFEST_FOLDER=${MANIFEST_BASE_DIR}/${T_MANIFEST}
    if [ -d "${MANIFEST_FOLDER}" ]; then
        # Folder exists

        # Create log/output-folder
        T_OUT_DIR=${OUT_DIR}/${T_NAME}
        # Remove directory if exist
        if [ -d "${T_OUT_DIR}" ]; then
            rm -rf "${T_OUT_DIR}"
        fi
        mkdir -p "${T_OUT_DIR}"

        # Parse test scenario name from name by taking the test name before the first underscore
        SCENARIO_NAME=$(echo ${T_NAME} | awk -F _ '{ print $1 }')

        # Name of the logfile for this test
        LOGFILE="${T_OUT_DIR}/${MAIN_TEST_NAME}_${SCENARIO_NAME}.log"

        # run vrte_fs
        START_TIME=$(date +%s.%3N)

        "${VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs" -v -b "${MANIFEST_BASE_DIR}/${T_MANIFEST}" -fp "**.arxml" flatbuffers -dsl "${DSL_FILE_PATH}" -o "${T_OUT_DIR}" > "${LOGFILE}" 2>&1
        VRTE_FS_RESULT=$?

        END_TIME=$(date +%s.%3N)
        DURATION=$(echo "scale=3; ${END_TIME} - ${START_TIME}" | bc)

        if [ ${VRTE_FS_RESULT} -ne 0 ]; then
            # Error is expected!

            # Check whether logfile exists
            if [ ! -f "${LOGFILE}" ]; then
                echo " ... failed: vrte_fs log not found or not accessible"
                logResult ${T_NAME} "failed" ${DURATION} "vrte_fs log not found or not accessible"
            else
                # Check whether errors were passed
                if [ -z "${T_ERRORS}" ]; then
                    echo " ... failed: No errors to check given"
                    logResult ${T_NAME} "failed" ${DURATION} "No errors to check given"
                else
                    # Check for the expected errors
                    error_occurred=0
                    for error in ${T_ERRORS}; do
                        count=$(grep -c "${error}" "${LOGFILE}")
                        if [ "${count}" -eq 0 ]; then
                            error_occurred=1
                            echo " ... failed: The vrte_fs log file doesn't contain ${error}"
                            logResult ${T_NAME} "failed" ${DURATION} "The vrte_fs log file doesn't contain ${error}"
                            break
                        fi
                    done
                    if [ ${error_occurred} -eq 0 ]; then
                        echo " ... passed"
                        logResult ${T_NAME} "passed" ${DURATION} ""
                    fi
                fi
            fi
        else
            # if there is no error then the test failed

            echo " ... failed: vrte_fs did not report an error"
            logResult ${T_NAME} "failed" ${DURATION} "vrte_fs did not report an error"
        fi
    else
        # Folder is missing -> test fail
        echo " ... failed: Manifest folder '${MANIFEST_FOLDER}' not found"

        logResult ${T_NAME} "failed" 0 "Manifest folder '${MANIFEST_FOLDER}' not found"
    fi
}

# Activate conan environment
. "${PROJECT_ROOT_DIR}/activate.sh"

# Execute vrte_fs with the created manifests
runTest "S1_persistencykeyvaluepair_initval_without_datatype" "S1_persistencykeyvaluepair_initval_without_datatype" "VRTE_AS_089"
runTest "S2_persistencykeyvaluepair_datatype_without_initval" "S2_persistencykeyvaluepair_datatype_without_initval" "VRTE_AS_088"
runTest "S3_persistencydatarequiredcomspec_initval_without_datatype" "S3_persistencydatarequiredcomspec_initval_without_datatype" "VRTE_AS_180"
# Scenario 4 is disable due to Defect #38319 (BtManifestValidity Scenario 4 is failing incorrectly)
#runTest "S4_persistencydatarequiredcomspec_datatype_without_initval" "S4_persistencydatarequiredcomspec_datatype_without_initval" ""
runTest "S5_datatype_mismatch_on_same_keyvaluepair" "S5_datatype_mismatch_on_same_keyvaluepair" "VRTE_AS_191"
runTest "S6_same_filename_different_shortnames" "S6_same_filename_different_shortnames" "VRTE_AS_097"

# Generate XML Report
mkdir -p "${BT_REPORT_DIR}"

(
    echo "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
    echo "<testsuites>"
    echo "  <testsuite name=\"${MAIN_TEST_NAME}\" tests=\"${TEST_COUNT}\" failures=\"${TEST_COUNT_FAIL}\" timestamp=\"$(date '+%Y-%M-%dT%H:%M:%S')\">"

    # $ is used as newline-tag in the string. Split the string and output the lines
    IFS="\$"
    for LINE in ${RESULT}; do
        echo "${LINE}"
    done

    echo "  </testsuite>"
    echo "</testsuites>"
) > "${BT_REPORT_DIR}/${RESULT_FILE_NAME}"

# Copy the generated log files into the BT report directory
for LOG_DIR_PATH in ${OUT_DIR}/*; do
    cp ${LOG_DIR_PATH}/*.log ${BT_REPORT_DIR}/
done

# Cleanup test artifacts
rm -rf ${OUT_DIR}/*
