########################################################################################################################
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################

# This script is executed in the CX pipline.

import os
import sys

if __name__ == '__main__':
    # Tear down docker container
    command = 'docker container rm -f bt'
    result = os.system(command)
    print(f'"{command}" returned: {result}')
    if result != 0:
        sys.exit(1)
