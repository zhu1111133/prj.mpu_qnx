#!/bin/bash

#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************

#####################################################################################################################
# test_framework_cfg.sh
# ----------------------------------------------------------
# Script that is the common configuration for all files used by the test_framework (needs to be sourced).
# This concerns folder names/locations and various other parameters
# 
# It is necessary to set the variable "test_framework_cfg_dir" before sourcing this script
# This script needs to be located one folder-level above the test_framework-folder
#
#####################################################################################################################

#####################################################################################################################
# TestframeworkCFG_PRJ_setup_variables()
# ----------------------------------------------------------
# 
# MANDATORY
# 
# Sets up all necessary variables and paths which are to be used by the test_framework
#####################################################################################################################
TestframeworkCFG_PRJ_setup_variables()
{    
    ##### MANDATORY SETTINGS: ######
    # Path to the test framework configuration file
    test_framework_dir="$test_framework_cfg_dir/test_framework" 
    # Path to the root directory
    root_folder=$test_framework_cfg_dir/..
    # Get the configuration of the test framework 
    . $test_framework_dir/test_framework_cfg_general.sh
    # Setup the variables
    TestframeworkCFG_GEN_setup_variables
    
    ##### OPTIONAL SETTINGS: ######
    # Timeouts for test-setup and -execution (in seconds)
    test_setup_timeout=240
    test_execution_timeout=600    
}

#####################################################################################################################
# TestframeworkCFG_PRJ_setup_Test_folders()
# ----------------------------------------------------------
# 
# MANDATORY
# 
# Sets where the folder containing the tests is located
#####################################################################################################################
TestframeworkCFG_PRJ_setup_Test_folders()
{    
    ##### MANDATORY SETTINGS: ######
    # Location of the test folder
    test_installation_folder="$install_dir/share/tests"
    # Integration test folder
    test_type_folder_array=( "VRTE_CT" "VRTE_DSOMEIP_INT" "VRTE_INT" "VRTE_ST" "VRTE_UT" )

    # DSOMEIP integration test type
    dsomeip_integration_test_type="VRTE_DSOMEIP_INT"
    # Integration test type
    integration_test_type="VRTE_INT"
    # System test type
    system_test_type="VRTE_ST"
    # Component test type
    component_test_type="VRTE_CT"
    # Unit test type
    unit_test_type="VRTE_UT"
}

#####################################################################################################################
# TestframeworkCFG_PRJ_load_network_cfg()
# ----------------------------------------------------------
# 
# OPTIONAL
# 
# The network configuration
#####################################################################################################################
TestframeworkCFG_PRJ_load_network_cfg()
{
    ##### OPTIONAL SETTINGS: ######
    # Maximum number of virtual machines
    max_machines=12
    # Start ID of VMs
    start_id=10
}

#####################################################################################################################
# TestframeworkCFG_PRJ_startup_cfg()
# ----------------------------------------------------------
# 
# OPTIONAL
# 
# Enter what applications you want to start
#
# Need to be entered as follows:
#     startup_app+=( <your application + args> )
# 
# For example:
#     startup_app+=( "rb-exmd -t 5000" )
# 
# The startup order is 
#####################################################################################################################
TestframeworkCFG_PRJ_startup_cfg()
{
    def_cfg_file="$test_framework_dir/startup_cfg_file"
    test_cfg_file="$test_framework_dir/../tests/$integration_test_type/$cur_test/cfg/startup_cfg_file"

    # For intergration tests a test specific startup config file can be provided
    if [ $cur_test_type == "$integration_test_type" ]; then
        if [ -f  $test_cfg_file ]; then
            startup_cfg_file=$test_cfg_file
        else
            startup_cfg_file=$def_cfg_file
        fi
    else
        startup_cfg_file=$def_cfg_file
    fi

    # We work on a temp cfg file, so that the original is kept unchanged
    rm -rf "$test_framework_dir/startup_cfg_file_TMP"
    cp $startup_cfg_file "$test_framework_dir/startup_cfg_file_TMP"
    startup_cfg_file="$test_framework_dir/startup_cfg_file_TMP"

# cat > $startup_cfg_file << EOF
# ###### START ######
# $appname_cfg="RouDi"
# $waitstr_cfg=Error reporting RouDi state to ExM!

# $appname_cfg="service_discovery_manager"
# $waitstr_cfg=loading configuration file

# $appname_cfg=someip_domain_gateway
# $waitstr_cfg=someip gateway version
# ###### END ######
# EOF



# ###### START ######
# $appname_cfg="RouDi"
# $waitstr_cfg="Error reporting RouDi state to ExM!"
# $args_cfg="arg1"
# $args_cfg=-n arg2
# $envvar_cfg="RouDi_KEY1=VALA"
# $envvar_cfg="RouDi_KEY2=VALB"
# $srcname_cfg=/usr/bin

# $appname_cfg=someip_domain_gateway
# $envvar_cfg="gateway_cfg=HELLO_GATEWAY"
# $waitstr_cfg="Starting vsomeip application"
# $srcname_cfg=/usr/bin

# $appname_cfg=nm_app
# $envvar_cfg="key_nm=NETWORKMANAGER"
# $envvar_cfg=key_nm2=EEEE
# $waitstr_cfg="Starting Network_manager"
# $srcname_cfg=/usr/bin

# ###### END ######

}

#####################################################################################################################
# TestframeworkCFG_PRJ_predeploy_cfg())
# ----------------------------------------------------------
# 
# OPTIONAL
# 
# Contains the files which need to be copied (incl. their destination) - (script needs to be sourced)
# The pattern shall be that the source file is in one line and the destination in the next
# The following is an example configuration.
#
# Example 1:
# -----------
# $dependency_folder_name/rb-com/bin/*
# /usr/bin
# This will move the content from rb-com/bin (in the dependency folder) into /usr/bin
#
# Example 2:
# -----------
# $dependency_folder_name/usr/lib/*.so
# /usr/lib
# This will move all the shared objects from usr/lib (in the dependency folder) to /usr/lib
#
# Fill in your configuration after the "Start":
#
#####################################################################################################################
TestframeworkCFG_PRJ_predeploy_cfg()
{
    predeploy_cfg_file="$test_framework_dir/_predeploy_cfg_TMP"
    rm -rf $predeploy_cfg_file
    cp $build_dir/test_framework/dep_cfg_file $predeploy_cfg_file
}
