#!/bin/bash
#
# \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
#

#
# TODO: Currently a clean is needed before you can switch from DEBUG to RELEASE build!
# TODO: Build folder "build" is Currently FIXED ... using a variable would be better
# TODO: currently combining of different parameter is not working

MY_SCRIPT_VERSION="0.1.0"

MAKE_COMMAND="make"
MAKE_COMMAND_PARAM="VERBOSE=1"

#####################################################################################################################################################
# set default values (can be configured from command line)
#####################################################################################################################################################
BUILD_ENABLED=0
BUILD_MODE="d"
BUILD_GOOGLETESTS=0
BUILD_CODECOVERAGE=0
BUILD_CODECOVERAGE_GCOV=0
BUILD_MAKE_THREADS="8"
BUILD_CLEAN_BUILDFOLDER=0
BUILD_FORCE_REMOVE=0
BUILD_ECLIPSE_WORKSPACE=0

BUILD_TOOLCHAIN_FILE=""
BUILD_TOOLCHAIN_FILE_SET=0

BUILD_CUSTOMCONFIG_FILE=""
BUILD_CUSTOMCONFIG_FILE_SET=0

SCRIPT=`basename ${BASH_SOURCE[0]}`


#####################################################################################################################################################
# Help function
#####################################################################################################################################################
function HELP {
    echo -e "#########################"
    echo -e "#  Usage of ${SCRIPT}"
    echo -e "#  Version: ${MY_SCRIPT_VERSION} "
    echo -e "#########################"
    echo -e " "
    echo -e "- To create and build diag_core in DEBUG mode call:"
    echo -e "    ${SCRIPT} -b d "
    echo -e "- To create and build diag_core in RELEASE mode call:"
    echo -e "    ${SCRIPT} -b r "
    echo -e "- To create and build diag_core in RELEASE with DEBUG Info mode call:"
    echo -e "    ${SCRIPT} -b rd "

    echo -e "- To create and build diag_core in DEBUG mode with Unittests and use 12 threads for make call:"
    echo -e "    ${SCRIPT} -b d -g -j 12"

    echo -e "- To create code coverage we have to build diag_core in DEBUG mode with GoogleTest enabled:"
    echo -e "    ${SCRIPT} -b c "
    echo -e "- To create code coverage we have to build diag_core in DEBUG mode with GoogleTest enabled and using GCov/LCov for coverage generation:"
    echo -e "    ${SCRIPT} -b g "

    echo -e "- To create and build diag_core in DEBUG mode using a Toolchain-File call:"
    echo -e "    ${SCRIPT} -b d -t /PATH/TO/Toolchain-x86_64-pc-nto-qnx7.0.0.cmake"
    
    echo -e "- To create and build diag_core in DEBUG mode using a Toolchain-File and a Custom Configuration-File call:"
    echo -e "    ${SCRIPT} -b d -t /PATH/TO/Toolchain-x86_64-pc-nto-qnx7.0.0.cmake -i /This/is/my/CustomConfigFile.cmake"

    echo -e "- To clean up old builds call:"
    echo -e "    ${SCRIPT} -c"
    echo -e "    ${SCRIPT} -c -f"
    echo -e " "
    echo -e " "  
    echo -e "The following build switches/options are recognized: "
    echo -e " -b [r,d] --Sets the build mode: Parameteroptions:"
    echo -e "     r -- release"
    echo -e "     d -- debug"
    echo -e " -e -- Will generate Eclipse Workspace "
    echo -e " -c -- Clean build folder. [!!!Attention: Folder  ROOT_FOLDER/build  will be removed!!! "
    echo -e " -f -- Needs -c flag. Time of 3 seconds before removing build folder will be ignored."
    echo -e " -g -- Enable Google Unit test build step "
    echo -e " -i -- Set a Custom Config file which will be used during building. "
    echo -e " -j [NUMBER] --Sets the number of parallel compiling threads used for make. (Default: 8) "
    echo -e " -t [FILE] -- Set the toolchain file to used for building with CMake "
    echo -e " -h --Displays this help message. No further functions are performed. "
    echo -e ""
    echo -e "Example: ${SCRIPT} -b r "
    echo -e ""

    exit 1
}

if [ 1 -gt $# ]
then 
    echo -e "Illegal number of parameters ... please read the Help Menu."
    HELP
fi

#####################################################################################################################################################
# Parse command line parameters
#####################################################################################################################################################

while getopts b:cefgi:j:ht: FLAG; do
    case $FLAG in
        b)
            BUILD_MODE=$OPTARG
            BUILD_ENABLED=1
            ;;
        c)
            BUILD_CLEAN_BUILDFOLDER=1
            ;;
        e)
            BUILD_ECLIPSE_WORKSPACE=1
            ;;
        i)
            BUILD_CUSTOMCONFIG_FILE=$OPTARG
            BUILD_CUSTOMCONFIG_FILE_SET=1
            ;;
        j)
            BUILD_MAKE_THREADS=$OPTARG
            ;;
        f)
            BUILD_FORCE_REMOVE=1
            ;;
        g)
            BUILD_GOOGLETESTS=1
            ;;
        t)
            BUILD_TOOLCHAIN_FILE=$OPTARG
            BUILD_TOOLCHAIN_FILE_SET=1
            ;;
        h)
            HELP
            ;;
        \?) #unrecognized option - show help
            echo -e \n"Option -${BOLD}$OPTARG${OFF} not allowed."
            HELP
            ;;
    esac
done

echo "######################### "
echo "# Build Script diagnose # "
echo "######################### "
echo ""

cwd=$(pwd)

#####################################################################################################################################################
# Clean current folder
#####################################################################################################################################################
function CleanupBuild 
{
    echo "!!! We will remove everything inside !!!"
    echo $PWD
    
    if [ "${BUILD_FORCE_REMOVE}" -eq "0" ]
    then
        echo "Press CTRL+C to abort within 3 seconds!";
        for sleepTimer in `seq 0 2`;
        do
            value=`expr 3 - $sleepTimer`;
            printf "$value ";
            sleep 1;
            printf ".. ";
        done
    fi
    
    printf "\n";
    
    # check if a Makefile exists, if true: call make clean 
    if [ -f "Makefile" ]
    then
        tmp_MAKE_COMMAND=${MAKE_COMMAND}
        tmp_MAKE_COMMAND+=" clean"
        echo "Calling " ${tmp_MAKE_COMMAND}
        eval ${tmp_MAKE_COMMAND}
        
        if [ $? -ne 0 ]; then
            echo "Calling make failed!";
            echo "Script will stop now ... ";
            exit 1;
        fi
    fi    
    
    # remove current directory
    rm -rf ${PWD}/*
        
    # go back to Start directory, needed for next for loop
    cd ${cwd}
}


# Check if ${i}/build exists.
# if not exist, then create folder
if [ ! -d "build" ]; then
    printf "Build folder does not exists, we will create it now ... ";
    mkdir -p "build";
        
    # check return value of mkdir
    if [ $? -ne 0 ]; then
        echo "Cant create folder!";
        echo "Script will stop now ... ";
        exit 1;
    fi
    printf "done \n";
fi


if cd build 2> /dev/null; 
then 
    echo "Switched to build folder."
else 
    echo "The directory doesn't exist"; 
    exit -1; 
fi

# Clear everything inside "build"
if [ ${BUILD_CLEAN_BUILDFOLDER} -eq 1 ]
then
    CleanupBuild
fi

if [ ${BUILD_ENABLED} -eq 1 ]
then
    
#     # Does a file named 'Makefile' exist in the working directory?
#     # If not we have to initialize cmake
#     if [ ! -f "Makefile" ]
#     then
#         echo "Makefile not found so we have to call cmake.";
        cmake_call_string="cmake";
        
        # detected build type
        if [ ${BUILD_MODE} == "d" ];
        then
            echo "Debug MODE";
            cmake_call_string+=" -DCMAKE_BUILD_TYPE=Debug ";
        elif [ ${BUILD_MODE} == "r" ]
        then
            echo "Release MODE";
            cmake_call_string+=" -DCMAKE_BUILD_TYPE=Release ";
        elif [ ${BUILD_MODE} == "rd" ]
        then
            echo "Release with Debug Info MODE";
            cmake_call_string+=" -DCMAKE_BUILD_TYPE=RelWithDebInfo ";
        elif [ ${BUILD_MODE} == "g" ]
        then
            echo "Debug MODE with CodeCoverage and GoogleTest";
            cmake_call_string+=" -DCMAKE_BUILD_TYPE=Debug ";
            BUILD_GOOGLETESTS=1
            BUILD_CODECOVERAGE=1
            BUILD_CODECOVERAGE_GCOV=1
        elif [ ${BUILD_MODE} == "c" ]
        then
            echo "Debug MODE with CodeCoverage and GoogleTest";
            cmake_call_string+=" -DCMAKE_BUILD_TYPE=Debug ";
            BUILD_GOOGLETESTS=1
            BUILD_CODECOVERAGE=1
        else
            echo "Unsupported Build mode!"
            echo ""
            
            # show help menu
            HELP;
            
            exit 1;
        fi
        
        # Should we create a Eclipse Workspace
        if [ ${BUILD_ECLIPSE_WORKSPACE} -eq 1 ];
        then
            echo "Building Eclipse Workspace.";
            cmake_call_string+=" -G \"Eclipse CDT4 - Unix Makefiles\" "
        fi
        
        # Check if we should build unit tests
        if [ ${BUILD_GOOGLETESTS} -eq 1 ]; 
        then
            echo "Building Unit Tests is activated.";
            cmake_call_string+=" -DBUILD_TESTING=ON -DCMAKE_DEBUG_POSTFIX:STRING= ";
        fi
        
        # Check if we should use GCov for code coverage analyse
        if [ ${BUILD_CODECOVERAGE_GCOV} -eq 1 ]; 
        then
            echo "Building Code Coverage is activated.";
            cmake_call_string+=" -DBUILD_COVERAGE:STRING=gcov ";
            cmake_call_string+=" -DBUILD_COVERAGE_GCovTarget=ON ";
        fi

        # Check if we should build code coverage
        if [ ${BUILD_CODECOVERAGE} -eq 1 ]; 
        then
            echo "Building Code Coverage is activated.";
            cmake_call_string+=" -DBUILD_COVERAGE:STRING=gcov ";
        fi
        
        # Check if we should use a Toolchain file for building
        if [ ${BUILD_TOOLCHAIN_FILE_SET} -eq 1 ]; 
        then
            echo "Building Using Toolchain File is activated.";
            cmake_call_string+=" -DCMAKE_TOOLCHAIN_FILE=${BUILD_TOOLCHAIN_FILE} ";
        fi

        # Check if we should use a Custom Config file for building
        if [ ${BUILD_CUSTOMCONFIG_FILE_SET} -eq 1 ]; 
        then
            echo "Building Using Custom Config File is activated.";
            cmake_call_string+=" -DCUSTOM_CONFIG_FILE=${BUILD_CUSTOMCONFIG_FILE} ";
        fi
        
        # set parent folder as source for cmake
        cmake_call_string+=" .. ";
        echo "${cmake_call_string}";
        eval ${cmake_call_string};

        # check return value of cmake_call_string
        if [ $? -ne 0 ]; then
            echo "Calling cmake failed!";
            echo "Script will stop now ... ";
            exit 1;
        fi
        
        printf "done \n";
#     else
#         echo "#########################################################################################";
#         echo "# Makefile found";
#         echo "# Please note: If you want to change from RELEASE to DEBUG or vice versa call clean first";
#         echo "######################################################################################### ";
#     fi
    
    tmp_MAKE_COMMAND=${MAKE_COMMAND}
    tmp_MAKE_COMMAND+=" -j"
    tmp_MAKE_COMMAND+=${BUILD_MAKE_THREADS}
    tmp_MAKE_COMMAND+=" "
    tmp_MAKE_COMMAND+=${MAKE_COMMAND_PARAM}
    echo "Calling " ${tmp_MAKE_COMMAND}
    eval ${tmp_MAKE_COMMAND} # 2>&1 | tee outfile.txt
    if [ $? -ne 0 ]; then
        echo "Calling make failed!";
        echo "Script will stop now ... ";
        exit 1;
    fi
    
fi
   
# or do whatever with individual element of the array
cd ${cwd}

