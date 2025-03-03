#! /bin/bash -e
echo "
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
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

# usage: ./docs/dev_utils/docker_build_command.sh

docker run --rm --interactive --tty --user $(id -u ${USER}):$(id -g ${USER}) --volume $(pwd):$(pwd) --workdir $(pwd) sphinxneedslocal:latest ./build_docs.sh
