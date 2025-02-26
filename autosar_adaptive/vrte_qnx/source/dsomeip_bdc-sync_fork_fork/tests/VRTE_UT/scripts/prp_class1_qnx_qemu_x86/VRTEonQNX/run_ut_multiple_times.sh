#!/bin/sh
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
#
#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

set -eux

test_name=$1
runs=${2:-1}

export LD_LIBRARY_PATH=/opt/vrte/lib 
res=0
i=1
indent="\t\t\t\t\t"

while [ $i -le $runs ]; do
    set +e
    /opt/vrte/share/test/ut/$test_name  2>&1 > /tmp/log.out
    eCode=$?
    set -e
    res=$(( res || eCode ))
    if [ "$res" -gt 0 ]; then
        echo -e "${indent}[$(date) RUN ${i}]" >> /tmp/UT_reports.txt    
        echo -e "${indent}FAILED" >> /tmp/UT_reports.txt
        cat /tmp/log.out >> /tmp/UT_reports.txt
    else
        echo "${indent}[$(date) RUN ${i}]"
        echo "${indent}PASSED"
        cat /tmp/log.out
    fi
    i=$(( i + 1 ))
done

echo "[# $(date) DONE EXECUTING ALL TESTS]" >> /tmp/UT_reports.txt

exit $res
