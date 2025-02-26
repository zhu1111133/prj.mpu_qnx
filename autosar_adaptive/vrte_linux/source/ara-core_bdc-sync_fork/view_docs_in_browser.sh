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

# to stop execute: docker stop web
docker run -it --rm -d -p 8080:80 --name web -v `pwd`/_build_docs/:/usr/share/nginx/html nginx
