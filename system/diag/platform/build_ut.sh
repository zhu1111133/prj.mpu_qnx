#!/bin/bash

export RUN_GTEST_ENABLE=""

if [ "$1" ]; then
    rm -rf $1/gtest/build
    mkdir $1/gtest/build
    cd $1/gtest/build
    cmake -DLOCAL_DIAG_UT=true ../
    make
else

    rm -rf EvM/gtest/build
    mkdir EvM/gtest/build
    cd EvM/gtest/build
    cmake -DLOCAL_DIAG_UT=true ../
    make

    cd ../../../
    rm -rf MDiag/gtest/build
    mkdir MDiag/gtest/build
    cd MDiag/gtest/build
    cmake -DLOCAL_DIAG_UT=true ../
    make

    # cd ../../../
    # rm -rf SDiag/gtest/build
    # mkdir SDiag/gtest/build
    # cd SDiag/gtest/build
    # cmake -DLOCAL_DIAG_UT=true ../
    # make
fi


