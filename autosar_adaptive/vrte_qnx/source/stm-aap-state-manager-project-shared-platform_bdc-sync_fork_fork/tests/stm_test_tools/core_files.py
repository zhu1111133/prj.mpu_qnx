#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

import glob
import logging
import os
import pathlib
import pytatoo
import subprocess

LOGGER: logging.Logger = logging.getLogger(__name__)

REMOTE_CORE_FILE_PATH_QNX = '/tmp/'
REMOTE_CORE_FILE_PATH_LINUX = '/dev/shm/'

def download(connection_details: pytatoo.ConnectionDetails, destination_dir: pathlib.Path) -> list:
    machine_client = pytatoo.MachineClient(connection_details)

    # Convert to pathlib.Path, because some callers provide strings instead.
    destination_path = pathlib.Path(destination_dir)

    stdout, _, _ = machine_client.execute('ls -l ' + REMOTE_CORE_FILE_PATH_QNX)
    if '.core' in '\n'.join(stdout):
        scp = pytatoo.FsRemoteScp(connection_details)
        scp.download(pathlib.Path(REMOTE_CORE_FILE_PATH_QNX), destination_path, file_filter='.core')
        return glob.glob(str(destination_path/'**'/'*.core'), recursive=True)

    return []

def __get_binary(source_dir: pathlib.Path, core_file: pathlib.Path) -> pathlib.Path:
    '''
    Get the binary matching a core file.
    '''

    # Get basename:
    binary_name = os.path.basename(core_file).split('!')[-1][:-len('.core')]

    LOGGER.info('searching for ' + binary_name + ' in ' + f'{source_dir}/**/{binary_name}')

    matches = glob.glob(f'{source_dir}/**/{binary_name}', recursive=True)
    binaries = [m for m in matches if os.path.isfile(m)]

    if binaries:
        return pathlib.Path(binaries[0])

    LOGGER.error('Could not find: ' + binary_name)
    return None

def __search_parent_dirs(filename):
    ''' Search for given filename/dirname in all parent directories '''
    d = pathlib.Path.cwd()
    root = pathlib.Path(d.root)

    while d != root:
        path = d/filename
        if path.exists():
            return d
        d = d.parent

    raise ValueError('Could not find: ' + filename)

def analyze(core_file: pathlib.Path):
    source_dir = pathlib.Path(os.environ.get('BUILD_SOURCESDIRECTORY', '.'))
    if not os.path.exists(source_dir/'scripts'/'debug.py'):
        source_dir = __search_parent_dirs('conanfile-daemon.py')

    # Search from the parent directory first, since this is the target-specific subdir when running the tests locally.
    binary_path = __get_binary(os.path.abspath(pathlib.Path('..')), core_file)
    if not os.path.exists(binary_path):
        binary_path = __get_binary(os.path.abspath(source_dir), core_file)

    if os.path.exists(binary_path):
        command = f'cd {source_dir} && python3 -u scripts/debug.py {core_file} --binary={binary_path} --quit > {core_file}.txt'
        LOGGER.info(command)
        subprocess.call(command, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
