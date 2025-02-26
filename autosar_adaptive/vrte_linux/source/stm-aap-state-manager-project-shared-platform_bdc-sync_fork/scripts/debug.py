#!/usr/bin/env python3

'''
Helper script to start GDB with the environment set up.

TODO: Support out-of-source builds
TODO: Support different architectures (currently x86_64 only)
TODO: Support alternative target URL and port
'''

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import argparse
import configparser
import os
import pathlib
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
from typing import List, Dict

ECUCFG_DIR = '/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg'

class ConanInfo(object):
    ''' Parser for conaninfo.txt files '''

    def __init__(self, path: str):
        if not pathlib.Path(path).is_file():
            raise Exception(f'Error: Could not read {path}\n'
                            'You have to build the binary you want to analyze first.')

        self.parser = configparser.ConfigParser(allow_no_value=True, strict=False, delimiters=['='])
        with open(path, 'r') as file:
            self.parser.read_file(file)

    def get(self, group: str) -> List[str]:
        ''' Get list of entries in group. '''
        if self.parser.has_section(group):
            return self.parser.options(group)
        return []

    def get_as_dict(self, group: str) -> Dict[str, str]:
        ''' Get list of entries in group as dictionary. '''
        ret = {}
        if self.parser.has_section(group):
            for option in self.parser.options(group):
                ret[option] = self.parser[group][option]
        return ret

def local_libdirs() -> str:
    ''' Return all directories in _bin containing a shared object. '''
    libdirs = set()
    for path in pathlib.Path('_bin').rglob('*.so'):
        libdirs.add(str(path.parent))
    return list(libdirs)

def get_binary_path(name: str, directory: str) -> str:
    ''' Return basename and absolute path of given binary. '''

    if os.path.exists(name):
        return os.path.abspath(name)
    else:
        # The given name is not a valid path.
        # We try to find this file in _bin
        path = next(pathlib.Path(directory).rglob(name), None)

        if not path:
            raise Exception(f'No binary named "{name}" could be found in {directory}.')

        return os.path.abspath(path)

def guess_binary_name(core: str) -> str:
    ''' Guess the name of the binary by the name of the core file. '''

    if core.startswith('core.'):
        raise Exception('Could not guess binary name by core file name.'
                        'Please specify explicitly using --binary')
    input_base = os.path.basename(core).split('.')[0]
    if input_base.startswith('rb-stm'):
        return 'rb-stm'
    elif input_base.endswith('_UT'):
        return input_base[0]
    elif input_base.endswith('_CT'):
        return input_base[0]
    else:
        raise Exception('Could not guess binary name by core file name.'
                        'Please specify explicitly using --binary')

def escape(path: str) -> str:
    ''' Escape special characters in path '''
    pattern = re.compile(r'\s|[]()[]')
    def escape_char(match) -> str:
        ''' Escape given character match '''
        return '\\' + match.group(0)
    return pattern.sub(escape_char, path)

def is_corefile(name: str):
    ''' Check whether the provided parameter is a core file. '''
    basename = os.path.basename(name)
    return basename.startswith('core.') or basename.endswith('.core')

def get_gdb_path(conan_build_info: ConanInfo) -> str:
    ''' Get the full path of gdb. '''
    if conan_build_info.get('ENV_qnx-sdk'):
        return '$QNX_HOST/usr/bin/ntox86_64-gdb'
    elif conan_build_info.get('ENV_yocto-sdk'):
        return conan_build_info.get_as_dict('ENV_yocto-sdk')['gdb']
    print('Unknown build target. Trying to fall back to using default gdb')
    return 'gdb'

def run_gdb(gdb_path: str, repo: str, gdb_args: str, gdb_command_file: str, cgdb: str):
    ''' Spawn a bash console with given command file. '''

    command = ''
    if cgdb:
        command = f'{cgdb} -d {gdb_path} -- {gdb_args}'
    else:
        command = f'{gdb_path} {gdb_args}'

    print('###################################')
    print(f'. {repo}/activate.sh')
    print(command)
    with open(gdb_command_file, 'r') as file:
        print(''.join(file.readlines()))
    print('###################################')

    subprocess.run(f'/bin/bash --rcfile {repo}/activate.sh -ci \'{command}\'', shell=True)

def analyze_local_core(core: str, binary: str, cgdb: str, os_name: str):
    ''' Analyze a core file with the local binaries. '''

    if not os.path.exists(core):
        raise Exception(f'{ARGS.input} does not exist.')

    if not binary:
        binary = guess_binary_name(core)
    binary_path = get_binary_path(binary, '_bin')

    conan_build_info = ConanInfo('conanbuildinfo.txt')
    libdirs = conan_build_info.get('libdirs') + local_libdirs()

    # Create command file for gdb
    with tempfile.NamedTemporaryFile('w+t') as gdb_tmp:
        if os_name == 'Neutrino':
            gdb_tmp.write(
                'set sysroot $QNX_TARGET/x86_64\n'
                'set solib-search-path ' + ':'.join(libdirs) + '\n'
                'bt')
        else:
            gdb_tmp.write(
                'set sysroot $SDKTARGETSYSROOT\n'
                'set solib-search-path ' + ':'.join(libdirs) + '\n'
                'bt')
        gdb_tmp.flush()
        run_gdb(
            get_gdb_path(conan_build_info),
            '.',
            f'{binary_path} {escape(core)} -command {gdb_tmp.name}',
            gdb_tmp.name,
            cgdb)

def analyze_remote_core(core: str, binary: str, artifacts: str, cgdb: str):
    ''' Analyze a core file with binaries from an Azure pipeline. '''

    if not os.path.exists(core):
        raise Exception(f'{ARGS.input} does not exist.')

    if not binary:
        binary = guess_binary_name(core)

    if not os.path.exists(artifacts):
        raise Exception(f'File not found: {artifacts}')

    # Extract artifacts
    tar = tarfile.open(artifacts)
    artifacts_temp_dir = './_remote_build_artifacts'
    if os.path.exists(artifacts_temp_dir):
        print(f'{artifacts_temp_dir} already exists.')
        user_input = input('Do you want to reuse the extracted files? [Y/n] ')
        if user_input == 'n':
            shutil.rmtree(artifacts_temp_dir)
            tar.extractall(artifacts_temp_dir)
        else:
            pass
    else:
        tar.extractall(artifacts_temp_dir)

    binary_path = get_binary_path(binary, artifacts_temp_dir)

    # Create command file for gdb
    with tempfile.NamedTemporaryFile('w+t') as gdb_tmp:
        gdb_tmp.write(
            'set solib-search-path ' + ':'.join(local_libdirs()) + '\n'
            'bt')
        gdb_tmp.flush()
        conan_build_info = ConanInfo('conanbuildinfo.txt')
        run_gdb(
            get_gdb_path(conan_build_info),
            '.',
            f'{binary_path} {escape(core)} -command {gdb_tmp.name}',
            gdb_tmp.name,
            cgdb)

def run_debug(binary: str, repo: str, cgdb: str, os_name: str):
    ''' Run the debugger to debug a binary on a remote machine. '''

    binary_path = get_binary_path(binary, repo + '/_bin')
    conan_build_info = ConanInfo(repo + '/conanbuildinfo.txt')
    libdirs = conan_build_info.get('libdirs') + local_libdirs()

    # Set environment variables based on binary on test.
    env_vars = [
        'PROCESSIDENTIFIER=' + binary,
        'LOAD_STM_PLUGINS_PATH=/opt/vrte/stm-project/lib'
    ]
    library_paths = ['/proc/boot', '/lib', '/usr/lib', '/opt/vrte/lib']
    if binary == 'rb-stm':
        library_paths.append('/opt/vrte/stm-project/lib')
        env_vars.append('ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/stm-project/etc/ecu-cfg')
    elif binary.endswith('_UT'):
        library_paths.append('/opt/vrte/tests/UT/lib')
    elif binary.endswith('_CT'):
        library_paths.append('/opt/vrte/tests/UT/lib')
    elif binary == 'ara-diagapp':
        env_vars.append(f'ECUCFG_ENV_VAR_ROOTFOLDER={ECUCFG_DIR}/ara_diagapp')
    elif binary == 'ara-diagmonapp':
        env_vars.append(f'ECUCFG_ENV_VAR_ROOTFOLDER={ECUCFG_DIR}/ara_diagmonapp')
    elif binary == 'ara-ecureqapp':
        env_vars.append(f'ECUCFG_ENV_VAR_ROOTFOLDER={ECUCFG_DIR}/ara_ecureqapp')
    elif binary == 'ara-exampleapp':
        env_vars.append(f'ECUCFG_ENV_VAR_ROOTFOLDER={ECUCFG_DIR}/ara_exampleapp')
    elif binary == 'ara-phmapp':
        env_vars.append(f'ECUCFG_ENV_VAR_ROOTFOLDER{ECUCFG_DIR}/ara_phmapp')
    elif binary == 'ara-urproxyapp':
        env_vars.append(f'ECUCFG_ENV_VAR_ROOTFOLDER={ECUCFG_DIR}/ara_urproxyapp')
    elif binary == 'rb-exmd':
        env_vars.append(f'ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte//exm-aap-execution-manager/etc/ecu-cfg')

    # Create command file for gdb
    with tempfile.NamedTemporaryFile('w+t') as gdb_tmp:
        if os_name == 'Neutrino':
            gdb_tmp.write(
                'set confirm off\n'
                'show confirm\n'
                f'file {binary_path}\n'
                'set nto-inherit-env 0\n'
                'set solib-search-path ' + ':'.join(libdirs) + '\n'
                'set sysroot $QNX_TARGET/x86_64\n'
                'set environment LD_LIBRARY_PATH=' + ':'.join(library_paths) + '\n'
                'set environment ' + '\nset environment '.join(env_vars)+ '\n'
                'target qnx localhost:8010\n'
                f'upload {binary_path} /opt/vrte/debug.tmp.out')
        else:
            sysroot = conan_build_info.get_as_dict('ENV_yocto-sdk')['sdktargetsysroot']
            gdb_tmp.write(
                'set confirm off\n'
                'show confirm\n'
                'target extended-remote | ssh -p 2210 root@localhost LD_LIBRARY_PATH='
                + ':'.join(library_paths) + ' '.join(env_vars) + ' /opt/gdbserver --multi -\n'
                f'file {binary_path}\n'
                'set solib-search-path ' + ':'.join(libdirs) + '\n'
                f'set sysroot {sysroot}\n'
                f'remote put {binary_path} /opt/vrte/debug.tmp.out\n'
                f'set remote exec-file /opt/vrte/debug.tmp.out\n'
            )
        gdb_tmp.flush()
        run_gdb(
            get_gdb_path(conan_build_info),
            repo,
            f'-command {gdb_tmp.name}',
            gdb_tmp.name,
            cgdb)

if __name__ == '__main__':
    PARSER = argparse.ArgumentParser(
        description='Setup GDB for debugging and/or core-dump analysis.',
        epilog='''This script has three use-cases:

#1 Upload a binary to remote target and start it with gdb
    $ ./scripts/debug.py rb-stm
Providing the name to the binary is sufficient if it exists somewhere in the _bin directory.

    We can also debug example apps that were build in another directory.
    Since the binary will not be found in the local _bin directoy and the conanbuildinfo.txt is different,
    we have to specifiy --repo to use a different root directory.
    $ ./scripts/debug.py phmrecoverymockapp --repo=../stm-aap-example-apps-shared-platform-main

    NOTE: When used for Linux/Yocto targets, we have to install a gdbserver first.
    Upload: scp -P 2210 gdbserver-7.10.1-x64 root@localhost:/opt/gdbserver

#2 Analyze a core file with local build artifacts
    $ ./scripts/debug.py rb-stm.core
    $ ./scripts/debug.py core.123 --binary=rb-stm
If the core file name does not include the binary name, it has to be specified using --binary.

#3 Analyze a core file with build artifacts from Azure pipeline
    $ ./scripts/debug.py rb-stm.core --artifacts=_buildJobArtifacts.tar
    $ ./scripts/debug.py core.123 --binary=rb-stm --artifacts=_buildJobArtifacts.tar
In order to not use the local binaries, you have to download the correct build artifact tar from Azure pipeline and specify the path to it with --artifacts.
''', formatter_class=argparse.RawTextHelpFormatter)
    PARSER.add_argument('input', help='Core file or binary to debug')
    PARSER.add_argument('--binary', help='Name of binary under test')
    PARSER.add_argument('--artifacts', help='Path to Azure build artifacts tar file')
    PARSER.add_argument('--cgdb', type=str, action='store', const='cgdb',
                        nargs='?', help='Use cgdb')
    PARSER.add_argument('--repo', help='Repository root (default ".")', default='.')
    ARGS = PARSER.parse_args()

    CONAN_INFO = ConanInfo('conaninfo.txt')

    try:
        if is_corefile(ARGS.input):
            if ARGS.artifacts:
                analyze_remote_core(
                    ARGS.input,
                    ARGS.binary,
                    ARGS.artifacts,
                    ARGS.cgdb)
            else:
                analyze_local_core(
                    ARGS.input,
                    ARGS.binary,
                    ARGS.cgdb,
                    CONAN_INFO.get_as_dict('settings')['os'])
        else:
            run_debug(
                ARGS.input,
                ARGS.repo,
                ARGS.cgdb,
                CONAN_INFO.get_as_dict('settings')['os'])
    except Exception as exc:
        print(exc)
        sys.exit(1)
