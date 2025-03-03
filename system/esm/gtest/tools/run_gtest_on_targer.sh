###############################################################################
# Main
###############################################################################
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib/

run_testcase()
{
  ut_exe=$1
  echo ${ut_exe}
  export GCOV_PREFIX=/storage/esm/
  ./${ut_exe} --gtest_output=xml:./report/${ut_exe}.xml --gtest_color=yes || echo "Gtest Failed,but continue next step"
}
run_all_testcases()
{
    for file in `find . -name "esm_UT"` ;do run_testcase ${file}; done
}

PARAM_MODE=$1

if [ $# = "0" ] ; then
  run_all_testcases
  RETURN_CODE=$?
elif  [ $# = "1" ] ; then
  run_testcase $1
else
  printf "Not a valid run option: \n"
fi

# Hanlde errors
if [ "$RETURN_CODE" -eq "2" ]; then
    echo "delpoy  faild"
fi