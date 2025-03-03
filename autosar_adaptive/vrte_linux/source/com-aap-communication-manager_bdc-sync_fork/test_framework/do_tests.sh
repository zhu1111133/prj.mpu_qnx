#!/bin/bash

#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************

#####################################################################################################################
# do_tests.sh
# ----------------------------------------------------------
# Script that is used to execute the test(s)
# 
# Arguments:
# h         Display help message
# t $HW     $HW = target hardware
# p $VAR    VAR = 1 :Purge all "unnecessary" VRTE binaries from the target (cleans up space)
# v $ARG    $ARG = verbose output
#
#####################################################################################################################

#####################################################################################################################
# show_help()
# ----------------------------------------------------------
# Displays the options the user has in this script
#####################################################################################################################
show_help()
{
    echo "Run tests

Usage: ${0##*/} {options} {build_operation}

Options are:
    -h              Display this help message and exit  
    -x <HW>         HW = Target hardware. Possibilities:
                    HW = vm_x86_64
                    HW = xavier (runs aarch64 binaries)
                    HW = vcup (runs aarch64 binaries)
    -p <VAR>        Purge all "unnecessary" VRTE binaries from the target (cleans up space)
                    VAR != 1 (do not purge)
                    VAR = 1 (purge)
    -v              Make the output verbose  
    -c              Collect runtime logs
                    Support: BTs, BTs_DSOMEIP tests
    
Necessary options:
    <ARRAY>         Array containing the names of the tests that shall be executed
"
    exit 0
}

#####################################################################################################################
# setup_global_vars()
# ----------------------------------------------------------
# Sets up all necessary variables and paths which are to be used
#####################################################################################################################
setup_global_vars()
{
    # Current directory
    CUR_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null 2>&1 && pwd )"
    # Path to the test framework configuration file
    test_framework_cfg_dir="$CUR_DIR/.."
    . $test_framework_cfg_dir/test_framework_cfg.sh 
    # Call the framework configuration
    TestframeworkCFG_PRJ_setup_variables
    TestframeworkCFG_GEN_load_network_cfg
    START_SCAPY=false
    # Flag to print out 'verbose' --> 0
    verbose=0    
    # Setting that qemu shall be run as daemon
    qemu_daemonised=1
    # Setting the content of INVALID_STR
    INVALID_STR='INVALID_XML'

    # Check if xmllint is installed and if not, install it
    COMMONTOOLS_check_if_tool_installed "xmllint"
    # Check if expect is installed and if not, install it
    COMMONTOOLS_check_if_tool_installed "expect"

    # Variable to purge all "unnecessary" VRTE binaries from the target (cleans up space)
    purge_other_vrte_bins=0

    # Name of the test execution script
    target_test_execution_script="test_execution.sh"

    # Default collect log flag
    logcollect=false
}

#####################################################################################################################
# check_parameters()
# ----------------------------------------------------------
# Makes sure that the selected parameters by the user are correct
#####################################################################################################################
check_parameters()
{
    # Check if selected hardware is valid
    COMMONTOOLS_search_and_set_hw $target_hw
    if [ $? -ne 0 ]; then
        COMMONTOOLS_error_exit "Selected Hardware \"$target_hw\" is not supported!"
    fi

    # Re-initialise the folders
    TestframeworkCFG_GEN_setup_BuildAndInstall_folders
    # Get all test type folders
    TestframeworkCFG_PRJ_setup_Test_folders
}

#####################################################################################################################
# run_tests()
# ----------------------------------------------------------
# Loops through the test-array and runs every test for itself calling the 'run_single_test' function.
# At the end, it creates a log file which summarises the tests
#####################################################################################################################
run_tests()
{
    # Create folder for test output
    mkdir -p $test_install_foldername
    
    # Remote System IP/port
    remote_port="22"
    # The user on the remote system - will always be root:
    remote_user="root"    

    # Path to the log file containing the summary of the test (log file contains current target OS, HW, date and time)
    NOW=$(date +"%m%d%Y"_"%H%M")
    test_summary_name="testsummary_"${target_os,,}"_"$target_hw"_"$NOW
    test_summary_folder=$test_logs_foldername/$test_summary_name
    mkdir -p $test_summary_folder
    test_summary_file=$test_summary_folder/$test_summary_name".log"

    # Loop through the test-array
    for test_name in ${test_array[@]}; do
        # Run the test
        run_single_test $test_name
    done

    # Create the test summary file from the xml test reports    
    $xml_create_summary_filename $test_summary_file "${xml_test_results_array[@]}" > /dev/null
    # Print out the test summary just to the terminal
    $xml_create_summary_filename "/dev/null" "${xml_test_results_array[@]}"

    # Copy all xml files into summary folder
    for cur_xml_file in ${xml_test_results_array[@]}; do
        if ! [[ "$cur_xml_file" == *"$INVALID_STR"* ]]; then
            mv -f "$cur_xml_file" "$test_summary_folder"
        fi
    done
}

#####################################################################################################################
# scapy_int_test()
# -------------------------------------------------------------------------------------------------------------------
# Is this a scapy integration test?
#
# Arguments:
# 1     the test name
# Returns:
# true  if there is a scapy folder
# false if there is no scapy folder
#####################################################################################################################
scapy_int_test()
{
    cur_test=$1
    local dir=$(ls "$(pwd)/tests/$cur_test_type/$cur_test")
    local ret=false

    for folder in $dir; do
        if [[ "$folder" == "scapy" ]]; then
            ret=true
        fi
    done
    $ret
}

#####################################################################################################################
# run_single_test()
# ----------------------------------------------------------
# Function which runs the tests: relevant files are prepared, target(s) is started, files get deployed and the 
# test is executed
#
# Arguments:
# 1     the test that shall be executed
#####################################################################################################################
run_single_test()
{
    # Get the test-name from the function-argument
    cur_test=$1

    # Delete all arrays
    clean_arrays

    local cp_source=""
    local cur_test_type_identified=0

    # Check what type of test is being used:
    for cur_test_type_arr in ${test_type_folder_array[@]}; do
        if [ -d $test_installation_folder/$cur_test_type_arr/$cur_test ]; then
            cur_test_type=$cur_test_type_arr
            cp_source=$test_installation_folder/$cur_test_type/$cur_test"/bin/."
            ((cur_test_type_identified++))
        fi
        if [ $cur_test_type_identified -gt 1 ]; then 
            COMMONTOOLS_error_return "Conflicting test types for $cur_test! Specified as $cur_test_type and $cur_test_type_arr ! Skipping ..." | tee -a $testrun_logfile 
            return 255
        fi
    done

    # Destination folder
    local test_folder=$(readlink -f "$test_install_foldername/$cur_test")
    rm -rf $test_folder
    mkdir -p $test_folder

    # Create log file for test-run
    testrun_logfile=$test_folder/run_$cur_test.log

    echo "----------------------------------------------------------------------------------------------------------------------" | tee $testrun_logfile    
    echo " Running $cur_test" | tee -a $testrun_logfile    
    echo $'----------------------------------------------------------------------------------------------------------------------\n' | tee -a $testrun_logfile    

    # Check if the test has been built
    if [ ! -d "$cp_source" ]; then
        COMMONTOOLS_error_return "Test $cur_test has not been built! Skipping ..." | tee -a $testrun_logfile 
        return 255
    fi

    # Copy the relevant test files
    cp -R $cp_source $test_folder

    # Check if copying worked
    if [ $? -ne 0 ]; then
        COMMONTOOLS_error_exit "Could not copy binaries!" 
    fi

    # Get the number of machines which are needed for this particular test from the number of FSx folders
    number_machines=$(ls -l $test_folder/ | grep -c ^d)

    START_SCAPY=false
    if scapy_int_test "$cur_test"; then
        if [ "$do_scapy_tests" = "false" ]; then
            echo "ERROR: Scapy tests cannot be run (do_scapy_tests=false in test_framework/test_framework_cfg_general.sh)"
            exit 1
        fi
        echo "Scapy integration test - specific behavior used."
        START_SCAPY=true

        local machine_cnt
        for((machine_cnt=0; machine_cnt<$number_machines; machine_cnt++))
        do
            # start the targets
            start_scapy_targets "$machine_cnt"            
            # deploy the files
            deploy_files_to_machine "$machine_cnt"
            # start the test
            start_scapy_test "$machine_cnt"
        done
    else
        # start the targets
        start_targets
        # deploy the files
        cur_machine_cnt=0
        # Go through all the IPs of the VMs that were started
        for id in ${id_array[@]}; do
            deploy_files_to_machine "$cur_machine_cnt"
            # Increment the counter for the number of machines
            ((cur_machine_cnt++))
        done
        # start the test
        start_test
    fi
}

#####################################################################################################################
# clean_arrays()
# ----------------------------------------------------------
# Deletes all arrays so nothing from previously run tests is included
#####################################################################################################################
clean_arrays()
{       
    # IP address of the machine (when using vcup HW, all the IPs are the same, on a VM they will differentiate)
    unset ip_array 
    # ID of the machine (last 2 digits of the $ip_array )
    unset id_array 
    # Location of the testapplications
    unset target_testapps_folder
    # Location of the log files
    unset target_logs_folder
    # PIDs of the SSH connections
    unset ssh_pid_array
    # PIDs of the expect scripts
    unset expect_script_pid
    # Test app folders
    unset testapps_folder_array
}

#####################################################################################################################
# deploy_files_to_machine()
# ----------------------------------------------------------
# Deploys the files to the virtual machines to a single machine
#####################################################################################################################
deploy_files_to_machine()
{
    local cur_machine_cnt=${1:-0}
    local retVal_startup_script=0

    id=${id_array[$cur_machine_cnt]}

    # Set the folder in which the files for this machine are located
    for d in "$test_folder"/"$machine_names$((cur_machine_cnt+1))"**/; do 
        testapps_folder="$d";
        break
    done

    if [ $testapps_folder == "" ]; then
        exit_script "Could not find deploy-folder for test applications"
    fi

    # Create the script which will start the test
    setup_start_test_scripts

    # Is the target a VM? Copy to NFS
    if [ "$target_type" == "$target_type_VM" ]; then
        TestframeworkCFG_GEN_setup_QEMU
        echo "testapps_folder: $testapps_folder"
        echo "vm_share_testapps_host: $vm_share_testapps_host"
        # Copy the test files to the remote target
        rm -rf $vm_share_testapps_host
        cp -R $testapps_folder/. $vm_share_testapps_host
        cp $CUR_DIR/wait_4_file.sh $vm_share_testapps_host
        # Remove the test_apps
        find $vm_share_testapps_host -type f -name "$target_test_execution_script" -exec rm {} \;
        # Make the apps runnable
        find $vm_share_testapps_host/. -type f -exec chmod 777 {} \;
        rm -rf $vm_share_logs_host
        mkdir -p $vm_share_logs_host
        # Check if ecucfg files were generated
        TestframeworkCFG_GEN_setup_ECUCFG_folder $cur_test $cur_test_type
        ecucfg_folder_cur_test_cur_machine=$ecucfg_folder_cur_test
        # Only needed if creating seperate files for machines
        # ecucfg_folder_cur_test_cur_machine=$ecucfg_folder_cur_test"/FS$((cur_machine_cnt+1))"
        if [ -d $ecucfg_folder_cur_test_cur_machine ]; then 
            # If the ecucfg files were generated, copy them to the machine
            mkdir -p $vm_share_vrte_ecucfg
            cp -R $ecucfg_folder_cur_test_cur_machine/* $vm_share_vrte_ecucfg
        fi
    elif [ "$target_type" == "$target_type_HW" ]; then  
        # Check if we can ping the target
        local cur_ip_address=${realhw_ip_array[$cur_machine_cnt]}
        # Deploy to HW target
        $deploy_to_target_filename -x $target_hw -f $testapps_folder -i $cur_ip_address -m $cur_machine_cnt -p $purge_other_vrte_bins
    else
        echo "Other target type"
    fi
            
    if [ $? -ne 0 ]; then
        # If an error occured, give out a message and return with a value != 0
        exit_script "Could not copy test files!"
    fi

    # Add to array of testapp folders
    testapps_folder_array+=($testapps_folder)
}

#####################################################################################################################
# start_scapy_targets()
# ----------------------------------------------------------
# Starts targets needed for a single Scapy test
#####################################################################################################################
start_scapy_targets()
{
    local machine_cnt=${1:-0}

    if [ "$target_type" == "$target_type_VM" ]; then
        # Setup folders and variables for QEMU
        TestframeworkCFG_GEN_setup_QEMU
        for((i=0; i<$number_machines; i++))
        do
            # The locations on the VM are all the same
            target_testapps_folder+=($vm_share_remote_testapps)
            target_logs_folder+=($vm_share_remote_logs)            
        done

        # Start the virtual machines
        if [ $verbose -ne 0 ]; then
            $qemu_start_filename -d $qemu_daemonised -p -s $machine_cnt -v 
        else
            $qemu_start_filename -d $qemu_daemonised -p -s $machine_cnt
        fi
        
        if [ $? -ne 0 ]; then
            COMMONTOOLS_error_exit "Could not start VMs"
        fi
        
        # Parse the IPs and IDs from the output of qemu-start.sh
        while IFS= read -r line; do
            # The IPs for "deploying" and "pinging" a VM are the same
            ip_array+=( "$line" )
            id_array+=( "${line##*.}" )
        done < $ip_array_logfile 
        # Remove the output file from "qemu-start.sh"
        rm -rf $ip_array_logfile
    else
        echo "Machine not started: only QEMU VM targets currently supported in Scapy test!"
    fi
}

#####################################################################################################################
# start_targets()
# ----------------------------------------------------------
# Starts however many targets are needed for the single test
#####################################################################################################################
start_targets()
{
    if [ "$target_type" == "$target_type_HW" ]; then
        # Set up the HW (IP, paths etc.)
        TestframeworkCFG_GEN_setup_RealHW
        # build the ip arrays and set the hw folders
        for((i=0; i<$number_machines; i++))
        do
            # The IPs for "deploying" and "pinging" on the target can be different from another
            ip_array+=(${realhw_ip_array[$i]})
            id_array+=(${realhw_id_array[$i]})
            # The locations on the real target hardware are different, depending on the machine
            target_testapps_folder+=(${realhw_remote_appsfolder[$i]})
            target_logs_folder+=(${realhw_remote_logsfolder[$i]})
        done

    elif [ "$target_type" == "$target_type_VM" ]; then
        # Setup folders and variables for QEMU
        TestframeworkCFG_GEN_setup_QEMU
        for((i=0; i<$number_machines; i++))
        do
            # The locations on the VM are all the same
            target_testapps_folder+=($vm_share_remote_testapps)
            target_logs_folder+=($vm_share_remote_logs)            
        done
       
        # Start the virtual machines
        if [ $verbose -ne 0 ]; then
            $qemu_start_filename -d $qemu_daemonised -p -n $number_machines -v 
        else
            $qemu_start_filename -d $qemu_daemonised -p -n $number_machines
        fi
        
        if [ $? -ne 0 ]; then
            COMMONTOOLS_error_exit "Could not start VMs"
        fi
        
        # Parse the IPs and IDs from the output of qemu-start.sh
        while IFS= read -r line; do
            # The IPs for "deploying" and "pinging" a VM are the same
            ip_array+=( "$line" )
            id_array+=( "${line##*.}" )
        done < $ip_array_logfile 
        # Remove the output file from "qemu-start.sh"
        rm -rf $ip_array_logfile
    fi
}

#####################################################################################################################
# setup_start_test_scripts()
# ----------------------------------------------------------
# Dynamically creates a "test-script" which is used to execute the tests
#####################################################################################################################
setup_start_test_scripts()
{
    # contains the current vsomeip gateway configuration path(vm/hw)
    local current_remote_testapps_vsomeip_cfg
    local echo_str="$machine_names$((cur_machine_cnt+1)):"
    someip_gw_name=""
    wait_apps_string="STARTING TEST APPLICATIONS"
    # Get all applications for this test
    local complete_apps_list=$(ls -p $testapps_folder | grep -v /)
    
    local current_target_logs_folder

    # Name of the google test application
    google_test_exename=""

    # Delete any previously created test_setup scripts
    rm -rf $testapps_folder/$target_test_execution_script
    
    # Get all names of the user applications (without the someip_domain_gateway)
    local apps_list
    
    for app_name in ${complete_apps_list[@]}; do
        if [[ "${app_name}" =~ .*"someip_domain_gateway".* ]]; then
            # Found the someip_domain_gateway, store in a different variable
            someip_gw_name=$app_name
        elif [[ "${app_name}" =~ .*"$main_test_exename".* ]]; then
            google_test_exename=$app_name     
            remote_address_gtest_target="${ip_array[$cur_machine_cnt]}"
        elif [ "$app_name" != "$target_test_execution_script" ] && [ "$app_name" != "start_someip_gateway.sh" ]; then
            # Add the application to a list
            apps_list+=("$app_name")
        fi
    done

    # Set the right paths(vm/hw)
    if [ "$target_type" == "$target_type_HW" ]; then  
        # Add all applications to "started_apps_array" --> needed for killing the processes when the test has ended
        started_apps_array+=(${apps_list[@]} $someip_gw_name $google_test_exename)
        # Reinitialise the hw file system
        TestframeworkCFG_GEN_setup_RealHW         
        # Set the paths --> different for each machine
        ld_lib_path="${realhw_ld_lib_path[$cur_machine_cnt]}"
        path_path="${realhw_path_path[$cur_machine_cnt]}"
        current_remote_testapps_vsomeip_cfg="${realhw_vsomeip_cfg[$cur_machine_cnt]}"
        # Temporary log files (stored on target) --> different for each machine
        current_target_logs_folder="${target_logs_folder[$cur_machine_cnt]}"
    else
        # Set the paths --> the same for each machine
        ld_lib_path="$vm_share_remote_vrte_libs"
        path_path="$vm_share_remote_vrte_bins:$vm_share_remote_testapps"
        current_remote_testapps_vsomeip_cfg="$vm_share_remote_testapps_vsomeip_cfg"
        # Temporary log files --> the same for each machine
        current_target_logs_folder="$target_logs_folder"   
    fi

    # Check that the types for integration and system tests are set
    COMMONTOOLS_check_if_variable_set "dsomeip_integration_test_type"   
    COMMONTOOLS_check_if_variable_set "integration_test_type"
    COMMONTOOLS_check_if_variable_set "system_test_type"
    COMMONTOOLS_check_if_variable_set "unit_test_type"


    local cur_remote_address="$remote_user@${ip_array[$cur_machine_cnt]}"

    # Create the test script
    cat > $testapps_folder/$target_test_execution_script << EOF
#!/usr/bin/expect -f 

set timeout $test_execution_timeout

spawn ssh -p "$remote_port" "$cur_remote_address"

sleep 2

puts "==============================================="
puts "$echo_str $start_pf_apps_string"
puts "==============================================="

send "export PATH=\\\$PATH:$path_path \r"
send "export LD_LIBRARY_PATH=\\\$LD_LIBRARY_PATH:$ld_lib_path \r"

EOF

    # Check if we are running a unit test --> no setup script necessary
    if [ $cur_test_type == "$integration_test_type" ] \
        || [ $cur_test_type == "$dsomeip_integration_test_type" ] \
        || [ $cur_test_type == "$system_test_type" ]
    then
        # Dynamically create test setup script
        COMMONTOOLS_scan_cfg_file "startup_cfg"
    
    fi

    # Add the applications to the test script:
    echo 'puts "==========================================="
puts '"\"$wait_apps_string\""'
puts "==========================================="' >> $testapps_folder/$target_test_execution_script

    
    #Set the name of the xml test report
    xml_runlog=$target_logs_folder/$cur_test".xml"

    # Add user applications to the end of the script. Add xml output to unit & component tests.
    for app_name in ${apps_list[@]}; do
        if [ "$cur_test_type" == "$unit_test_type" ] || [ "$cur_test_type" == "$component_test_type" ] ; then
            if [ "$app_name" == "GeneratorTemplates_CT" ] ; then
                echo "send \"arapipcd & \r\"" >>  $testapps_folder/$target_test_execution_script
                echo "send \"someip_domain_gateway & \r\"" >>  $testapps_folder/$target_test_execution_script
            elif [ "$app_name" == "ConfigReader_CT" ] ; then
            	echo "send \"export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc \r\"" >> $testapps_folder/$target_test_execution_script
            	echo "send \"mkdir -p /opt/vrte/etc/ar-20-11 && chmod 777 /opt/vrte/etc/ar-20-11 \r\"" >> $testapps_folder/$target_test_execution_script
            	echo "send \"cp /opt/testapps/ecucfg/COM_nodeData.ecucfg /opt/vrte/etc/ar-20-11/ \r\"" >> $testapps_folder/$target_test_execution_script
            fi
            echo "puts \"$echo_str Starting test application $app_name\"
send \"$app_name --gtest_output=xml:$xml_runlog & \r\"" >> $testapps_folder/$target_test_execution_script
        else
            echo "puts \"$echo_str Starting test application $app_name\"
send \"($app_name 2>&1 | tee $target_logs_folder/app.log) & \r\"" >> $testapps_folder/$target_test_execution_script
        fi
    done
    
    # Check if the main google test file has been found
    if [ "$google_test_exename" != "" ]; then        


        echo "sleep 4
puts \"===========================================\"
puts \"$echo_str STARTING MAIN GOOGLE-TEST APPLICATION\"
puts \"===========================================\"

# Start google test application
send \"($google_test_exename --gtest_output=xml:$xml_runlog 2>&1 | tee $target_logs_folder/app.log) & \r \"
expect \"Global test environment tear-down\"
sleep 10
send \"exit \r\"" >> $testapps_folder/$target_test_execution_script
    else
        echo "expect \"Wait here for a while\"" >> $testapps_folder/$target_test_execution_script
    fi

    # Make the script executable
    chmod +x $testapps_folder/$target_test_execution_script
}

#####################################################################################################################
# start_scapy_test()
# ----------------------------------------------------------
# Starts the test-script on the target as well as a Docker container with a corresponding Scapy script.
# Checks if the tests are done, then evaluates and cleans up the test.
#####################################################################################################################
start_scapy_test()
{
    local array_cnter=${1:-0}
    local number_other_machines=0
    local main_test_exe=-1
    local qemu_log_folder="/export/vm/qnx_vm_x86_64/machines/$id/share/logs"
    
    rm -rf "${qemu_log_folder}"/*.log
    
    if [ "$remote_address_gtest_target" != "${ip_array[$array_cnter]}" ]; then 
        (${testapps_folder_array[$array_cnter]}/$target_test_execution_script & expect_script_pid+=($!)) | tee -a $testrun_logfile &
        ((number_other_machines++))
    else
        main_test_exe=$array_cnter
    fi

    local test_timeout_cnt=0

    # Wait for the test-setup scripts on all started machines to finish
    if [ $number_other_machines -gt "1" ]; then
        while [ $(grep -oa "$wait_apps_string" $testrun_logfile | wc -l) -ne $number_other_machines ] > /dev/null
        do
            sleep 1s
            if [ $test_timeout_cnt -gt $test_setup_timeout ]; then
                evaluate_test
                COMMONTOOLS_error_return "TEST SETUP TIMED OUT!"
                return 255
            fi
            ((test_timeout_cnt++))
        done
    fi

    # If we have a main_test_exe, start it now
    if [ "$main_test_exe" -ne "-1" ]; then
        # Only wait if there is more than one exe
        if [ "$array_cnter" -gt "1" ]; then
            sleep 4s
        fi
        (${testapps_folder_array[$main_test_exe]}/$target_test_execution_script & expect_script_pid+=($!)) | tee -a $testrun_logfile &
    fi

    echo "Starting scapy..."

    echo "test_folder: $test_folder"

    local fs_index
    fs_index=$(($array_cnter+1))
    cur_test_source_location="$(pwd)/tests/$cur_test_type"
    cur_test_source="${cur_test_source_location}/${cur_test}"
    local scapy_test_script_dir="$cur_test_source/scapy"
    local scapy_machine_dir="${cur_test_source}/scapy/FS${fs_index}"
    local pytest_test_file
    pytest_test_file=$(find "${scapy_machine_dir}" -name 'test_*.py')
    junit_xml_output="$test_folder/offline_${cur_test}_FS${fs_index}_test_result.xml"
    local someip_gw_log="$qemu_log_folder/someip_domain_gateway.log"

    # Defines variables such as: SCAPY_IP, SCAPY_WAIT. 
    source "$scapy_machine_dir"/scapy_env.sh

    sleep "1"
    
    echo "Waiting for app"
    ssh root@192.168.111.10 /opt/testapps/wait_4_file.sh /opt/logs/app.log
    echo "Launching scapy"
    
    sleep "3"

    #
    # PYTHONDONTWRITEBYTECODE=1 pytest -p no:cacheprovider ...
    # prevent pytest from creating __pycache__ and .pytest_cache directories which were owned by root
    # and caused issues for 'git clean', requiring 'sudo git clean ...'.
    #
    # The 'conftest.py' file detected by pytest is expected to be in $cur_test_source_location
    # that is in tests/BTs_DSOMEIP. pytest climbs the tree from the current directory and detects it
    # in the parent hierarchy.
    #
    docker run \
        --rm \
        --name "scapy_${cur_test}_FS${fs_index}" \
        --network="$docker_network_name" \
        --ip="$SCAPY_IP" \
        --env PYTHONDONTWRITEBYTECODE=1 \
        -v"$qemu_log_folder":"$qemu_log_folder" \
        -v"$test_folder":"$test_folder" \
        -v"$cur_test_source_location":"$cur_test_source_location" \
        -w"$scapy_machine_dir" \
        --entrypoint "/bin/bash" \
        "$scapy_docker_image" \
        -c "
            pytest -k \"not log and not net_delay\" -p no:cacheprovider -v -s --junitxml=\"$junit_xml_output\" \"${pytest_test_file}\" --log \"${someip_gw_log}\" >> \"$testrun_logfile\" 2>&1
            retval=\$?
            pretty_print_xml.py \"$junit_xml_output\" > \"$junit_xml_output.formatted\"
            mv \"$junit_xml_output.formatted\" \"$junit_xml_output\"
            if (( \$retval == 0 )); then
                echo \"      OK \" >> \"$testrun_logfile\"
            else
                echo \"  FAILED  \" >> \"$testrun_logfile\"
            fi
            echo \"Global test environment tear-down\" >> \"$testrun_logfile\"
        "

    local junit_xml_output_basename="$(basename $junit_xml_output)"
    local test_timeout_cnt=0

    # Wait for test to finish
    while ! grep -E "Global test environment tear-down" $testrun_logfile > /dev/null
    do
        sleep 1s
        if [ $test_timeout_cnt -gt $test_execution_timeout ]; then
            evaluate_test "$fs_index"
            COMMONTOOLS_error_return "TEST EXECUTION TIMED OUT!"
            return 255
        fi
        ((test_timeout_cnt++))
    done

    # Test execution over, check results
    evaluate_test "$fs_index"
}


#####################################################################################################################
# start_test()
# ----------------------------------------------------------
# Starts the test-script on the target. Checks if the tests are done, then evaluates and cleans up the test
#####################################################################################################################
start_test()
{
    local array_cnter=0
    local number_other_machines=0
    local main_test_exe=-1

    # Go through the test app folders and execute the test exection script
    while [ $array_cnter -lt ${#ip_array[@]} ]; do
        if [ "$remote_address_gtest_target" != "${ip_array[$array_cnter]}" ]; then 
            (${testapps_folder_array[$array_cnter]}/$target_test_execution_script & expect_script_pid+=($!)) | tee -a $testrun_logfile &
            ((number_other_machines++))
        else
            main_test_exe=$array_cnter
        fi
        ((array_cnter++))
    done

    local test_timeout_cnt=0

     # Wait for the test-setup scripts on all started machines to finish
    while [ $(grep -oa "$wait_apps_string" $testrun_logfile | wc -l) -ne $number_other_machines ] > /dev/null
    do
        sleep 1s
        if [ $test_timeout_cnt -gt $test_setup_timeout ]; then
            evaluate_test
            COMMONTOOLS_error_return "TEST SETUP TIMED OUT!"
            return 255
        fi
        ((test_timeout_cnt++))
    done

    # If we have a main_test_exe, start it now
    if [ "$main_test_exe" -ne "-1" ]; then
        # Only wait if there is more than one exe
        if [ "$array_cnter" -gt "1" ]; then
            sleep 4s
        fi
        (${testapps_folder_array[$main_test_exe]}/$target_test_execution_script & expect_script_pid+=($!)) | tee -a $testrun_logfile &
    fi
        
    # for cur_folder in ${testapps_folder_array[@]}; do
    #     ssh-keygen -f "$HOME/.ssh/known_hosts" -R $ip_array{array_cnter}  > /dev/$term_output
    #     ($cur_folder/$target_test_execution_script & expect_script_pid+=($!)) | tee -a $testrun_logfile &
    #     ((array_cnter++))
    # done

    local test_timeout_cnt=0

    # Wait for test to finish
    while ! grep -E "Global test environment tear-down" $testrun_logfile > /dev/null
    do
        sleep 1s
        if [ $test_timeout_cnt -gt $test_execution_timeout ]; then
            evaluate_test
            COMMONTOOLS_error_return "TEST EXECUTION TIMED OUT!"
            return 255
        fi
        ((test_timeout_cnt++))
    done

    # Test execution over, check results
    evaluate_test
}

#####################################################################################################################
# evaluate_test()
# ----------------------------------------------------------
# Goes through the test-log-file and checks whether any test case has failed 
#####################################################################################################################
evaluate_test()
{
    sleep 3s
    
    echo $'\n----------------------------------------------------------------------------------------------------------------------' | tee -a $testrun_logfile
    # Check if any test case has failed or no test case has passed
    if ( grep -E "  FAILED  " $testrun_logfile > /dev/null ) || ( ! grep -E "      OK " $testrun_logfile > /dev/null )
    then
        echo " $cur_test finished and FAILED" | tee -a $testrun_logfile   
    else
        echo " $cur_test finished and PASSED" | tee -a $testrun_logfile   
    fi
    echo "----------------------------------------------------------------------------------------------------------------------" | tee -a $testrun_logfile
    
    # Cleanup test
    if [ "$START_SCAPY" = "true" ]; then
        local fs_index=${1}
        cleanup_scapy_test "$fs_index"
    else
        cleanup_test
    fi
}

#####################################################################################################################
# cleanup_test()
# ----------------------------------------------------------
# Copies all relevant files from the target back to the host machine, kills the VM(s) and SSH session(s)
#####################################################################################################################
cleanup_test()
{
    # Retrieve the xml test reports from the VMs
    for ip in ${ip_array[@]}; do                
        scp -p -r -P $remote_port  $remote_user@$ip:$xml_runlog $test_folder/ &> /dev/null
    done 
    
    if [ "$target_type" == "$target_type_VM" ]; then
        # Kill the VMs
        for id in ${id_array[@]}; do
            echo "$qemu_start_filename -k $id"
            $qemu_start_filename -k $id
            # Remove all "_nodeData.ecucfg" files from the machines
            TestframeworkCFG_GEN_setup_QEMU
            # find $vm_share_vrte_ecucfg* -type f -name "*_nodeData.ecucfg" -exec rm -f {} \; &> /dev/null
        done 
    elif [ "$target_type" == "$target_type_HW" ]; then
        # Remove test files from HW
        local cur_cnt=0
        while [ $number_machines -gt $cur_cnt ]; do 
            # Kill the test application processes 
            COMMONTOOLS_kill_processes ${realhw_ip_array[cur_cnt]} $cur_cnt "${started_apps_array[@]}"
            echo "Removing test folders from target-HW ... "
            ssh $remote_user@${realhw_ip_array[cur_cnt]} -p $remote_port "rm -rf ${realhw_remote_appsfolder[$cur_cnt]}"
            ((cur_cnt++))
        done
        # List of apps that were started
        unset started_apps_array
    fi

    # Kill the SSH session
    # FIXME: this does not work because the ssh_pid_array is empty.
    for ssh_pid_i in ${ssh_pid_array[@]}; do
        kill -s SIGKILL $ssh_pid_i &> /dev/null        
    done 

    # Kill the expect script
    # FIXME: this does not work because the expect_script_pid is empty.
    for expect_script_pid_i in ${expect_script_pid[@]}; do
        kill -s SIGKILL $expect_script_pid_i &> /dev/null        
    done 
    
    # Check if xml file exists 
    ls $test_folder/*.xml &> /dev/null
    if [ $? -eq 0 ]; then
        # Store the location of the xml test results in an array
        xml_test_results_array+=($(ls $test_folder/*.xml)) 
    else
        echo "Warning! xml output file was not created for test ${cur_test}."
        # XML file was not created, store invalid string
        xml_test_results_array+=("${cur_test}|${INVALID_STR}")
    fi

    mkdir -p $test_summary_folder/$cur_test_type/$cur_test
    cp -R $testrun_logfile $test_summary_folder/$cur_test_type/$cur_test

    # Copy the operation log on qemu.
    if [ ${logcollect} = true ] ; then
        test_summary_log_folder=$test_summary_folder/$cur_test_type/$cur_test/machine_log
        mkdir -p $test_summary_log_folder
        machine_number_list=(10 11 12)
        for machine_number in ${machine_number_list[@]}; do
            qemu_log_folder=/export/vm/qnx_vm_x86_64/machines/$machine_number/share/logs
            if [ -e ${qemu_log_folder} ]; then
                cp -R $qemu_log_folder $test_summary_log_folder/$machine_number
            fi
        done
    fi
}

#####################################################################################################################
# cleanup_scapy_test()
# ----------------------------------------------------------
# Kills the VM(s) and SSH session(s)
#####################################################################################################################
cleanup_scapy_test()
{
    local fs_index=$1

    sleep 2

    # Retrieve the xml test reports from the VMs
    if [ "$cur_test_type" == "BTs" ]; then
        if [ ${fs_index} -gt "0" ]; then
            local ip=${ip_array[$((${fs_index}-1))]}
            scp -p -r -P $remote_port $remote_user@$ip:$xml_runlog $test_folder/ &> /dev/null
            mv $test_folder/offline_${cur_test}_FS${fs_index}_test_result.xml $test_folder/offline_${cur_test}_FS${fs_index}_test_result_scapy.xml
            mv $test_folder/${cur_test}.xml $test_folder/offline_${cur_test}_FS${fs_index}_test_result.xml
        fi
    fi

    # Clean scapy containers
    docker rm -f $(docker ps --filter ancestor="$scapy_docker_image" -q) > /dev/null 2>&1
    sleep 1

    if [ "$target_type" == "$target_type_VM" ]; then
        # Kill the VMs
        echo "$qemu_start_filename -k $id"
        $qemu_start_filename -k $id
        # Remove all "_nodeData.ecucfg" files from the machines
        TestframeworkCFG_GEN_setup_QEMU
        # find $vm_share_vrte_ecucfg* -type f -name "*_nodeData.ecucfg" -exec rm -f {} \; &> /dev/null
     fi

    # Kill the SSH session
    # FIXME: this does not work because the ssh_pid_array is empty.
    for ssh_pid_i in ${ssh_pid_array[@]}; do
        kill -s SIGKILL $ssh_pid_i &> /dev/null
    done

    # Kill the expect script
    # FIXME: this does not work because the ssh_pid_array is empty.
    for expect_script_pid_i in ${expect_script_pid[@]}; do
        kill -s SIGKILL $expect_script_pid_i &> /dev/null       
    done
    # FIXME: Workaround: 
    killall -KILL /usr/bin/expect &> /dev/null
    sleep 1

    local cur_test_part="${cur_test}_FS${fs_index}"
    # Check if xml file exists 
    ls "${test_folder}"/*"${cur_test_part}"*.xml &> /dev/null
    if [ $? -eq 0 ]; then
        # Store the location of the xml test results in an array
        xml_test_results_array+=($(ls "${test_folder}"/*"${cur_test_part}"*.xml))
    else
        echo "Warning! xml output file was not created for test ${cur_test_part}."
        # XML file was not created, store invalid string
        xml_test_results_array+=("${cur_test_part}|INVALID_XML")
    fi

    mkdir -p $test_summary_folder/$cur_test_type/$cur_test
    cp -R $testrun_logfile $test_summary_folder/$cur_test_type/$cur_test

    # Copy the operation log on qemu.
    if [ ${logcollect} = true ] ; then
        test_summary_log_folder=$test_summary_folder/$cur_test_type/$cur_test/machine_log
        mkdir -p $test_summary_log_folder
        machine_number_list=(10 11 12)
        for machine_number in ${machine_number_list[@]}; do
            qemu_log_folder=/export/vm/qnx_vm_x86_64/machines/$machine_number/share/logs
            if [ -e ${qemu_log_folder} ]; then
                cp -R $qemu_log_folder $test_summary_log_folder/$machine_number
            fi
        done
    fi
}

#####################################################################################################################
# exit_script()
# ----------------------------------------------------------
# Stops all VMs and exits with an error message
#
# Arguments:
# 1     Error message
#####################################################################################################################
exit_script()
{
    cleanup_test
    COMMONTOOLS_error_exit "$1"
}

#####################################################################################################################
# main()
#####################################################################################################################

# Setup Variables
setup_global_vars

number_args=0

# Parse the short-form arguments
while getopts "hv:x:p:c" opt; do
    case $opt in
        # Display help message for user
        h)
            show_help
            ((number_args++))
            ;;
        # Verbose option: Output everything to console
        v)
            verbose=$OPTARG
            ((number_args++))
            ;;
        # Target hw
        x)
            target_hw=$OPTARG
            ((number_args++))
            ;;
        # Purge other VRTE binaries on the target HW
        p)
            purge_other_vrte_bins=$OPTARG
            ((number_args++))
            ;;
        # Collect runtime logs
        c)
            logcollect=true
            ;;
    esac
done

check_parameters

if [ $number_args -gt 0 ]; then
    # Remove options processed by the getopts from the parameters list
    shift $((OPTIND -1))
fi

# Read in test array
test_array=("$@")

# Run the tests
run_tests 

#####################################################################################################################
