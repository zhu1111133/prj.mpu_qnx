########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################

import os
import sys
from pathlib import Path

if __name__ == '__main__':
    # Run UTs in docker container
    container_name = 'ut'
    test_dir = '_ut'
    command = f'docker run -it --rm --device /dev/kvm --name {container_name} -d -v {os.path.abspath("requirements.txt")}:/requirements.txt -v {os.path.abspath(test_dir)}:/{test_dir} cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5'
    result = os.system(command)
    print(f'"{command}" returned: {result}')
    if result != 0:
        sys.exit(1)

    uid = 1001
    user = 'AzDevOps_azpcontainer'
    if os.name != 'nt':
        uid = os.getuid()
    command = f'docker exec {container_name} useradd -m -u {uid} {user}'
    result = os.system(command)
    print(f'"{command}" returned: {result}')
    if result != 0:
        sys.exit(1)

    netrc = ".netrc"
    local_user = os.environ.get('USER')
    netrc_path = f'/home/{local_user}/{netrc}'
    if os.path.exists(netrc_path):
        command = f'cp {netrc_path} {test_dir}'
        result = os.system(command)
        print(f'"{command}" returned: {result}')
        if result != 0:
            sys.exit(1)
        netrc_path = f'/home/{user}/{netrc}'
        command = f'docker exec -w /{test_dir} -it --user {user} {container_name} cp {netrc} {netrc_path}'
        result = os.system(command)
        print(f'"{command}" returned: {result}')
        if result != 0:
            sys.exit(1)

    command = f'docker exec -w /{test_dir} -it --user {user} {container_name} pip3 install -r /requirements.txt \
            --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple \
            --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/'
    result = os.system(command)
    print(f'"{command}" returned: {result}')
    if result != 0:
        sys.exit(1)

    command = f'docker exec -w /{test_dir} -it --user {user} {container_name} python3 -u ut_run.py'
    result = os.system(command)
    print(f'"{command}" returned: {result}')
    if result != 0:
        sys.exit(1)
