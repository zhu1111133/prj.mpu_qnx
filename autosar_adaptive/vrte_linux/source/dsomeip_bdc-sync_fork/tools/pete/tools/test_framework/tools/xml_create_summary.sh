#!/bin/bash

#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************

# TODO: rewrite this in Python (e.g. use junitparser).

#####################################################################################################################
# xml_create_summary.sh
# ----------------------------------------------------------
# Creates a summary from xml test report(s). The summary is printed out to the console and to a log file
#
# Arguments:
# 1     the array of xml files which shall be summarised
# 2     the path to the summary log file
#####################################################################################################################

#####################################################################################################################
# check_xml()
# ----------------------------------------------------------
# Funtion to check a single xml file
#
# Arguments:
# 1     the xml file to be checked
# 2     the path to the summary log file
#####################################################################################################################
check_xml()
{
    # Prepare local variables
    local line=0   
    local number_of_testcases_run=0
    local number_of_testcase_failures=0
    local number_of_testcase_passes=0
    local time_of_test
    local failure_cnt=0
    test_class_name=""    
    # Tabs for the output
    local SINGLETAB='   '
    local DOUBLETAB='       '
    
    # Start border of test
    echo "----------------------------------------------------------------------------------------------------------------------" | tee -a $2 2>/dev/null
            
    # Check if xml file exists  
    invalid_str='INVALID_XML'  
    if [[ "$1" == *"$invalid_str"* ]]; then
        # XML file does not exist, inform user
        file_name=$1
        local test_class_name=${file_name%%"|"*}
        echo "${bold_start}TEST-CLASS:${bold_stop} $test_class_name  -  XML FILE DOES NOT EXIST! TEST TIMED OUT?" | tee -a $2 2>/dev/null
    else    
        # Go through the provided xml file line by line
        while IFS= read -r line; do
            
            # Get the amount of test cases and failures
            if [[ "${line}" =~ .*"<testsuites ".* ]]; then
                get_xml_attribute_value "${line[@]}" "timestamp"
                # time_of_test=$get_xml_attribute_value_output
                time_of_test=$(echo $get_xml_attribute_value_output | tr "T" " " )
                
            # Get the amount of test cases and failures
            elif [[ "${line}" =~ .*"<testsuite name=".* ]]; then
                # Get the number of total and failed tests 
                get_xml_attribute_value "${line[@]}" "tests"
                number_of_testcases_run=$get_xml_attribute_value_output
                get_xml_attribute_value "${line[@]}" "failures"
                number_of_testcase_failures=$get_xml_attribute_value_output
                # Evaluate the number of passed tests
                number_of_testcase_passes=$(($number_of_testcases_run-$number_of_testcase_failures))
                
                # Get the test name from the xml file
                tmp=${1%.xml}
                test_name=$(echo ${tmp##*/})
                # Get the test class name
                get_xml_attribute_value "${line[@]}" "name"       
                test_class_name=$get_xml_attribute_value_output
                # Print out a header with the test class name (and test name), and the pass rate
                echo "${bold_start}TEST-CLASS:${bold_stop} $test_class_name ($test_name)  -  $number_of_testcase_passes/$number_of_testcases_run test cases passed  -  time of test run: $time_of_test" | tee -a $2 2>/dev/null            
                        
            # Get test cases that are NOT empty elements
            elif [[ "${line}" =~ .*"<testcase name=".* ]] &&  [[ ! "${line}" =~ .*" />".* ]]; then
                # Get the test case name       
                test_case_name=""            
                get_xml_attribute_value "${line[@]}" "name"
                test_case_name="$get_xml_attribute_value_output"
            
                # Get the failure message
                get_xml_failure_message $1
                
                # Check that the failure message is not empty
                if [ "$test_case_failure" != "" ]; then
                    echo
                    # Check if this is the first test case that has failed
                    if [ $failure_cnt -eq 0 ]; then
                        # If so, print out a header for the failure:
                        echo "${SINGLETAB}${bold_start}FAILED TEST CASES:${bold_stop}" | tee -a $2 2>/dev/null
                        echo "${SINGLETAB}------------------"
                        echo
                        ((failure_cnt++))
                    fi
                    # Print the test case name and the failure message
                    echo "${DOUBLETAB}${bold_start}TEST-CASE:${bold_stop} $test_case_name" | tee -a $2 2>/dev/null
                    echo "${DOUBLETAB}${bold_start}MESSAGE:${bold_stop} $test_case_failure" | tee -a $2 2>/dev/null
                fi
            fi
            
        done < $1
    
    fi
            echo "----------------------------------------------------------------------------------------------------------------------" | tee -a $2 2>/dev/null
            echo
}

#####################################################################################################################
# get_xml_failure_message()
# ----------------------------------------------------------
# Function to extract the failure message of a test case
#
# Arguments:
# 1     the name of the test case in which the failure occured
#
# Outputs:
# 'test_case_failure'       the failure message
#####################################################################################################################
get_xml_failure_message()
{
    # Empty the string for the failure message
    test_case_failure=""
    # Provide the query for 'xpath' function
    local query_1='string(//testsuite/testcase[@name="'
    local query_2='"]/failure[@message]/@*)'
    local query=$query_1$test_case_name$query_2
    # Get the failure message from the xml
    test_case_failure=$(xmllint --xpath $query $1)
}

#####################################################################################################################
# get_xml_attribute_value()
# ----------------------------------------------------------
# Function to extract an attribute value
#
# Arguments:
# 1     the line of the xml-file in which the attribute is located
# 2     the name of the attribute
#
# Outputs:
# 'get_xml_attribute_value_output'      The value of the given xml attribute
#####################################################################################################################
get_xml_attribute_value()
{    
    # The line is passed
    local words=( $1 ) 
    local xml_attribute_name=$2
    local word 
    xml_attribute_name_len=${#xml_attribute_name}
    
    get_xml_attribute_value_output=""
    
    for word in ${words[@]}; do
        if [ "${word:0:xml_attribute_name_len}" == "$xml_attribute_name" ]; then    
            get_xml_attribute_value_output=$( echo "$word" | cut --delimiter='"' --fields=2 )
        fi
    done
}

#####################################################################################################################
# main()
#####################################################################################################################

# Get first argument
log_summary=$1
echo ""
# If we output to the terminal, do some formatting
if [ "$log_summary" == "/dev/null" ]; then
    # Options to print text bold
    bold_start=$(tput bold)
    bold_stop=$(tput sgr0)
fi

shift

# Get second argument --> the xml file array
xml_test_results_array=("$@")

# Print the header of the summary
echo "======================================================================================================================" | tee $log_summary 2>/dev/null 
echo "
${bold_start}TEST SUMMARY:${bold_stop}
 " | tee -a $log_summary 2>/dev/null 
    # Go through the array of xml test reports
    for xml_test_result in ${xml_test_results_array[@]}; do
        # check_single xml file
        check_xml "${xml_test_result}" $log_summary
    done
 
# Print the footer of the summary
echo "======================================================================================================================


" | tee -a $log_summary 2>/dev/null 

#####################################################################################################################
