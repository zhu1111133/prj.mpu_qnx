#!/bin/bash

set -x
set -e

if grep -r --include \*.log 'RESULT=FAIL' $1/* ; then
  echo "Some test Failed"
  exit 1
else
  echo "All tests =PASSED"
  exit 0
fi
