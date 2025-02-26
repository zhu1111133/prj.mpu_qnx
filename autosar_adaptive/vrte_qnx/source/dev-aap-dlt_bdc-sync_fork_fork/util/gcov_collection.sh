#!/bin/bash
##
# @Description: Generate a DLT coverage
##

BUILD_DIR=.
DLT_DAEMON_DIR=.
CUR_DIR=$(pwd)
function show_usage (){
    echo "Usage: $0 [mandatory [dlt-daemon path]]"
    echo "Ex: $0 ../dlt-daemon"
    echo ""
    return 0
}

if [[ ! -z $2 ]];
then
    show_usage
    exit 1
fi

if [[ -z $1 ]];
then
    show_usage
    exit 1
fi

DLT_DAEMON_DIR=$1

# Check absolute or relative path
if [[ $DLT_DAEMON_DIR == /* ]]; then
    echo "'$DLT_DAEMON_DIR' is absolute"
else
    DLT_DAEMON_DIR=$CUR_DIR/$1
fi

if [ ! -d "$DLT_DAEMON_DIR" ]
then
    echo "Directory $DLT_DAEMON_DIR does not exist"
    exit 1
fi

BUILD_DIR=$DLT_DAEMON_DIR/build
BUILD_SRC_DIR=$BUILD_DIR/src
RESULT=$CUR_DIR/Coverage

run_unit_test_coverage()
{
    # Build Unit Test
    echo "    Build Unit Test"
    rm -rf $BUILD_DIR
    mkdir -p $BUILD_DIR
    cd $BUILD_DIR

    # Enable Unit Test and Coverage flags
    cmake $DLT_DAEMON_DIR -DWITH_COVERAGE=ON
    make
    sudo make install

    # Run ctest
    echo "    Run Unit Test"
    ctest
}

FN_generate_result()
{
    echo "    Generate result"
    array=`find . -type f -name "*.gcda" -printf '%P\n' | sed "s/gcda/gcno/"`

    # Copy gcno
    for a in $array; do
        GCNO=/$a
        DIR=$(dirname $a)

        cp $GCNO $DIR
    done

    # Copy gcda and gcno to common folder
    find . -name "*.gcda" | xargs -I{} cp {} .
    find . -name "*.gcno" | xargs -I{} cp {} .

    # Generate result
    # Exclude following files from result: gtest-1.11.0, x86_64-linux-gnu, c++, tests, include
    lcov -d . -c -o coverage.info > /dev/null
    lcov -r coverage.info */x86_64-linux-gnu/* */tests/* */include/* -o $1.info > /dev/null

    # Remove directory and files
    rm coverage.info
    find . -name "*.gcda" | xargs -I{} rm {}
    find . -name "*.gcno" | xargs -I{} rm {}
}

generate_unit_test_coverage()
{
    echo "############################################################"
    if [ -d "$RESULT" ]
    then
        echo "Directory $RESULT existing"
        rm -rf $RESULT
    fi

    mkdir -p $RESULT
    export GCOV_PREFIX=$RESULT

    cd $BUILD_SRC_DIR
    # Copy needed files
    echo "************************************************************"
    echo "           Collecting data for coverage analysis            "
    find $BUILD_DIR/tests -type f -not -name "link.txt" -regextype posix-extended -regex '.*\.(conf|txt|json|sh)'  -exec cp '{}' $RESULT ';' > /dev/null
    find $BUILD_DIR/tests -perm /u=x,g=x,o=x -type f -name "gtest_dlt*" -exec cp '{}' $RESULT ';' > /dev/null
    find $BUILD_DIR/tests -type f -name "test*" -exec cp '{}' $RESULT ';' > /dev/null
    find $DLT_DAEMON_DIR/tests -type f -name "testfilter.txt" -exec cp '{}' $RESULT ';' > /dev/null
    chmod -R 755 $RESULT

    # Find gtests
    cd $RESULT
    gtestbin=`find . -perm /u=x,g=x,o=x -type f -name 'gtest*' -not -name '*.sh' -not \( -name '*.log' -o -name '*.gcda' \)`
    for gtest in $gtestbin; do
        echo "************************************************************"
        echo "    Run gtest: $gtest"
        LOG=$gtest.log

        # Run pre-script
        if [ -f $gtest.sh ]; then
            echo "    Run preparation script: $gtest.sh"
            ./$gtest.sh > /dev/null
        fi

        # Run gtest on target
        mkdir -p $RESULT
        export GCOV_PREFIX=$RESULT

        echo "    Run: $gtest"
        ./$gtest > $LOG

        chmod -R 755 $RESULT

        # Check result of gtest
        grep FAILED $RESULT/$LOG
        if [ $? != 1 ]
        then
            echo -e "\e[37;41;1m $gtest failed! See $RESULT/$LOG \e[m"
            exit 1
        fi

        pushd $RESULT > /dev/null

        FN_generate_result $gtest

        LCOV_OPT="$LCOV_OPT -a $gtest.info"

        popd > /dev/null
    done
    pushd $RESULT > /dev/null

    # Generate Final Result
    echo "************************************************************"
    echo "  Generate Final Result"
    lcov $LCOV_OPT -o coverage.info
    genhtml -o lcovHtml --num-spaces 4 -s --legend coverage.info > /dev/null
    ls | grep -xv "lcovHtml" | xargs rm -rf > /dev/null

    echo "  Result can be found in $RESULT/lcovHtml/index.html"
    firefox lcovHtml/index.html
    echo "############################################################"

    popd > /dev/null
}

#############################################################
## main
#############################################################
run_unit_test_coverage
generate_unit_test_coverage