#!/bin/bash
#####################################################################################################
##                                                                                                 ##
##                                                                                                 ##
##   ETAS GmbH                                                                                     ##
##                                                                                                 ##
##                                                                                                 ##
##   Author     : ETAS-VOS/XPC Development Team                                                    ##
##   Department : ETAS-VOS/XPC-TL                                                                  ##
##   Version    : 1.0.0                                                                            ##
##   Date       : 02.2023                                                                          ##
##                                                                                                 ##
##                                                                                                 ##
##                        Copyright (c) 2023 ETAS GmbH. All rights reserved.                       ##
## The reproduction, distribution and utilization of this document as well as the communication    ##
## of its contents to others without explicit authorization is prohibited. Offenders will be held  ##
## liable for the payment of damages. All rights reserved in the event of the grant of a patent,   ##
## utility model or design.                                                                        ##
#####################################################################################################
#                                                                                                   #
# This is the central script used to invoke the VRTE SW Build processing.                           #
#                                                                                                   #
#####################################################################################################



#####################################################################################################
#                                                                                                   #
# General setup                          															#
#                                                                                                   #
#####################################################################################################
setup()
{
  # Get current VRTEB dir and add VRTEB location to path. 
  export RB_VRTE_BUILD_HOME="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null 2>&1 && pwd )"
  
  # Set the default path to the QNX sdk.
  if [ -z ${RB_VRTE_6I_SDK_QNX_HOME+x} ]; then export RB_VRTE_6I_SDK_QNX_HOME=~/qnx710; fi
  if [ -z ${RB_VRTE_6I_SDK_QNX_P2_HOME+x} ]; then export RB_VRTE_6I_SDK_QNX_P2_HOME=~/qnx700; fi
  if [ -z ${RB_VRTE_6I_SDK_QNX_P3_HOME+x} ]; then export RB_VRTE_6I_SDK_QNX_P3_HOME=~/qnx700; fi
  
  if [ -z ${RB_VRTE_6I_SDK_QNX8_HOME+x} ]; then export RB_VRTE_6I_SDK_QNX8_HOME=~/qnx800; fi
  
  
  # Set the default path to the gcc compiler for linux native archs.
  if [ -z ${RB_VRTE_6I_SDK_LINUX_N_HOME+x} ]; then export RB_VRTE_6I_SDK_LINUX_N_HOME=/usr/bin; fi
  
  # Set the default path to the gcc compiler for yocto linux archs.
  if [ -z ${RB_VRTE_6I_SDK_LINUX_X86_64_HOME+x} ]; then export RB_VRTE_6I_SDK_LINUX_X86_64_HOME=/opt/rta-vrte-linux/3.6.0; fi
  if [ -z ${RB_VRTE_6I_SDK_LINUX_AARCH64_HOME+x} ]; then export RB_VRTE_6I_SDK_LINUX_AARCH64_HOME=/opt/rta-vrte-linux/3.6.0; fi

  # Set the default path to the gcc compiler for horizon linux archs.
  if [ -z ${RB_VRTE_6I_SDK_LINUX_HORIZON_HOME+x} ]; then export RB_VRTE_6I_SDK_LINUX_HORIZON_HOME=~/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin; fi
  
  
  # Set the java home if TB_JAVA_JRE_HOME is defined
  if [ ! -z ${TB_JAVA_JRE_HOME+x} ]; then export RB_VRTEB_JAVA_JRE_HOME="$TB_JAVA_JRE_HOME"; fi
}

#####################################################################################################
#                                                                                                   #
# Non Toolbase                          															#
#                                                                                                   #
#####################################################################################################
setup_non_tb()
{
  # Get the VRTEB Version
  RB_VRTEB_VERSION=$(<"${RB_VRTE_BUILD_HOME}/VERSION")
  
  export PATH=$RB_VRTE_BUILD_HOME:$PATH
  
  RB_VRTE_TOOLS_HOME=$RB_VRTE_BUILD_HOME/../..
  
  # Make RB_VRTE_TOOLS_HOME an absolute path
  RB_VRTE_TOOLS_HOME="$( cd "${RB_VRTE_TOOLS_HOME}" && pwd )"
  
  
  #######################################
  #                                     #
  # Tools setup                         #
  #                                     #
  #######################################
  
  # Set the java home for non tb and middleware, RB_VRTEB_JAVA_JRE_HOME is not defined
  if [ -z ${RB_VRTEB_JAVA_JRE_HOME+x} ]; then export RB_VRTEB_JAVA_JRE_HOME="$RB_VRTE_TOOLS_HOME/java_jre"; fi
  
  
  # The following variables are references in vrteb.config, in windows set by
  # toolbase itself
  if [ -z ${TB_CMAKE_HOME+x} ]; then export TB_CMAKE_HOME="$RB_VRTE_TOOLS_HOME/cmake"; fi
  if [ -z ${TB_VRTE_FS_PROCESSOR_CLI_HOME+x} ]; then export TB_VRTE_FS_PROCESSOR_CLI_HOME="$RB_VRTE_TOOLS_HOME/vrte_fs_processor_cli"; fi
  if [ -z ${TB_DOXYGEN_VERSION+x} ]; then export TB_DOXYGEN_VERSION="1.8.9.1"; fi
  if [ -z ${TB_DOXYGEN_HOME+x} ]; then export TB_DOXYGEN_HOME="$RB_VRTE_TOOLS_HOME/doxygen"; fi
  
  
  #####################################################################################################
  #                                                                                                   #
  # Targert setup                                                                                     #
  #                                                                                                   #
  #####################################################################################################
  
  
  # set target specific paths
  RB_VRTE_VERSION=R25-03
  RB_VRTE_6i_HOME=/opt/VRTE/$RB_VRTE_VERSION
  RB_VRTE_6i_SDKS=$RB_VRTE_6i_HOME/SDKs
  
  
  # Default path for sdk for fs1
  if [ -z ${RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1+x} ]; then export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1="${RB_VRTE_6i_SDKS}/qnx_aarch64"; fi
  if [ -z ${RB_VRTE_6i_SDK_QNX_X86_64_TARGET_FS1+x} ]; then export RB_VRTE_6i_SDK_QNX_X86_64_TARGET_FS1="${RB_VRTE_6i_SDKS}/qnx_x86_64"; fi
  if [ -z ${RB_VRTE_6i_SDK_QNX8_AARCH64_TARGET_FS1+x} ]; then export RB_VRTE_6i_SDK_QNX8_AARCH64_TARGET_FS1="${RB_VRTE_6i_SDKS}/qnx8_aarch64"; fi
  if [ -z ${RB_VRTE_6i_SDK_QNX8_X86_64_TARGET_FS1+x} ]; then export RB_VRTE_6i_SDK_QNX8_X86_64_TARGET_FS1="${RB_VRTE_6i_SDKS}/qnx8_x86_64"; fi
  if [ -z ${RB_VRTE_6i_SDK_LINUX_AARCH64_TARGET_FS1+x} ]; then export RB_VRTE_6i_SDK_LINUX_AARCH64_TARGET_FS1="${RB_VRTE_6i_SDKS}/linux_aarch64"; fi
  if [ -z ${RB_VRTE_6i_SDK_LINUX_X86_64_TARGET_FS1+x} ]; then export RB_VRTE_6i_SDK_LINUX_X86_64_TARGET_FS1="${RB_VRTE_6i_SDKS}/linux_x86_64"; fi
  if [ -z ${RB_VRTE_6i_SDK_LINUX_HORIZON_AARCH64_TARGET_FS1+x} ]; then export RB_VRTE_6i_SDK_LINUX_HORIZON_AARCH64_TARGET_FS1="${RB_VRTE_6i_SDKS}/linux_horizon_aarch64"; fi
  
  # Define this variables to set a default sdk path for the domains
  # export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS2=
  # export RB_VRTE_6i_SDK_QNX_X86_64_TARGET_FS2=
  # export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_HS=
  # export RB_VRTE_6i_SDK_QNX_X86_64_TARGET_HS=

}
# Non Toolbase setup end


#####################################################################################################
#                                                                                                   #
# Start VRTEB                                                                                       #
#                                                                                                   #
#####################################################################################################
build()
{
  printf "################################################################################\n"
  printf "VRTE AUTOSAR Adaptive Softwarebuild Version -- ${RB_VRTEB_VERSION}\n"
  printf "################################################################################\n\n"
  
  
  if [ ! -d "$RB_VRTEB_JAVA_JRE_HOME" ]; then printf "Path to jave jre '$RB_VRTEB_JAVA_JRE_HOME' doesn't exist, set RB_VRTEB_JAVA_JRE_HOME to define one.\n"; fi
  
  if [ -z ${VRTEB_ADDITIONAL_JAVA_ARGS+x} ]; then
    # set VRTEB_ADDITIONAL_JAVA_ARGS variable with empty value to avoid unbound error when sourcing activate.sh
    # If no additional arguments are defined then set the heap min and max allocation memory
    VRTEB_ADDITIONAL_JAVA_ARGS="-Xms128m -Xmx4096m"
  fi

  # the JRE has to be packaged within the delivery
  $RB_VRTEB_JAVA_JRE_HOME/bin/java $VRTEB_ADDITIONAL_JAVA_ARGS -Dcom.bosch.vrte.build.arch_config_path=$RB_VRTE_BUILD_HOME/compiler_suites/linux -Dcom.bosch.vrte.build.build_config_file=$RB_VRTE_BUILD_HOME/vrteb_linux.config -jar $RB_VRTE_BUILD_HOME/_vrteb.jar  "$@"
}


#####################################################################################################
#                                                                                                   #
# Main                                                                                              #
#                                                                                                   #
#####################################################################################################
main()
{
  setup
  # The variable RB_VRTEB_VERSION is used to check whether the build has been initialized by the toolbase environment
  # Outside the toolbase environment the applicable environment variables are set by this script.
  if [ -z ${RB_VRTEB_VERSION+x} ]; then setup_non_tb; fi
  build "$@"
}


main "$@"
 
