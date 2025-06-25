#!/bin/bash

BENCH_MARK_PATH=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
BENCH_MARK_DATE=$(date +%Y_%m_%d_%H_%M_%S)
BENCH_MARK_RESULT=$BENCH_MARK_PATH/result_$BENCH_MARK_DATE.log
cd $BENCH_MARK_PATH

set -x

print_help() {
  echo "Usage: $0 [base|all]"
  echo "  base      bench base os."
  echo "  all       bench base os & codec & mcu & bpu & vdsp."
  echo "  help      Display this help message."
}

test_base() {
    cd cpu && chmod +x test_cpu.sh && ./test_cpu.sh $BENCH_MARK_RESULT
    cd $BENCH_MARK_PATH
    cd memory && chmod +x test_mem.sh && ./test_mem.sh $BENCH_MARK_RESULT
    cd $BENCH_MARK_PATH
    cd io && chmod +x test_io.sh && ./test_io.sh $BENCH_MARK_RESULT
    cd $BENCH_MARK_PATH
    cd os && chmod +x test_os.sh && ./test_os.sh $BENCH_MARK_RESULT
    cd $BENCH_MARK_PATH
}

test_modules() {
    cd codec && chmod +x test_codec.sh && ./test_codec.sh $BENCH_MARK_RESULT
    cd $BENCH_MARK_PATH
    cd mcu && chmod +x test_mcu.sh && ./test_mcu.sh $BENCH_MARK_RESULT
    cd $BENCH_MARK_PATH
    cd bpu && chmod +x test_bpu.sh && ./test_bpu.sh $BENCH_MARK_RESULT
    cd $BENCH_MARK_PATH
    cd vdsp && chmod +x test_vdsp.sh && ./test_vdsp.sh $BENCH_MARK_RESULT
    cd $BENCH_MARK_PATH
}

case "$1" in
  base)
    test_base
    ;;
  all)
    test_base
    test_modules
    ;;
  help|*)
    set +x
    print_help
    ;;
esac
