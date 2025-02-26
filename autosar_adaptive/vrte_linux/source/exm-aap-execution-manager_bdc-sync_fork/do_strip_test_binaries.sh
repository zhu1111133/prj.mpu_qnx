#!/bin/bash

# tests which are actually run on Jenkins (cloudia), hence stripping only debug symbols

printfecucfg1911="_test_bin_qnx_x86_64/tests/*"

 for type in $printfecucfg1911; do
    echo $type
    for test in $type/*; do
    for file in $test/*; do
        if [[ -x "$file" ]]; then
            $QNX_HOST/usr/bin/ntox86_64-strip --strip-all "$file"
        fi     
  done
  done 
  done

# tests which are only built on Jenkins but are not used for execution, hence stripping completely

# aralogecucfg1911="_test_bin_qnx_x86_64/tests/*"  

#  for type in $aralogecucfg1911; do
#     echo $type
#     for test in $type/*; do
#     for file in $test/*; do
#         if [[ -x "$file" ]]; then
#             $QNX_HOST/usr/bin/ntox86_64-strip --strip-all "$file"
#         fi     
#   done
#   done 
#   done

# tests which are only built on Jenkins but are not used for execution, hence stripping completely

# sloggermanual1810="_test_bin_qnx_x86_64/tests/*"

#  for type in $sloggermanual1810; do
#     echo $type
#     for test in $type/*; do
#     for file in $test/*; do
#         if [[ -x "$file" ]]; then
#             $QNX_HOST/usr/bin/ntox86_64-strip --strip-all "$file"
#         fi     
#   done
#   done 
#   done


