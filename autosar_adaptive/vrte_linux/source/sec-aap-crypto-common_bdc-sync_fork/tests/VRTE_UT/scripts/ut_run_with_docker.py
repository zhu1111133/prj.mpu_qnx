########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################

import os
import sys
from pathlib import Path

if __name__ == '__main__':
    # Run UTs in docker container - for KVM support add option "--device /dev/kvm"
    command = f'docker run -it --rm --name ut -d -v {os.path.abspath("requirements.txt")}:/requirements.txt -v {os.path.abspath("_ut")}:/_ut cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5'
    result = os.system(command)
    print(f'"{command}" returned: {result}')
    if result != 0:
        sys.exit(1)

    uid = 1001
    user = 'AzDevOps_azpcontainer'
    if os.name != 'nt':
        uid = os.getuid()
    command = f'docker exec ut useradd -m -u {uid} {user}'
    result = os.system(command)
    print(f'"{command}" returned: {result}')
    if result != 0:
        sys.exit(1)

    netrc = ".netrc"
    local_user = os.environ.get('USER')
    netrc_path = f'/home/{local_user}/{netrc}'
    if os.path.exists(netrc_path):
        command = f'cp {netrc_path} _ut'
        result = os.system(command)
        print(f'"{command}" returned: {result}')
        if result != 0:
            sys.exit(1)
        netrc_path = f'/home/{user}/{netrc}'
        command = f'docker exec -w /_ut -it --user {user} ut cp {netrc} {netrc_path}'
        result = os.system(command)
        print(f'"{command}" returned: {result}')
        if result != 0:
            sys.exit(1)

    command = f'docker exec -w /_ut -it --user {user} ut pip3 install -r /requirements.txt \
            --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple \
            --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/'
    result = os.system(command)
    print(f'"{command}" returned: {result}')
    if result != 0:
        sys.exit(1)

    command = f'docker exec -w /_ut -it --user {user} ut python3 -u ut_run.py'
    result = os.system(command)
    print(f'"{command}" returned: {result}')
    if result != 0:
        sys.exit(1)
