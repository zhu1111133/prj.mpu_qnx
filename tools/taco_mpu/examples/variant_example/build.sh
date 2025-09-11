#!/usr/bin/env bash
# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

VARIANT=$1

if [[ -z "$VARIANT" ]] ; then
    echo "Missing required Arguments: 'VARIANT'"
    exit 1
fi


echo "Running Unit test GCC for $VARIANT ..."
rm -rf build/*

conan install . -pr:h tools/conan/profiles/ut_gcc_${VARIANT}_Release --build=missing
cmake --preset ut_gcc_${VARIANT}_Release
cmake --build --preset ut_gcc_${VARIANT}_Release --target all
