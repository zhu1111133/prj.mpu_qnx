#!/bin/bash -e
echo "
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************"
echo "Script:        ${0##*/}"
echo "Date:        $(date)"
echo "Node:        $(hostname)"
echo "User:        $USER"
echo " "

# Problem desctiption: After a recent feature-addition change by the SYS team into the dependency-downloader to support mirroring of repos, the ADIT colleagues are unable to pull in dependency packages from Artifactory due to an SSL authentication issue. This story is to unblock the ADIT colleagues by implementing the wrapper script, and testing it with the ADIT development PCs. Wrapper script will sets global proxy variable (used for urllib) and git proxy (use for git, of course). At the end, git config will be unset, global proxy variable will be undone, when it goes out of scope.

# Folder structure: 
#
# WORKSPACE 
#     |------- do_checkout_dependencies.sh
#     |------- do_checkout_wrapper.sh
# TODO: change wrt to machine
export WORKSPACE="$PWD"

# NOTE: please export USR and PW for Bosch Account

# use USR and PW to set global proxy var (This will be undo when script ends)
export http_proxy="http://"$USR":"$PW"@10.4.103.31:8080"
export https_proxy="http://"$USR":"$PW"@10.4.103.31:8080"

# set exceptional for git proxy
git config --global http.https://dev.azure.com/bosch-denso-common.proxy http://10.72.98.254:8080
source $WORKSPACE/do_checkout_dependencies.sh
# Hint: if pip reports yellow waring, please try: python3 -m pip install --upgrade pip

# Good to have, but ok to leave: remove git proxy
git config --global --unset http.https://dev.azure.com/bosch-denso-common.proxy http://10.72.98.254:8080
