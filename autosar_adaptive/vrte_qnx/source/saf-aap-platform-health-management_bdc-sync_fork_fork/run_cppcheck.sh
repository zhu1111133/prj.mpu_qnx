#! /bin/bash

# Arguments:
# $0 ./run_cppcheck (script name)
# $1..$n Path to C/C++ files that have been changed OR "all" to anaylze complete project

common_flags="--enable=all \
--library=posix \
--std=c++14 \
--suppress=unusedFunction \
--suppress=useStlAlgorithm \
--suppress=unmatchedSuppression \
--suppress=missingInclude \
--suppress=syntaxError \
--error-exitcode=1 \
--suppress=*:*.conan* \
--suppress=*:*recoveryaction_common.h \
--suppress=*:tests/framework/exm-plugin/source/bosch/vrte/saf/* \
--inline-suppr \
-q \
-i $PWD/_build/ \
-i $PWD/tools/ \
-i $PWD/tests/"

if [ -z "$1" ]
  then
    echo "No C/C++ files have changed, not running cppcheck"
else
    if [ "$1" == "all" ]; then
      # Run cppcheck for the complete project
      cppcheck --project=$PWD/_build/compile_commands.json $common_flags
    else
      echo "cppcheck $@"
      cppcheck $common_flags $@
    fi
fi

# Exit code of cppcheck is used to determine if pre-commit hook was successful or not
exit $?
