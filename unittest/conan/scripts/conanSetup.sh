#!/bin/bash
# Copyright (C) 2023 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

conan remote clean

conan config install $(realpath "$( dirname $0 )")/../config
#confversion=v2.7.0
conan remote list

# read remotes into array
readarray -t remotes < <( awk '{ print $1 }' <(conan remote list --raw) )
for i in "${remotes[@]}"
do
conan user $CONAN_USER -p $CONAN_API -r $i
done
