#!/bin/bash


#############################################################################################################
# Dependency injection sanity check
#############################################################################################################

show_dependency_config_help()
{
    echo "This script is part of the framework and is not intended to be run on its own.
Moreover this script is not fully complete if the following dependencies are not injected:
    1) component_name  --> it is a name of the component for which we will do the testing
        - this should have form of a string
        - used by show_help function
        - e.g. component_name='ExM'
    2) test_dep_names  --> list of the dependencies that component tests have
        - this should have form of an array
        - used by test_builder function
        - e.g. test_dep_names=(exmd)
    3) test_dep_build_instr  --> instructions on how to configure build system for dependencies from previous point,
                                 so later framework could simply call make && make install
        - this should have form of an array
        - please note that the test_dep_names and test_dep_build_instr shall have the same length
        - used by test_builder function
        - e.g. test_dep_build_instr=('cmake -DTARGET=LINUX \$current_folder')
        - hint: use single quotes here to prevent premature parameter expansion
            - please note that only single level of expansion is provided by default
            - if you need more then this needs to be done by hand e.g.
              test_dep_build_instr=('cmake -DTARGET=LINUX \$current_folder')
        - hint: due to the complicated nature of the script the \$PWD may change its value during script execution
                please use \$current_folder instead
    4) test_build_instr  --> instructions on how to configure build system for the test itself,
                             so later framework could simply call make && make install
        - this should have form of a string
        - used by test_builder function
        - e.g. test_build_instr='cmake -DEM_LIB=\$bin_dir \$current_folder/test/\$test_type/\$test_name'
        - hint: hints from previous point apply here too
    5) test_run_instr  --> instructions on how to run the test itself
        - this should have form of a string
        - used by target_runner function
        - e.g. test_run_instr='./exmd'
    6) test_framework_path  --> path to the folder where test framework resides
        - this should have form of a string
        - used by script to call subscripts
        - e.g. test_framework_path=\"\$PWD/test_framework\"
    7) adjust_test_instructions  --> if defined this function should adjust the definition of the following dependencies
                                     (based on \$test_type and/or \$test_name):
                                         - test_dep_names
                                         - test_dep_build_instr
                                         - test_build_instr
                                         - test_run_instr
        - this should be a function
        - if defined it will be called by the script before the test_builder and the test_runner functions
        - please note that even when this function is defined
          script will still expect reasonable default values of the dependencies mentioned above
          this is done for two reasons:
                                       1) definition of this function is optional
                                       2) to allow basic sanity checks
        - hint: use the following instructions to:
                copy an array --> test_dep_names=(\"\${std_test_dep_names[@]}\")
                copy a string --> test_build_instr=\$std_test_build_instr

Thus this information shall be injected by the component specific test script."
}

# lets check if dependencies described in show_dependency_config_help has be configured correctly
# 1) component_name exist
if [[ ! -v component_name ]] ; then
    echo "The \"component_name\" has not been configured properly!"
    show_dependency_config_help
    exit 6
fi
# 2) test_dep_names exist
# arrays are a bit more dificult so we need to use declare (redirecting stdout and stderr)
declare -p test_dep_names > /dev/null 2>&1
if [ $? -ne 0 ] ; then
    echo "The \"test_dep_names\" dependency has not been configured properly!"
    show_dependency_config_help
    exit 6
fi
# 3) test_dep_build_instr exist
# arrays are a bit more dificult so we need to use declare (redirecting stdout and stderr)
declare -p test_dep_build_instr > /dev/null 2>&1
if [ $? -ne 0 ] ; then
    echo "The \"test_dep_build_instr\" dependency has not been configured properly!"
    show_dependency_config_help
    exit 6
fi
# 3.a) test_dep_names and test_dep_build_instr has the same length
if (( ${#test_dep_names[@]} != ${#test_dep_build_instr[@]} )) ; then
    echo "The \"test_dep_names\" and \"test_dep_build_instr\" arrays shall have the same length"
    show_dependency_config_help
    exit 6
fi
# 5) test_run_instr exist
if [[ ! -v test_run_instr ]] ; then
    echo "The \"test_run_instr\" dependency has not been configured properly!"
    show_dependency_config_help
    exit 6
fi
# 6) test_framework_path exist
if [[ ! -v test_framework_path ]] ; then
    echo "The \"test_framework_path\" has not been configured properly!"
    show_dependency_config_help
    exit 6
fi
#############################################################################################################
# End of dependency injection sanity check
#############################################################################################################

# regex to extract second folder name from the path
# for example: from test/aaaa/bbbb/cccc/dddd/eeee/ffff it will extract aaaa
# we will use this to find out which type of the test we are looking at
test_type_regex="tests\/([^\/]*)"

# regex to extract test name from CMakeLists file
# for example: from test/aaaa/bbbb/cccc/dddd/eeee/ffff it will extract bbbb
test_name_regex="tests\/[^\/]*\/([^\/]*)"

# regex to extract executable names from CMakeLists file
executable_name_regex=".*add_executable\s*\(\s*(\w+).*"
qt_name_regex="\s*TARGET\s+(\w+).*"

# it could be requested to only build tests with particular name or type or both
test_type_filter=""
test_name_filter=""

# build operation to be performed by the script (clean, build or run)
# please note that empty string represents the default behaviour (build and then run)
build_operation=""

# Build type. Possible values: RELEASE, DEBUG, COVERAGE
# Default is RELEASE.
build_type="RELEASE"

# Logger type - possible values: ARALOG, SLOGGER, PRINTF
# Default is ARALOG
logger_type="ARALOG"

# Autosar version type. Possible values: R1810, R1911, R2011, 2111
# Default is R2111.
ar_version="R2111"

# type of configuration of the exm daemon
# Possible values: ECUCFG, MANUAL
config_type="ECUCFG"

# Which platform we build/run for
# Supported OS architectures:
supported_os=(QNX Linux)
# Supported hardware types:
supported_hw=(vm_x86_64 vm_aarch64)
# Supported combinations
supported_combos=("Linux vm_x86_64" "QNX vm_x86_64" "QNX vm_aarch64" "Linux vm_aarch64")
# Corresponding IP addresses (last 2 digits)
combo_addresses=("192.168.56.50" "192.168.56.51" "192.168.56.60")
combo_ports=("22" "22" "22")

# default settings:
target_os=${supported_os[0]}
target_hw=${supported_hw[0]}

# debug level default value
debug_level=DEBUG_LEVEL_NONE

# optimisation level default value, following the build_type.
opt_level=OPT_LEVEL_RELEASE

# coverage default
coverage=0

# Test re-run default
test_rerun=0

#Path on target to store coverage information
gcov_gcda_path="/gcov/"

# returns the name out of the different global switches
test_variant_folder_name()
{
    local build_folder="${target_os,,}_${target_hw,,}_${logger_type,,}_${ar_version,,}_${config_type,,}_${build_type,,}"
    echo $build_folder
}

test_bin_folder_name()
{
    local build_folder="_test_bin_qnx_x86_64"
    echo $build_folder
}

test_build_folder_name()
{
    local build_folder="_test_build_qnx_x86_64"
    echo $build_folder
}

# IP address will vary according to the type of the target, or we'll have ssh problems
remote_ip="192.168.56.50"
remote_port="22"

# The user on the remote system - will always be root:
remote_user="root"

 #Global variables
REMOTE_USER_HOST=root@127.0.0.1

function ScpWrapper {
    sshpass -p 'root' scp -P 2210 -oStrictHostKeyChecking=no $*
}

function SshWrapper {
    local cmdArg=$1
    sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 $*
    }

# Let's take advantage of make ability to build in parallel.
# Number of parallel compilation jobs will be limited to:
# number of processors (nproc --all) plus one.
make_max_jobs_number="$(( $(nproc --all) + 1))"

# Other globals that will be set-up later:
remote_folder=""    # Path to the test files on the remote system
remote_address=""   # remote_user@remote_ip
log_file=""         # the log file currently in use

# it could be requested to exit with error code as soon as build or run error is detected.
early_exit=false

# if "early exit" is requested this function will end the script with an error code
do_early_exit()
{
    if [ "$early_exit" = true ]; then
        exit 5
    fi
}

# function to build test
# we will use global variables as passing array to a function in bash is problematic
test_builder()
{
echo "Performing build .."

ROOT_DIR=$PWD
echo ROOT_DIR=$ROOT_DIR

export APP_NAME="rb-ExM"

export BUILD_TARGET="qnx_x86_64"

export BUILD_OPTIONS="-sca2 -experimental -test_build -Dvrte.post.processing.enabled=false -Dvrte.output.parser.enabled=false"  

export BUILD_CMAKE_GENOPTIONS="-DTESTING=1 -DCOVERAGE=0 -DTARGET=QNX -DCMAKE_EXPORT_COMPILE_COMMANDS=1 -DAR_VERSION=$ar_version -DOPT_LEVEL=$opt_level -DLOGGER_TYPE=$logger_type"

BUILD_CMAKE_BUILDOPTIONS=""

# Build everything or a single target, prefer name over type

if [ ! -z "$test_name_filter" ]
then
    BUILD_CMAKE_BUILDOPTIONS="--target $test_name_filter"
elif [ ! -z "$test_type_filter" ]
then
    BUILD_CMAKE_BUILDOPTIONS="--target $test_type_filter"
fi

chmod +x init_tools.sh
chmod +x build_vrteb.sh
chmod +x _tools/vrteb/bin/vrteb.sh
chmod +x _tools/vrteb/bin/vrteb_cmake.sh

. ./init_tools.sh

./build_vrteb.sh
}


# parses the run log file and conclude if test PASS or FAIL
# however all that info is already in the log...
# one exception to this is the case when app didn't produce result (neither PASS or FAIL)
# but currently not sure how much value this will add?
check_test_results()
{
    # failed asserts are contain the following string "Test FAILED", so we will search for it
    if grep -q "Test FAILED" $1; then
        # at least one assert failed
        echo "Reason for failure: 'Test FAILED was printed at least once." | tee -a $log_file
        return 1
    fi

    # check if we have exactly one RESULT=PASS and exactly zero RESULT=FAIL per each executable
    for i in "${exec_array[@]}"
    do
        if [ "$(grep "$i: TEST_RESULT=FAIL" $1 | wc -l)" -ne 0 ]; then
            echo "Reason for failure: $i reported 'TEST_RESULT=FAIL'." | tee -a $log_file
            return 2
        fi

        # fully flagged solution will involve searching across multiple lines for the following string:
        # "-----------------------------\n$i: TEST_RESULT=PASS\n-----------------------------"
        # however grep is fundamentally a line-based tool and this not possible without extensions
        # instead we are ensuring that the only text in a particular line is "$i: TEST_RESULT=PASS"
        # we are doing this by the usage of the anchors
        # essentially now we are including beginning and the end of the line in to the search string
        # see: https://rb-tracker.bosch.com/tracker08/browse/PJIF-8136
        if [ "$(grep "^$i: TEST_RESULT=PASS$" $1 | wc -l)" -lt 1 ]; then
            echo "Reason for failure: $i did not report 'TEST_RESULT=PASS'." | tee -a $log_file
            return 3
        fi
    done

    # theoretically it could happen that, by mistake, someone may compile code for TestA and use in TestB
    # in fact this did happen: TestB invoked cmake from TestA and used executables form TestA in its own run
    # to prevent this happening we will ensure that "TEST_RESULT=PASS" string
    # is printed exactly as many times as we have executables registered for this test
    #
    # ${#exec_array[@]} --> number of elements in array (i.e. size of the array)
   passCount="$(grep "TEST_RESULT=PASS" $1 | wc -l)"
    if [ "$passCount" -ne ${#exec_array[@]} ]; then
        echo "Reason for failure: 'TEST_RESULT=PASS' was reported ${passCount} times, expected number is ${#exec_array[@]}" | tee -a $log_file
        echo "Expected executables: ${exec_array[@]}" | tee -a $log_file
        return 4
    fi

    # taking in to account previous problem, it may happen that all the unwanted executables will fail
    # as previous check will fail to spot this, we will deploy following check:
    # check if "TEST_RESULT=FAIL" string was not printed at all
    if [ "$(grep "TEST_RESULT=FAIL" $1 | wc -l)" -ne 0 ]; then
        echo "Reason for failure: 'TEST_RESULT=FAIL was printed at least once." | tee -a $log_file
        return 5
    fi

    # success!
    return 0
}

# Check remote host started by Qemu is up or not
# Check the network connection(ssh) is successful, if not retry for 10 iteration
check_remote_host()
{
        counter=10
        while ! ssh -fqo ConnectTimeout=2 $remote_address -p $remote_port "echo > /dev/null"
        do
            counter=$((counter-1))
            if [ $counter -gt 0 ]
            then
                echo "waiting for remote host to come up.."
                sleep 1s
            else
                echo ERROR: Remote Host Connect Timeout
                return 255
            fi
        done
        echo "Remote Host is up"
        #Make sure /export/ folder exists on target.
        (ssh -T $remote_address -p $remote_port << EOF 
                                            mkdir -p /export/
EOF
) | tee -a $log_file

        return 0
}

#test preparation commands
format_disk_mount_img_commands(){
    ## Partition and format the qcow2 disk image.
    echo "pted /dev/hd0 initialize | pted /dev/hd0 add -t 177 -p 99 | mount -e /dev/hd0 | mkqnx6fs /dev/hd0t177 | mount /dev/hd0t177 /"
    SshWrapper "pted /dev/hd0 initialize"
    SshWrapper "pted /dev/hd0 add -t 177 -p 99"
    SshWrapper "mount -e /dev/hd0"
    SshWrapper "echo y | mkqnx6fs /dev/hd0t177"
    SshWrapper "mount /dev/hd0t177 /"
    }

# function to prepare the target
target_prepare()
{
    echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" | tee -a $log_file
    echo "Starting QEMU image" | tee -a $log_file
    echo $'++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n' | tee -a $log_file
    if [ $run_in_docker -eq 1 ]; then
        # Call the cloudia launch script.

        #sh $test_framework_path/start-cloudia-qnx.sh
        # OR we could also call the script provided in the docker container
        echo "calling start_qnx script in the docker"
        sh /qnx/start_qnx.sh
        ps -eaf
        # echo
        # echo ':::::::::::::::::::::::::::::::::::::::::::::::::'
        #echo ':: QEMU Output: '
        #cat /var/log/qemu_out.log
        # echo ':::::::::::::::::::::::::::::::::::::::::::::::::'
        #echo ':: QEMU Error Output :'
        #cat /var/log/qemu_err.log
        # echo ':::::::::::::::::::::::::::::::::::::::::::::::::'
        # echo
        
       format_disk_mount_img_commands
       
       sleep 5s


    else
        # Start QEMU with a new clean image appropriate to chosen target os & hw and is also passed
        # the remote ip address required.
        # The fist time that this script is run it can take 30 seconds as the target is booted; subsequently
        # a saved image is used and the start-up is then not much more than the time taken to
        # copy that image.
        # The script leaves the pid of the qemu process at /export/nfs/qemupid
        echo "Launching target with: $test_framework_path/qemu-target.sh $target_os $target_hw $remote_ip $1/qemu.log" | tee -a $log_file
        $test_framework_path/qemu-target.sh $target_os $target_hw $remote_ip $1/qemu.log | tee -a $log_file &

        # Wait for qemu-target script done
        # What's happening here?
        # tail is a program to display the end of a file we use 2 options:
        # -f -n0 means follow the file as it grows, ie keep trying to show the end of the file
        # We pipe this into grep, looking for the string output by the qemu-target script
        ( tail -f -n0 $log_file & ) | grep -q "Target started at $remote_ip"

        # Wait for remote host target, assume any error will be caught later
        check_remote_host
    fi

}

#function to run target
target_runner()
{
    # copy shared libraries to target folder
    target_hw_without_vm=$(echo $target_hw | sed -e 's/^vm_//')
    sharedLibFolder="${ROOT_DIR}/_dep_${target_os}_${target_hw_without_vm}/lib"
    if [ -d $sharedLibFolder ]; then
        echo "Copying all .so files from  $sharedLibFolder to $remote_address:/usr/lib/" | tee -a $log_file
        scp -r -P $remote_port $sharedLibFolder/*.so $remote_address:/usr/lib/ | tee -a $log_file
    else
        echo "Warning: $sharedLibFolder not found. Continue anyway."
    fi
    # copy shared libraries to target folder
    target_hw_without_vm=$(echo $target_hw | sed -e 's/^vm_//')
    nodestructure="${ROOT_DIR}/_dep_${target_os}_${target_hw_without_vm}/etc/config/ar-20-11"
    if [ -d $nodestructure ]; then
        nodeStructFolder="/opt/vrte/etc/config/ar-21-11/"
        (ssh -T $remote_address -p $remote_port << EOF 
                                            mkdir -p $nodeStructFolder
EOF
) | tee -a $log_file
        echo "Copying nodestructure from  $nodestructure to $remote_address:/opt/vrte/etc/config/ar-21-11" | tee -a $log_file
        scp -r -P $remote_port $nodestructure/*.ecucfg $remote_address:/opt/vrte/etc/config/ar-21-11/ | tee -a $log_file
    else
        echo "Warning: $nodestructure not found. Continue now, but test will fail."
    fi
    # change mode of all copied files
    # WARNING! This setting works only when the test is executed from native linux system,
    # and not from shared folder on windows. Be careful, particularly when
    # running UID_GID tests where the credentials are set in config.
    chmod -R 777 $1 | tee -a $log_file
    chmod -R 777 $2 | tee -a $log_file
    #Create directory for test files
    echo "Creating directory $remote_folder on $remote_address:" | tee -a $log_file
    #Be cautious and remove eventually existing folder before test.
    (ssh -T $remote_address -p $remote_port << EOF 
                            rm -rf '$remote_folder'
                            mkdir -p '$remote_folder'
EOF
) | tee -a $log_file

    # copy test folder to target folder
    echo "Copying files from  $1 to $remote_address:$remote_folder" | tee -a $log_file
    scp -r -P $remote_port $1/* $remote_address:$remote_folder | tee -a $log_file

    # copy additional files to target folder
    echo "Copying files from  $2 to $remote_address:$remote_folder" | tee -a $log_file
    scp -r -P $remote_port $2/* $remote_address:$remote_folder | tee -a $log_file

    # remote_command= --> this assigns the string to a shell variable, and it can be different for Linux and QNX
    # a new command is appended to the variable at each subsequent line
    remote_command="cd $remote_folder"  # change directory to where the binaries are
    remote_command="$remote_command; export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib/:$remote_folder"  # adding the binary directory for shared library lookup
    remote_command="$remote_command; export ECUCFG_ENV_VAR_ROOTFOLDER=$remote_folder/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg"
    remote_command="$remote_command; export PROCESSIDENTIFIER=exm-aap-execution-manager"

    # copy any trace information
    if [ $coverage -ne 0 ]; then
        remote_command="$remote_command; export GCOV_PREFIX=$gcov_gcda_path"  # set the prefix for the path of the gcov data files
        # Location of the compilation output
        test_build_folder="$PWD"/"$(test_build_folder_name)"/
        # Location of the lcov-info files
        coverage_info_folder="$PWD"/"$(test_bin_folder_name)"/coverage/_info_files
        # Location/Filename of the accumulated lcov-info file
        exmd_coverage_file="$coverage_info_folder"/rb-exmd.info
        # Folder for the summary of the code coverage
        summary_folder="$PWD"/"$(test_bin_folder_name)"/coverage/summary/
        # clean up from previous run
        rm -f "$coverage_info_folder"/"$test_name".info
        lcov --directory $test_build_folder --zerocounters | tee -a $log_file
    fi

    remote_command="$remote_command; $test_run_instr"   # actual executable (which may vary from test to test) we want to run on the target machine, end of the ssh command string

    echo "Remote command is: $remote_command"
    # (stdbuf -oL ssh -tt $remote_address $remote_command & echo $! > export/sshpid) 2>&1 | tee -a $log_file &
    #                                                                                                        & --> run tee in the background so we can use sleep for timing
    #                                                                                       tee -a $log_file --> read everything from pipe and append it to a file + print it to the console
    #                                                                                2>&1 | --> redirect stdout and stderr of the executable (via ssh) to the pipe on host side
    #                                                               > export/sshpid) --> save the output of the echo into a file to use later
    #                                                       echo $! --> Show the process id of the ssh command just started
    #             ssh -tt $remote_address $remote_command & --> start the remote_command on the target machine and using the user described by $remote_address, running in background
    #                                                           the "-tt" option force pseudo-terminal allocation so the stdout and stderr on the remote machine will be unbuffered
    #                                                           we are using double "-t" as a single is not working, please see man ssh page
    #                                                           more info: https://unix.stackexchange.com/questions/21920/ssh-output-isnt-line-buffered
    #  stdbuf -oL  --> because stdout from ssh is going to the pipe it will be buffered
    #                  so change it to be line buffered, stderr should be unbuffered.
    # () --> group the commands
    #
    # Output from executable on the target goes to stdout and stderr, but this is routed via ssh to stdout and stderr on the host.
    # The use of stdbuf -oL on the host means that this output becomes line buffered as it goes into the pipe to tee, which
    # copies the output both to the console and to $log_file. Note the use of "2>&1" which means copy fd 2 (stderr) into fd 1 (stdout)
    # We save the process identifer of the ssh process so that we can kill this later. This is achieved by " & echo $! > ",
    # where "&" puts ssh in the background, "echo" sends output to stdout, "$!" is a special shell variable meaning "id of last process started"
    # and ">" redirects stdout into the file /export/pid.
    (stdbuf -oL ssh -p $remote_port -tt $remote_address "$remote_command" & echo $! > /export/sshpid) 2>&1  | tee -a $log_file &

    # resetting Bash seconds counter
    SECONDS=0
    GLOBAL_TEST_TIMEOUT=240
    # let assume that test will timeout
    test_timed_out=true
    QT="/_test_bin_qnx_x86_64/VRTE_QT/"
    
    if [[ $remote_folder =~ $QT ]]; then
        sleep 20
        #sleep 300 , so we can see simultaneously on the qemu the files needed :)
        ssh -p $remote_port $remote_address "test -e '$remote_folder'/test_finished.log"

        # checking if a special file (signaling end of test execution) was created
        if [ $? = 0 ]; then
            echo "$remote_folder/test_finished.log created, finishing before timeout." | tee -a $log_file
            # we were wrong
            test_timed_out=false
        else
            echo "Can't execute test within set time limit...it need some more time"
            exit 1
        fi
    
    else

        while [ $SECONDS -lt $GLOBAL_TEST_TIMEOUT ]; do
            # let's save some CPU cycles
            sleep 1
            #sleep 300 , so we can see simultaneously on the qemu the files needed :)
            export check=1

            #Check if test_finished.log exists on the target. As soon as it exists, the test is complete.
            ssh -T $remote_address -p $remote_port << EOF 
                                test -f '$remote_folder'/test_finished.log && check=0 || check=1
EOF
            
            # checking if a special file (signaling end of test execution) was created
            if [ check = 0 ]; then
                echo "remote_folder is $remote_folder"
                echo "$remote_folder/test_finished.log created, finishing before timeout." | tee -a $log_file
                # we were wrong
                test_timed_out=false
                break
            fi        
            
            # check if the test has failed
            if grep -q "Connection to $remote_ip closed." $log_file; then
                test_timed_out=false
                break
            fi

        done
    fi

    if [ "$test_timed_out" = true ] ; then
        echo 'Test timed out!'
    fi

    execution_cleanup

# copy and print any core dump files, if present
    export val=1
    ssh -T $remote_address -p $remote_port << EOF 
                            test -f /tmp/*.core && val=0 || val=1
EOF
if [ val = 0 ]; then
    scp -P $remote_port -qr $remote_address:/tmp/*.core $1
    coredump_array=()
    for i in ${exec_array[@]}
    do
        if test -f "$1/$i.core"; then
            coredump_array+=($i)
            # Make sure we have at least read permissions for the copied file, required when archiving from docker image
            chmod a+r $1/$i.core
            (ssh -T $remote_address -p $remote_port << EOF 
                                            rm -rf '/tmp/$i.core'
EOF
) | tee -a $log_file
            
            if [ $run_in_docker -eq 0 ]; then
                coreDumpFilePath=$1/$i"_coredump.log"
                $QNX_HOST/usr/bin/ntox86_64-gdb $1/$i $1/$i.core -q -iex 'set auto-load off' -ex 'bt full' -ex 'q' > $coreDumpFilePath 2>&1
            fi
        fi
    done
    
    echo $'\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++' | tee -a $log_file
    echo "Core dump(s) found and recovered for executable(s): ${coredump_array[@]}" | tee -a $log_file
    echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" | tee -a $log_file

fi
    # copy any trace information
    if [ $coverage -ne 0 ]; then
        echo $'\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++' | tee -a $log_file
        echo "Recovering trace files for coverage" | tee -a $log_file
        if scp -P $remote_port -qr $remote_address:$gcov_gcda_path/* /; then
            echo "Files found for $test_name." | tee -a $log_file
            #Delete files on target
            (ssh -T $remote_address -p $remote_port << EOF 
                                            rm -rf '$gcov_gcda_path'
EOF
) | tee -a $log_file

            # folder for the respective test ".info" file
            mkdir -p $coverage_info_folder
            # create *.info file for test
            lcov --rc lcov_branch_coverage=1 --directory $test_build_folder -c -o "$coverage_info_folder"/"$test_name".info | tee -a $log_file
            # remove unwanted parts from the trace file
            lcov --rc lcov_branch_coverage=1 --remove "$coverage_info_folder"/"$test_name".info '*/target/qnx7/usr/*' '/usr/lib/*' '/usr/include/*' '*_dep_QNX_x86_64/usr/include/*' '*/test/*' -o "$coverage_info_folder"/"$test_name".info | tee -a $log_file
        else
            echo "lcov: ERROR: No trace files found, did you build with -C ?" | tee -a $log_file
        fi
        echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" | tee -a $log_file
    fi

    #Clean up files copied for test execution.
    (ssh -T $remote_address -p $remote_port << EOF 
                                            rm -rf '$remote_folder'
EOF
) | tee -a $log_file
}

#function to cleanup ssh connection for test execution
execution_cleanup()
{
    echo "execution cleanup"
    echo $'\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++' | tee -a $log_file
    echo "Killing ssh processes" | tee -a $log_file
    kill -s SIGKILL $(cat /export/sshpid) | tee -a $log_file
    echo $'++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++' | tee -a $log_file
    rm /export/sshpid

    if [ $run_in_docker -eq 1 ]; then
	echo "printing ps before calling stop qnx"
	ps -eaf
        echo "calling stop_qnx script in the docker"
        /qnx/stop_qnx.sh
	echo "printing ps after calling stop qnx"
	ps -eaf
    else
        # Stop the Qemu process
        echo $'\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++' | tee -a $log_file
        echo "Killing qemu processes" | tee -a $log_file
        kill -s SIGKILL $(cat /export/qemupid) | tee -a $log_file
        echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" | tee -a $log_file
        rm /export/qemupid
    fi
}
#Adding users and group into passwd and group files into target.
add_users_groups()
{
    echo "Addtion users and groups into the target."
    # Modify the passwd and group files into read-only file system
         SshWrapper "mkdir /etc"
         sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "cp /etc/passwd /tmp/" | tee -a $log_file 
         sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "cp /etc/group /tmp/" | tee -a $log_file
         
        #Adding the users.
         sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "{
            echo 'bob::2000:2000:Bob:/home/qnxuser:/bin/sh'
            echo 'eve::3000:3000:Eve:/home/qnxuser:/bin/sh'
            echo 'alice::4000:4000:Alice:/home/qnxuser:/bin/sh'
            echo 'ted::5000:5000:Ted:/home/qnxuser:/bin/sh'
            } >> /tmp/passwd" | tee -a $log_file 
        #Add the groups.
        sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "{
            echo 'bobs_group::20:'
            echo 'eves_group::30:'
            echo 'groupA::100:bob,eve'
            echo 'groupB::101:bob,eve'
            echo 'groupC::102:bob,eve'
            echo 'groupD::103:bob,eve'
            echo 'groupE::104:bob'
            echo 'groupF::105:bob'
            echo 'groupG::106:alice'
            } >> /tmp/group" | tee -a $log_file 

         #"Copy back to etc folder and checking the /etc/passwd content"
         sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "cp /tmp/passwd /etc/" | tee -a $log_file 
         sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "cp /tmp/group /etc/" | tee -a $log_file
}

#function to run target
target_runner_docker()
{
    echo .
    cd ./
    echo "Create custom folder to Copy dependencies libs "
    SshWrapper "mkdir -p /opt/vrte/tests/deps/"
    SshWrapper "mkdir -p /opt/vrte/tests/UT/ut-addon"
    SshWrapper "mkdir -p /opt/vrte/tests/UT/ut-addon/prp-os-addons/"
    SshWrapper "mkdir /usr"
    SshWrapper "mkdir /usr/lib"
    ScpWrapper -r /ut-addon/lib/ $REMOTE_USER_HOST:/opt/vrte/tests/UT/ut-addon/
    ScpWrapper -r /ut-addon/prp-os-addons/bin/ $REMOTE_USER_HOST:/opt/vrte/tests/UT/ut-addon/prp-os-addons/
    sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "cp /opt/vrte/tests/UT/ut-addon/lib/* /usr/lib" | tee -a $log_file 
    ROOT_DIR=$PWD

    if [ "$ar_version" == "R2011" ]; then
        version="ar-20-11"
    elif [ "$ar_version" == "R2111" ]; then
        version="ar-21-11"
    else
        echo "target_runner_docker : Unable to define ar version - version[$version]"
    fi

    echo "printing ROOT_DIR inside target_runner_docker: $ROOT_DIR"
    # copy shared libraries to target folder
    target_hw_without_vm=$(echo $target_hw | sed -e 's/^vm_//')
    sharedLibFolder="${ROOT_DIR}/_dep_${target_os}_${target_hw_without_vm}/lib"
    if [ -d $sharedLibFolder ]; then
        echo "Copying all .so files from  $sharedLibFolder to $remote_address:/opt/vrte/tests/deps/" | tee -a $log_file
        sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no $sharedLibFolder/*.so $remote_address:/opt/vrte/tests/deps/ | tee -a $log_file
    else
        echo "Warning: $sharedLibFolder not found. Continue anyway."
        utlibFolder="${ROOT_DIR}/_ut_libs"
        cp -fr ${ROOT_DIR}/_test_bin_qnx_x86_64/lib/* ${utlibFolder}/
        sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no $utlibFolder/*.so $remote_address:/usr/lib | tee -a $log_file
	    sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no $utlibFolder/*.so $remote_address:/opt/vrte/tests/UT/ut-addon/lib | tee -a $log_file
        sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no $utlibFolder/lib/* $remote_address:/usr/lib | tee -a $log_file
        sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "chmod 777 /opt/vrte/tests/UT/ut-addon/prp-os-addons/bin/*" | tee -a $log_file
        sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "/opt/vrte/tests/UT/ut-addon/prp-os-addons/bin/mqueue " &
    if [ "$test_name" == "ExM_abilities_QT" ]; then
	    SshWrapper "mkdir -p /proc/boot/"
        SshWrapper "mkdir -p /opt/vrte/tests/UT/ut-addon/share/test/prp-os-addons/"
        ScpWrapper -r /ut-addon/share/test/prp-os-addons/ $REMOTE_USER_HOST:/opt/vrte/tests/UT/ut-addon/share/test/
        secpolbinFolder="${ROOT_DIR}/test_framework"
        sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no $secpolbinFolder/secpol.bin $remote_address:/proc/boot | tee -a $log_file	
	    sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "/opt/vrte/tests/UT/ut-addon/share/test/prp-os-addons/secpol -p" &
	fi
    fi

    #Below QTs needs specific users and groups to be present inside the target. Hence, need to add them before execution.
    if [[ "$test_name" == "ExM_supplementary_groups_QT" || "$test_name" == "ExM_uid_gid_QT" ]]; then
       add_users_groups
    fi

    nodestructure="${ROOT_DIR}/_ut_libs/efucfg/"
    echo "nodestructure : $nodestructure"
    if [ -d $nodestructure ]; then
        nodeStructFolder="/opt/vrte/etc/config/$version/"
        SshWrapper "mkdir -p $nodeStructFolder"
        echo "Copying nodestructure from  $nodestructure to $remote_address:/opt/vrte/etc/config/$version" | tee -a $log_file
        sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no $remote_port $nodestructure/*.ecucfg $remote_address:/opt/vrte/etc/config/$version/ | tee -a $log_file
    else
        echo "Warning: $nodestructure not found. Continue now, but test will fail."
    fi
    # change mode of all copied files
    # WARNING! This setting works only when the test is executed from native linux system,
    # and not from shared folder on windows. Be careful, particularly when
    # running UID_GID tests where the credentials are set in config.
    chmod -R 777 $1 | tee -a $log_file
    chmod -R 777 $2 | tee -a $log_file
    #Create directory for test files
    echo "Creating directory $remote_folder on $remote_address:" | tee -a $log_file
    #Be cautious and remove eventually existing folder before test.
    sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "rm -rf '$remote_folder'" | tee -a $log_file
    sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "mkdir -p '$remote_folder'" | tee -a $log_file

    # copy test folder to target folder
    echo "Copying files from  $1 to $remote_address:$remote_folder" | tee -a $log_file
    sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no $1/* $remote_address:$remote_folder | tee -a $log_file

    # copy additional files to target folder
    echo "Copying files from  $2 to $remote_address:$remote_folder" | tee -a $log_file
    sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no $2/* $remote_address:$remote_folder | tee -a $log_file

    echo "Copying googletest libraries from  ${utlibFolder}/lib to $remote_address:$remote_folder" | tee -a $log_file
    sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no ${utlibFolder}/lib/*.so $remote_address:$remote_folder | tee -a $log_file

    # remote_command= --> this assigns the string to a shell variable, and it can be different for Linux and QNX
    # a new cosshpass -p 'root' scp -P 2210 -oStrictHostKeyChecking=nommand is appended to the variable at each subsequent line
    remote_command="cd $remote_folder"  # change directory to where the binaries are
    remote_command="$remote_command; export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/proc/boot:/lib:/usr/lib/:/bin/:/lib/dll/pci:/opt/vrte/usr/lib/:/opt/vrte/tests/deps/:/opt/vrte/tests/UT/ut-addon/lib:/opt/vrte/tests/UT/lib:$remote_folder" # adding the binary directory for shared library lookup
    remote_command="$remote_command; export ECUCFG_ENV_VAR_ROOTFOLDER=$remote_folder/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg"
    remote_command="$remote_command; export PROCESSIDENTIFIER=exm-aap-execution-manager"
    
    # copy any trace information
    if [ $coverage -ne 0 ]; then
        remote_command="$remote_command; export GCOV_PREFIX=$gcov_gcda_path"  # set the prefix for the path of the gcov data files
        # Location of the compilation output
        test_build_folder="$PWD"/"$(test_bin_folder_name)"/build/
        # Location of the lcov-info files
        coverage_info_folder="$PWD"/"$(test_bin_folder_name)"/coverage/_info_files
        # Location/Filename of the accumulated lcov-info file
        exmd_coverage_file="$coverage_info_folder"/rb-exmd.info
        # Folder for the summary of the code coverage
        summary_folder="$PWD"/"$(test_bin_folder_name)"/coverage/summary/
        # clean up from previous run
        rm -f "$coverage_info_folder"/"$test_name".info
        lcov --directory $test_build_folder --zerocounters | tee -a $log_file
    fi
    
    remote_command="$remote_command; $test_run_instr"   # actual executable (which may vary from test to test) we want to run on the target machine, end of the ssh command string
    echo "Remote command is: $remote_command"
    # (stdbuf -oL ssh -tt $remote_address $remote_command & echo $! > export/sshpid) 2>&1 | tee -a $log_file &
    #                                                                                                        & --> run tee in the background so we can use sleep for timing
    #                                                                                       tee -a $log_file --> read everything from pipe and append it to a file + print it to the console
    #                                                                                2>&1 | --> redirect stdout and stderr of the executable (via ssh) to the pipe on host side
    #                                                               > export/sshpid) --> save the output of the echo into a file to use later
    #                                                       echo $! --> Show the process id of the ssh command just started
    #             ssh -tt $remote_address $remote_command & --> start the remote_command on the target machine and using the user described by $remote_address, running in background
    #                                                           the "-tt" option force pseudo-terminal allocation so the stdout and stderr on the remote machine will be unbuffered
    #                                                           we are using double "-t" as a single is not working, please see man ssh page
    #                                                           more info: https://unix.stackexchange.com/questions/21920/ssh-output-isnt-line-buffered
    #  stdbuf -oL  --> because stdout from ssh is going to the pipe it will be buffered
    #                  so change it to be line buffered, stderr should be unbuffered.
    # () --> group the commands
    #
    # Output from executable on the target goes to stdout and stderr, but this is routed via ssh to stdout and stderr on the host.
    # The use of stdbuf -oL on the host means that this output becomes line buffered as it goes into the pipe to tee, which
    # copies the output both to the console and to $log_file. Note the use of "2>&1" which means copy fd 2 (stderr) into fd 1 (stdout)
    # We save the process identifer of the ssh process so that we can kill this later. This is achieved by " & echo $! > ",
    # where "&" puts ssh in the background, "echo" sends output to stdout, "$!" is a special shell variable meaning "id of last process started"
    # and ">" redirects stdout into the file /export/pid.
    (stdbuf -oL sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 -tt "$remote_command") 2>&1  | tee -a $log_file &

    # let assume that test will timeout
    test_timed_out=true
    QT="/_test_bin_qnx_x86_64/VRTE_QT/"
    CT="/_test_bin_qnx_x86_64/VRTE_CT/"
    
     if [[ $remote_folder =~ $QT ]] || [[ $remote_folder =~ $CT ]]; then
         sleep 20
         #sleep 300 , so we can see simultaneously on the qemu the files needed :)
         sshpass -p 'root' ssh -oStrictHostKeyChecking=no -oConnectionAttempts=3 $REMOTE_USER_HOST -p 2210 "test -e '$remote_folder'/test_finished.log"
         # checking if a special file (signaling end of test execution) was created
         if [ $? = 0 ]; then
             echo "$remote_folder/test_finished.log created, finishing before timeout." | tee -a $log_file
             # we were wrong
             test_timed_out=false
	         if grep -q "Connection to $remote_ip closed." $log_file; then
                 echo "test ended"
             fi
         else
             echo "Can't execute test within set time limit...it need some more time"
             exit 1
         fi
     fi

   if [ "$test_timed_out" = true ] ; then
      echo 'Test timed out!'
   fi

    # # # copy and print any core dump files, if present
    # sleep 3
    # sshpass -p 'root' scp -r -P 2210 -oStrictHostKeyChecking=no -qr $remote_address:/tmp/*.core $1
    # check=$?
    # if [ $check -eq 0 ]; then
    #     coredump_array=()
    #     for i in ${exec_array[@]}
    #     do
    #         if test -f "$1/$i.core"; then
    #             coredump_array+=($i)
    #             # Make sure we have at least read permissions for the copied file, required when archiving from docker image
    #             chmod a+r $1/$i.core
    #             sshpass -p 'root' ssh -oStrictHostKeyChecking=no $remote_address -p $remote_port "rm -rf '/tmp/$i.core'" | tee -a $log_file
    #             if [ $run_in_docker -eq 0 ]; then
    #                 coreDumpFilePath=$1/$i"_coredump.log"
    #                 $QNX_HOST/usr/bin/ntox86_64-gdb $1/$i $1/$i.core -q -iex 'set auto-load off' -ex 'bt full' -ex 'q' > $coreDumpFilePath 2>&1
    #             fi
    #         fi
    #     done
    #     echo $'\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++' | tee -a $log_file
    #     echo "Core dump(s) found and recovered for executable(s): ${coredump_array[@]}" | tee -a $log_file
    #     echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" | tee -a $log_file
    # fi
    
    # copy any trace information
    if [ $coverage -ne 0 ]; then
        echo $'\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++' | tee -a $log_file
        echo "Recovering trace files for coverage" | tee -a $log_file
        if scp -P $remote_port -qr $remote_address:$gcov_gcda_path/* /; then
            echo "Files found for $test_name." | tee -a $log_file
            #Delete files on target
            ssh $remote_address -p $remote_port "rm -rf '$gcov_gcda_path'" | tee -a $log_file
            # folder for the respective test ".info" file
            mkdir -p $coverage_info_folder
            # create *.info file for test
            lcov --rc lcov_branch_coverage=1 --directory $test_build_folder -c -o "$coverage_info_folder"/"$test_name".info | tee -a $log_file
            # remove unwanted parts from the trace file
            lcov --rc lcov_branch_coverage=1 --remove "$coverage_info_folder"/"$test_name".info '*/target/qnx7/usr/*' '/usr/lib/*' '/usr/include/*' '*_dep_QNX_x86_64/usr/include/*' '*/test/*' -o "$coverage_info_folder"/"$test_name".info | tee -a $log_file
        else
            echo "lcov: ERROR: No trace files found, did you build with -C ?" | tee -a $log_file
        fi
        echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" | tee -a $log_file
    fi

    #Clean up files copied for test execution.
    echo "deleting remote folder:$remote_folder" | tee -a $log_file
    sshpass -p 'root' ssh -oStrictHostKeyChecking=no $remote_address -p $remote_port "rm -rf '$remote_folder'" | tee -a $log_file
}

#function to cleanup target
target_cleanup()
{
    echo "target cleanup"
    if [ $run_in_docker -eq 1 ]; then
	echo "printing ps before calling stop qnx"
	ps -eaf
        echo "calling stop_qnx script in the docker"
        /qnx/stop_qnx.sh
        echo "printing ps before calling stop qnx"
	#pslogfile=logps.log
	#ps -aef >> $pslogfile
	ps -eaf
	#cat $pslogfile
	#if grep -q "qemu-system-x86_64" $pslogfile; then
        #    echo "calling stop_qnx script in the docker 2nd time"
        #    /qnx/stop_qnx.sh
	#fi
    else
        # Stop the Qemu process
        echo $'\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++' | tee -a $log_file
        echo "Killing qemu processes" | tee -a $log_file
        kill -s SIGKILL $(cat /export/qemupid) | tee -a $log_file
        echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" | tee -a $log_file
        rm /export/qemupid
    fi
}

check_rerun ()
{
    # check if the test-rerun flag was set - if not, execute the test
    if [ $test_rerun -eq 0 ]; then
        return 0
    fi

    # check if the log-file for this test exists - if not, execute the test
    if [ ! -f "$1" ]; then
        return 0
    fi

    # check if the test has failed previously - if yes, execute the test
    if grep -q "RESULT=FAIL" $log_file; then
        return 0
    fi

    # Check if code coverage is active
    if [ $coverage -ne 0 ]; then
        # check if the test has failed previously - if yes, execute the test
        if ! grep -q -c "> SUCCESSFUL" $log_file; then
            return 0
        fi
    fi

    return 1
}

# function to run test
# This function takes two parameters:
# - The path to current test.
# - An extra path to copy to the same folder
# The log file for this run will be $1/run.log, and binaries have been
# created in the sub-folder $1/bin.
test_runner ()
{
    log_file=$1/"$test_name".log
    # path to the test folder on remote target machine
    remote_folder=/"$(test_bin_folder_name)"/"$test_type"/"$test_name"
    # ip address of remote target machine
    remote_address="$remote_user@$remote_ip"

    check_rerun $log_file
    if [ "$?" -ne 0 ]; then
        echo "---------------------------------------------------------"
        echo "$test_type test: $test_name has already been executed"
        echo "---------------------------------------------------------"
        sed -i 's/Test was executed in this run/!!!!! Test was NOT executed in this run !!!!!/g' $log_file
    else

        # remove old log, don't care if old log doesn't exist
        rm -rf $log_file
        # if our script get interrupted then we should kill qemu and ssh connection
        trap 'target_cleanup; execution_cleanup; exit 0' INT  # 2 is the SIGINT signal, generated by pressing CTRL-C

        # run only if the test binary is available
        if [ -x $1 ]; then
            echo "--------------------------------------------------------------------------------" | tee -a $log_file
            echo "Running $test_type test: $test_name --> executables: ${test_dep_names[@]} ${exec_array[@]}" | tee -a $log_file
            echo $'--------------------------------------------------------------------------------\n' | tee -a $log_file

            target_prepare $1
            if [ $run_in_docker -eq 1 ]; then
                target_runner_docker $1 $2
            else
                target_runner $1 $2
            fi

            target_cleanup

            # check test results
            echo $'\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++' | tee -a $log_file
            # First, clean the line endings in the file. This command replaces CRLF sequences with LF:
            sed -i $'s/\r$//' $log_file

            echo "log_file is $log_file"
            echo $log_file

            #Warning! No command, such as an echo are allowed between check and if, because this affects "$?" evaluation.
            check_test_results "$log_file" && out=0 || out=1
            if [ $out -eq 0 ]; then
                echo "Running $test_type test: $test_name --> RESULT=PASS" | tee -a $log_file
            else
                echo "Running $test_type test: $test_name --> RESULT=FAIL" | tee -a $log_file
                do_early_exit
            fi

            # If code coverage was enabled, check if it was successful
            if [ $coverage -ne 0 ]; then
                # Check if code coverage was successful
                if grep -q -c "Summary coverage rate" $log_file; then
                    echo "Gathering code coverage for $test_type test: $test_name --> SUCCESSFUL" | tee -a $log_file
                else
                    echo "Gathering code coverage for $test_type test: $test_name --> NOT SUCCESSFUL" | tee -a $log_file
                fi
            fi

            echo "Test was executed in this run" | tee -a $log_file
            #pid_01=$(pidof qemu-system-x86_64)
            #if [ -z "$pid_01" ]; then
            #    echo ERROR: Failed to stop process qemu-system-x86_64
            #else
            #    kill "$pid_01"
            #    echo Stopped process qemu-system-x86_64 
            #fi
            echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++" | tee -a $log_file

            echo $'\n--------------------------------------------------------------------------------' | tee -a $log_file
            echo "Running finished for $test_type test: $test_name --> executables: ${test_dep_names[@]} ${exec_array[@]}" | tee -a $log_file
            echo "--------------------------------------------------------------------------------" | tee -a $log_file
        else
            echo "$test_type test: No binary found for $test_name --> is excluded from test"
            echo "$1 is not available"
        fi

    fi
}

# Function to accumulate test coverage
accumulate_test_coverage()
{
    echo "--------------------------------------------------------------------------------"
    echo "Acumulating test coverage for $(test_variant_folder_name)..."
    echo "--------------------------------------------------------------------------------"

    # Location of the compilation output
    test_build_folder="$PWD"/"$(test_bin_folder_name)"/"$(test_variant_folder_name)"/build/deliverables/
    # Location of the lcov-info files
    coverage_info_folder="$PWD"/"$(test_bin_folder_name)"/"$(test_variant_folder_name)"/coverage/_info_files
    # Location/Filename of the accumulated lcov-info file
    exmd_coverage_file="$coverage_info_folder"/rb-exmd.info
    # Folder for the summary of the code coverage
    summary_folder="$PWD"/"$(test_bin_folder_name)"/"$(test_variant_folder_name)"/coverage/summary/

    # remove rb-exmd.info file --> needs to be recreated
    rm -f $exmd_coverage_file
    # remove summary folder
    rm -rf $summary_folder

    # create initial rb-exmd.info file
    lcov --rc lcov_branch_coverage=1 -c -i -d $test_build_folder -o $exmd_coverage_file

    # loop through all .info files and combine to a single file
    for filename in "$coverage_info_folder"/*.info; do
        if [ ! "$filename" = "$exmd_coverage_file" ]; then
            # accumulate
            lcov --rc lcov_branch_coverage=1 -a $exmd_coverage_file -a $filename -o $exmd_coverage_file
        fi
    done

    # Remove unwanted traces
    lcov --rc lcov_branch_coverage=1 -r $exmd_coverage_file '*/target/qnx7/usr/*' '/usr/lib/*' '*_dep_QNX_x86_64/*' '*/test/*' '*/test_framework/*' -o $exmd_coverage_file

    # create folder for summary
    mkdir -p $summary_folder

    # generate html files
    genhtml $exmd_coverage_file --output-directory=$summary_folder --branch-coverage --rc lcov_branch_coverage=1 --no-function-coverage
}

# Check if we have any tab characters inside our repo.
# We will abort with error code when we found any.
# Exclusions:
#   - any files from build process and binary files.
#   - source code of google test framework (as this is not our code), please note we need second grep command here as
#       folder exclusions only works on a first level (i.e. we can exclude entire test folder or nothing)
tabs_check()
{
    if grep --exclude-dir=sca_tools_package --exclude-dir=cfg --exclude-dir=_* --exclude-dir=QAF_9012019 --exclude=.project --exclude=init_tools.* --exclude=build_vrteb.* --exclude=Jenkinsfile_VRTE_exm-aap-execution-manager -P -I -nHr "\t" * | grep -v '^test/OSS/'; then
        echo "Tabs are NOT allowed!!! Please remove them."
        exit 3
    fi
}

show_help()
{
    echo "Build and run tests of the $component_name component.

Usage: ${0##*/} {options} {build_operation}

Options are:
    -h              Display this help and exit.
    -o target_os    Suported OS - ${supported_os[@]}.
    -w target_hw    Suported HW - ${supported_hw[@]}.
    -t test_type    only execute tests that belongs to a particular test type.
    -n test_name    only execute tests that have a particular test name.
    -e              \"early exit\" (with error code) when build or run error is detected.
                    When this option is active the script will stop and exit immediately
                    after an build or run error is detected.
    -d              Allow running in Cloudia container environment. Requires modifications of IP address and port, as well as adjusting startup and shutdown.
    -E              Will run the test only if it has previously failed or has not been executed
    -D debug_level  Supported levels:
                        NONE
                        ERROR
                        WARNING
                        INFO
                        DEBUG
                    The debug_level may be specified in upper or lower case and
                    abbreviations are acceptable, for example -Dw or -D Err.
    -B              Build type. Possible values: RELEASE (default), DEBUG, COVERAGE.
    -C              Configuration type. Possible values: ECUCFG (default), MANUAL
    -L              Supported logger. Possible values: ARALOG (default), PRINTF, SLOGGER
-A              Supported Autosar versions. Possible values: R1810 , R1911 (default), R1911
If no target_os is specified, ${supported_os[0]} will be used.
If no target_hw is specified, ${supported_hw[0]} will be used.
If no test_type and no test_name is specified, all tests will be executed.
If no debug_level is specified NONE will be used.

Build operations are:
    clean           Clean all build and run artefacts.
                    Essentially this will remove the working folder for this script.
                    WARNING: This command ignores the \"-t\" and \"-n\" flags!
    clean_vm        Clean all saved virtual machines images.
                    Please note that those images will be created on the fly
                    (if they don't exist) whenever the run operation is performed.
                    WARNING: This command ignores the \"-o\" and \"-w\" flags!.
    clean_cov       Clean the coverage files
    build           Build all needed artefacts.
    run             Run all requested tests incl. preparation.
If no build operation is specified then build, prepare and run (in that order) is performed.
Note that to produce coverage data the -C option must be given for both build and run."
}

# Function to return the index of a string in an array.
# The array is passed by reference as the first argument.
# The string passed by value as the second argument.
# Returns 255 if not found; array must be less than 256 in length.
get_index()
{
    local search_string=$1
    shift
    local get_index_local_array=("$@")
    for i in ${!get_index_local_array[@]}
    do
        [[ "${get_index_local_array[$i]}" = "$search_string" ]] && return $i
    done
    return 255
}

# Check if the OS name passed as a first param is listed inside supported_os array
# If yes: set the target_os accordingly
# else: return error
search_and_set_os()
{
    get_index $1 "${supported_os[@]}"
    if [ $? -ne 255 ]; then
        target_os=$1
        return 0
    fi

    # error not supported OS
    return 1
}

# Check if the hw name passed as a first param is listed inside supported_hw array
# If yes: set the target_hw accordingly
# else: return error
search_and_set_hw()
{
    get_index $1 "${supported_hw[@]}"
    if [ $? -ne 255 ]; then
        target_hw=$1
        # return success
        return 0
    fi

    # error not supported hw
    return 1
}

# Calculate the IP address we need to use for the target based upon the values of
# $1 (OS) and $2 (HW), allowing up to 10 different types of OS.
# Note that valid combinations of OS and hardware are defined in the supported_combos
# array, and if the combination isn't in the array then we retun an error. The index
# in that array is used to select the ip address from another array, supported_ip.
validate_and_set_ip()
{
    get_index "$1 $2" "${supported_combos[@]}"
    combo_index=$?
    if [ $combo_index -eq 255 ] ; then
        echo "$1 on $2 is not a supported OS and h/w combination"
        return 1
    fi

    export remote_ip="${combo_addresses[$combo_index]}"
    export remote_port="${combo_ports[$combo_index]}"
    return 0
}


#======================================================================================================================
#======================================================================================================================
# parse params
had_O_option=0
run_in_docker=0
while getopts ":het:n:o:w:B:L:C:A:D:dE" opt; do
    case $opt in
        B)
            build_type="$OPTARG"

            if [ "$OPTARG" == "RELEASE" ]; then
                opt_level=OPT_LEVEL_RELEASE
            elif [ "$OPTARG" == "DEBUG" ]; then
                opt_level=OPT_LEVEL_DEBUG
            elif [ "$OPTARG" == "COVERAGE" ]; then
                opt_level=OPT_LEVEL_COVERAGE
                coverage=1
            else
                echo "Specified build: $OPTARG is not supported"
                show_help
                exit 1
            fi

            echo "Build type: $build_type"
            ;;
        C)
            if [ "$OPTARG" == "ECUCFG" ]; then
                config_type=ECUCFG
            elif [ "$OPTARG" == "MANUAL" ]; then
                config_type=MANUAL
            else
                echo "Specified config type $OPTARG is not supported"
                show_help
                exit 1
            fi

            echo "Config type: $config_type"
            ;;
        L)
            if [ "$OPTARG" == "ARALOG" ]; then
                logger_type=ARALOG
            elif [ "$OPTARG" == "PRINTF" ]; then
                logger_type=PRINTF
            elif [ "$OPTARG" == "SLOGGER" ]; then
                logger_type=SLOGGER
            else
                echo "Specified logger: $OPTARG is not supported"
                show_help
                exit 1
            fi

            echo "Logger: $logger_type"
            ;;
        A)
            if [ "$OPTARG" == "R1810" ]; then
                ar_version=R1810
            elif [ "$OPTARG" == "R1911" ]; then
                ar_version=R1911
            elif [ "$OPTARG" == "R2011" ]; then
                ar_version=R2011
            elif [ "$OPTARG" == "R2111" ]; then
                ar_version=R2111
            else
                echo "Specified Autosar Version: $OPTARG is not supported"
                show_help
                exit 1
            fi

            echo "Autosar version: $ar_version"
            ;;
        o)
            search_and_set_os "$OPTARG"
            if [ "$?" -ne 0 ]; then
                echo "Specified OS architecture: $OPTARG is not supported"
                show_help
                exit 1
            fi

            echo "Compiling for target OS: $target_os"
            ;;
        w)
            search_and_set_hw "$OPTARG"
            if [ "$?" -ne 0 ]; then
                echo "Specified HW type: $OPTARG is not supported"
                show_help
                exit 1
            fi

            echo "Compiling for target HW: $target_hw"
            ;;
        t)
            test_type_filter=$OPTARG
            echo "Filtering for test type: $test_type_filter"
            ;;
        n)
            test_name_filter=$OPTARG
            echo "Filtering for test name: $test_name_filter"
            ;;
        h)
            show_help
            exit 0
            ;;
        e)
            early_exit=false
            echo '"early exit" option active, will exit after first build or run error is detected.'
            ;;
        E)
            test_rerun=1
            echo "Will only run tests which have previously failed or have not been executed yet"
            ;;
        D)
            debug_level=""
            # allow upper or lower case, and unambiguous abbreviations for debug level
            for m in NONE INFO WARNING ERROR DEBUG; do
                 if [[ "$m" =~ ^${OPTARG^^}.* ]]; then
                    if [ -n "$debug_level" ] ; then
                        debug_level=""
                        break
                    else
                        debug_level=DEBUG_LEVEL_$m
                    fi
                fi
            done
            if [[ -z "$debug_level" ]] ; then
                echo "Debug level \"$OPTARG\" is not supported"
                show_help
                exit 1
            else
                echo "Using DEBUG_LEVEL: $debug_level"
            fi
            ;;
        d)
            #Special option to change parameters to execute in docker! 
            echo "tests running in docker .."
            run_in_docker=1
            ;;
        \?)
            echo "Invalid parameter passed: -$OPTARG" >&2
            echo""
            show_help
            exit 1
            ;;
        :)
            echo "Parameter -$OPTARG requires an argument." >&2
            echo""
            show_help
            exit 1
            ;;
    esac
done

# Now we have the target_os and target_hw defined, check that they are
# a valid combination and set the remote ip address to use:
if [ $run_in_docker -eq 1 ]; then
    remote_ip="127.0.0.1"
    remote_port="2210"
    echo "Using remote IP address: $remote_ip:$remote_port"
else
    if validate_and_set_ip $target_os $target_hw ; then
        echo "Using remote IP address: $remote_ip:$remote_port"
    else
         exit 1
    fi
fi


# If target_os is Linux and target_hw is aarch64, we must set-up the toolchain here:
if [ "$target_os" = "Linux" -a "$target_hw" = "vm_aarch64" ] ; then
    if [ -r /opt/6i/2.4.3/environment-setup-aarch64-vrte-linux ]; then
            . /opt/6i/2.4.3/environment-setup-aarch64-vrte-linux
    else
        echo "You do not have the toolchain v2.4.3 for aarch64-vrte-linux in the expected place"
        echo "Please install from https://rb-artifactory.bosch.com/artifactory/list/vrte-release-local/SDKs/Linux/linux_aarch64_sdk/linux_aarch64_sdk-R18-07-PL-B.zip"
        exit 1
    fi
fi

target_hw_without_vm=$(echo $target_hw | sed -e 's/^vm_//')
export RB_VRTE_dependencies="${ROOT_DIR}/_dep_${target_os}_${target_hw_without_vm}"

# remove options processed by the getopts from the parameters list
shift $((OPTIND -1))

# parsing the build_operation:
# this script is expecting only a single argument (build_operation)
# thus we do not want users to specify anything after this on the command line
# in order to discover user mistakes we do a trick: concatenate all arguments together
# we are expecting that we will only have one argument, thus this will give us a proper build operation
# if not then this will be an error and we should fall in the default option
case "$@" in
    "clean" )
        echo "Performing clean: removing the $PWD/"$(test_bin_folder_name)" folder."
        rm -rf "$PWD/"$(test_bin_folder_name)""
        exit 0
        ;;
    "clean_vm" )
        echo "Performing clean_vm - removing following images:"
        # lets assume that all our supported combinations have corresponding vm target
        # if this is not the case, then we may be doing something wrong...
        # Note the syntax used in this for loop:
        #   "${supported_combos[@]}" expands to a sequence of strings, each quoted
        #   "${supported_combos[*]}" would expand to one quoted string
        # without the quotes around the expression, the loop would iterate over the contents of the array elements delimited by the spaces.
        for combo in "${supported_combos[@]}"
        do
            # Note that $combo expands to two parameters for qemu-target.sh, the OS and HW strings.
            # When the third parameter is "clean_vm", the fourth is not required.
            $test_framework_path/qemu-target.sh $combo clean_vm
        done
        # when we update from one vm image to another the ssh keys will change
        # this will cause troubles on ssh connection
        # lets fix this here by removing cached keys for a given IP address
        # the idea is that then you will simply do clean_vm command and this will be fixed
        echo 'Cleaning up ssh keys:'
        for i in ${combo_addresses[*]}
        do
            ssh-keygen -f "/home/$USER/.ssh/known_hosts" -R "$i"
        done
        exit 0
        ;;
    "build" )
        build_operation="build"
        # echo "vrteb build is already done for the tests"
        # exit 0
        ;;
    "run" )
        build_operation="run"
        ;;
    "" )
        echo "Build operation not specified, running the tests."
        build_operation=""
        echo "remote folder is: $remote_folder"
        echo "log_file is: $log_file"
        ;;
    * )
        # Default option (catching errors).
        echo "The \"$@\" is not a supported build operation!"
        echo ""
        show_help
        exit 4
        ;;
esac

# tabs are not allowed in our code, perform the check!
#tabs_check

# lets keep track of processed tests, in the test_array we will store build folders of the tests
test_counter=0
test_array=()
# lets count how many tests we have in total
total_test_number=0

# to find a test we will iterate over the test folder, which should have structure as follow:
#
# test
# |-- common (test support folder --> should contain code that is common across tests, e.g. stubs)
# |   |-- test_support.cpp
# |   `-- test_support.hpp
# |-- component (test type 1)
# |   |-- exm   (test name 1)
# |   |-- scl   (test name 2)
# |   `-- sft   (test name 3)
# `-- unit             (test type 2)
#     |-- ArgvTest     (test name 1)
#     |-- Dependency   (test name 2)
#     `-- ExecutorTest (test name 3)
#
# once we found test subfolder we will execute the test


if [ "$build_operation" == "build" ] || [ "$build_operation" == "" ]; then
    #Build everything, but just once for the current target HW_OS combo
    test_builder || exit 1
fi

for test_type_folder in tests/*; do
    if [ ! -d "$test_type_folder" ] ; then
        # not a folder, so skip it
        continue
    fi

    for test_name_folder in $test_type_folder/*; do
        if [ ! -d "$test_name_folder" ] ; then
            # not a folder, so skip it
            continue
        fi

        # we found a test!
        if [[ $test_type_folder =~ $test_type_regex ]]; then
            test_type="${BASH_REMATCH[1]}"
        else
            echo No test type, something is really broken!
            exit 2
        fi
        if [[ $test_name_folder =~ $test_name_regex ]]; then
            test_name="${BASH_REMATCH[1]}"
        else
            echo No test name, something is really broken!
            exit 2
        fi

        # parse the CMakeLists.txt files inside test folder
        # and check if we have executables
        # i.e. we found a test
        exec_counter=0
        exec_array=()
        for file_name in $(find $test_name_folder -name CMakeLists.txt); do
            while read text_line; do
                if [[ $text_line =~ $executable_name_regex ]] || [[ $text_line =~ $qt_name_regex ]]; then
                    exec_array[exec_counter]="${BASH_REMATCH[1]}"
                    (( ++exec_counter ))
                fi
            done < $file_name
        done

        # if exec_array length is bigger than zero then we have a test
        if (( ${#exec_array[@]} > 0 )); then
            (( ++total_test_number ))

            # apply the filters
            execute_test=0
            if [ "$test_type_filter" == "" ] && [ "$test_name_filter" == "" ]; then
                execute_test=1
            elif [ "$test_type_filter" == "$test_type" ] && [ "$test_name_filter" == "" ]; then
                execute_test=1
            elif [ "$test_type_filter" == "" ] && [ "$test_name_filter" == "$test_name" ]; then
                execute_test=1
            elif [ "$test_type_filter" == "$test_type" ] && [ "$test_name_filter" == "$test_name" ]; then
                execute_test=1
            fi

            # lets run it
            if [ "$execute_test" -eq "1" ]; then
                test_array[test_counter]="$PWD/"$(test_bin_folder_name)"/tests/${test_type}/${test_name}/"

                # lets give user a chance to adjust the dependencies
                if [ "$(type -t adjust_test_instructions)" = 'function' ]; then
                    # function is defined so lets call it
                    adjust_test_instructions
                fi

                if [ "$build_operation" == "run" ] || [ "$build_operation" == "" ]; then
                    #Copy all files of the specific test and the bin folder
                    test_runner "${test_array[$test_counter]}" $PWD/"$(test_bin_folder_name)"/exm-aap-execution-manager/bin
                fi

                # >>>> below test info was planned to be used, but another way of solving the problem emerged <<<<
                # >>>>                             maybe can be used in the future                           <<<<
                # saving info about test
                # file will have the following structure:
                # 1st line: test type
                # 2nd line: test name
                # 3rd line: sha256 hash value over the following: "$test_type $test_name"
                # 4th line: number executables
                # 5th line: sha256 hash value over the exec_array (list of the executables)
                # 6th and following lines: list of executables --> single executable name per line
                if [ -x ${test_array[$test_counter]} ]; then # run only if the test binary is available - WA for MINI version of test
                    echo " "
                    echo "$test_type" > ${test_array[$test_counter]}/test_info.txt
                    echo "$test_name" >> ${test_array[$test_counter]}/test_info.txt
                    echo -n "$test_type $test_name" | sha256sum >> ${test_array[$test_counter]}/test_info.txt
                    echo "${#exec_array[@]}" >> ${test_array[$test_counter]}/test_info.txt
                    echo -n "${exec_array[@]}" | sha256sum >> ${test_array[$test_counter]}/test_info.txt
                    # print array to file
                    printf "%s\n" "${exec_array[@]}" >> ${test_array[$test_counter]}/test_info.txt
                fi
                (( ++test_counter ))
            fi
        fi
    done
done


# Collecting results.
# Log to file, but print whole file to console in the end.
# Add test type (set with -t) to the filename. This is required for cloudia.
testResultFile="$(test_bin_folder_name)"/tests/exm_${test_type_filter}_test_results.log

echo $'\n--------------------------------------------------------------------------------' > $testResultFile

if (( $test_counter == 1 )); then
    tmp_string="test"
else
    tmp_string="tests"
fi

echo $'\n================================================================================' > $testResultFile
echo "Summary of ${test_type_filter} test results" >> $testResultFile
echo "Aggregated results for $test_counter $tmp_string out of $total_test_number total."  >> $testResultFile
echo "Date: " $(date) >> $testResultFile
echo $'================================================================================' >> $testResultFile

# if [ "$build_operation" == "build" ] || [ "$build_operation" == "" ]; then
#     # printing info if build was requested
#     if [ -e ""$(test_bin_folder_name)"/$(test_variant_folder_name)/build/build.log" ]; then
#         tail -7 ""$(test_bin_folder_name)"/$(test_variant_folder_name)/build/build.log" | head -2 >> $testResultFile
#     else
#         echo "build.log doesn't exist --> RESULT=FAIL" >> $testResultFile
#     fi
# fi

if [ "$build_operation" == "run" ] || [ "$build_operation" == "" ]; then
    # printing info only if run was requested.
    for i in "${test_array[@]}"
    do
        if [ -x $i ]; then
            echo $'\n================================================================================' >> $testResultFile
            echo $i >> $testResultFile
 #           if [ -e "$i/run.log" ]; then
 #              tail -8 "$i/run.log" | head -3  >> $testResultFile
 #           else
 #               echo "run.log doesn't exist --> RESULT=FAIL"  >> $testResultFile
 #           fi
            echo "please refer to thr individual test log for pass/fail"
            echo "================================================================================"  >> $testResultFile
        fi
    done
fi

echo " "
cat $testResultFile

echo $'\n--------------------------------------------------------------------------------'
echo "Aggregated report end."
echo "--------------------------------------------------------------------------------"

if [ $coverage -ne 0 ]; then
    accumulate_test_coverage > /dev/null 2>&1
fi

#############################################################################################################
