#! /bin/bash

showHelp() {
    echo "./do_test_qnx.sh [TestName]"
    echo ""
    echo "Unit tests name list:"
    for test in $UT_list
    do
    echo "    "$test
    done
    echo "Binary tests name list:"
    for test in $BT_list
    do
    echo "    "$test
    done
    echo "[TestName]                          - run [TestName] test"
    echo "run_BT_all                          - run all the binary tests"
    echo "run_UT_all                          - run all the unit tests"
    echo "check [CheckType]                   - check"
    echo "      testNum                       - number of tests"
    echo "      okNum                         - number of successful tests"
    echo "      errorNum                      - number of error tests"
    echo "      error                         - errors"
    echo "help                                - shows this help"
}

if [[ -d "./_bin/share/tests/" ]]
then
    if [[ -d "./_bin/share/tests/VRTE_UT" ]]; then
        UT_list=`ls ./_bin/share/tests/VRTE_UT`
    fi
    if [[ -d "./_bin/share/tests//VRTE_BT" ]]; then
        BT_list=`ls ./_bin/share/tests/VRTE_BT`
    fi
fi

if [ $# -gt 2 ] ; then
    showHelp
    exit 1
fi

if [ "$1" = "help" ] ; then
    showHelp
    exit 0
fi

if [[ ! -d "./_bin/share/tests/" ]]
then
    echo -e "Tests folder not found!\nPlease check if the build was successful."
    exit 1
fi

run_Test()
{
    ./do_nm_tests.sh -n $1 run
}

run_UT_all()
{
    ./do_nm_tests.sh -t VRTE_UT run
}

run_BT_all()
{
    ./do_nm_tests.sh -t VRTE_BT run
}

run_all()
{
    run_UT_all
    run_BT_all
}

check_Test()
{
    if [ "$1" = "testNum" ] ; then
        echo "number of tests:"
        find ./_testing/_test_summaries/testsummary_qnx_vm_x86_64_* -type f -name 'run_*.log' | wc -l
    elif [ "$1" = "okNum" ] ; then
        echo "number of successful tests:"
        find ./_testing/_test_summaries/testsummary_qnx_vm_x86_64_* -name '*.xml' -type f -print0 | xargs -0 grep "testsuites tests=.*failures=\"0\".*errors=\"0\"" | wc -l
    elif [ "$1" = "errorNum" ] ; then
        echo "number of error tests:"
        grep -nr "FAILED TEST CASES:" ./_testing/_test_summaries/* | wc -l
    elif [ "$1" = "error" ] ; then
        echo "errors:"
        grep -nr "FAILED" ./_testing/_test_summaries/*
    else
        echo "number of tests:"
        find ./_testing/_test_summaries/testsummary_qnx_vm_x86_64_* -type f -name 'run_*.log' | wc -l
        echo "number of successful tests:"
        find ./_testing/_test_summaries/testsummary_qnx_vm_x86_64_* -name '*.xml' -type f -print0 | xargs -0 grep "testsuites tests=.*failures=\"0\".*errors=\"0\"" | wc -l
        echo "number of error tests:"
        grep -nr "FAILED TEST CASES:" ./_testing/_test_summaries/* | wc -l
        echo "errors:"
        grep -nr "FAILED" ./_testing/_test_summaries/*
    fi
}

case $1 in
    *_UT)
    run_Test $1
    ;;
    *_BT)
    run_Test $1
    ;;
    run_all)
    run_all
    ;;
    run_BT_all)
    run_BT_all
    ;;
    run_UT_all)
    run_UT_all
    ;;
    check)
    check_Test $2
    ;;
    *)
    echo "Invalid option: $1"
    showHelp
    exit 1
    ;;
esac

exit 0
