#!/bin/bash
#set -ex
# Test type given as input [bt|ct|ut]
test_type=$1

RED_COLOUR='\033[0;31m' # Red colour for echo
YELLOW_COLOUR='\033[0;33m' # Yellow colour for echo
NO_COLOUR='\033[0m'

# Check that the given test type is one of [bt|ct|ut]
if [ "${test_type}" != "bt" ] && [ "${test_type}" != "ct" ] && [ "${test_type}" != "ut" ]; then
    echo -e "${RED_COLOUR}Test type '${test_type}' not supported (must be one of bt, ct, ut)${NO_COLOUR}"
    exit 1
fi

# Navigate to test reports directory
cd ../_${test_type}/_test_reports

# Check that the test report directory exists
test_report_dir="${PWD}/${test_type}_logs"
if [ -d "${test_report_dir}" ]; then
    cd ${test_report_dir}

    print_failure_message=1

    # Check all the result files in the directory
    for file in $(find . -name "*.xml"); do

        # The test reports may have multiple test suites, each with their own number of failures, so
        # we have to find all of the lines in the xml with "failures=" in it and iterate through them all.
        # We do this with grep and read the lines into an array so that we can iterate line by line.
        readarray failures_lines < <(grep "failures=" ${file})
        total_number_of_failures=0
        total_number_of_xfail=0
        for line in "${failures_lines[@]}"; do
            # Ignore the "testsuites" line - otherwise we get double the actual failure count
            if [[ "$line" == *"testsuites"* ]]; then
                continue
            fi

            # Do bash black magic to extracts the number of failures in each test suite by:
            #   using sed to trim everything before "failures=""
            #   using cut to get the value between the double quotes in the failures attribute
            number_of_failures=$(echo ${line} | sed 's/^.*\(failures=\".*\).*$/\1/' | cut -d \" -f2)

            total_number_of_failures=$(( $total_number_of_failures + $number_of_failures ))
        done

        # Count xfail lines separately, so we know not to report them as unexpected errors
        readarray xfail_lines < <(grep "xfail_" ${file})
        for line in "${xfail_lines[@]}"; do
            total_number_of_xfail=$((total_number_of_xfail+1))
        done

        # If we have one or more failures, print errors
        if [[ "$total_number_of_failures" -gt 0 || "$total_number_of_xfail" -gt 0 ]]; then
            # Only print error message on first failing test, and the failing tests after that
            if [ $print_failure_message == 1 ]; then
                echo -e "${RED_COLOUR}Failing tests found in results:${NO_COLOUR}"
                print_failure_message=0
            fi

            total_number_of_unexpected_failures=$((total_number_of_failures-total_number_of_xfail))
            printout="    ${file}: "
            if [ "$total_number_of_unexpected_failures" -gt 0 ]; then
                printout="${printout}${RED_COLOUR}${total_number_of_unexpected_failures} unexpected failures "
            fi
            if [ "$total_number_of_xfail" -gt 0 ]; then
                printout="${printout}${YELLOW_COLOUR}${total_number_of_xfail} expected failures"
            fi
            printout="${printout}${NO_COLOUR}"

            echo -e "${printout}"
        fi
    done
else
    echo -e "${RED_COLOUR}Directory ${test_report_dir} does not exist${NO_COLOUR}"
    exit 1
fi

# If there were no errors, print success message
echo "All tests executed successfully"
