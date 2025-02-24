#!/bin/bash
set -x

/app/testcase/S06_Security_System/bin/ecies_api_test
if [[ $? -ne 0 ]];then echo "ecies api test ERROR!!!!"
exit 1
fi

/app/testcase/S06_Security_System/bin/trng_api_test
if [[ $? -ne 0 ]];then echo "trng api test ERROR!!!!"
exit 1
fi

/app/testcase/S06_Security_System/bin/gmac_api_test
if [[ $? -ne 0 ]];then echo "gmac api test ERROR!!!!"
exit 1
fi

/app/testcase/S06_Security_System/bin/sm9_api_test
if [[ $? -ne 0 ]];then echo "sm9 api test ERROR!!!!"
exit 1
fi
