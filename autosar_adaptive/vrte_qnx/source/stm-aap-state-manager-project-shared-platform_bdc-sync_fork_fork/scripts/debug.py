#!/usr/bin/env python3

'''
Helper script to start GDB with the environment set up.
'''

__author__ = 'VRTE STM Team'
__copyright__ = 'Robert Bosch GmbH, 2023'

from typing import List, Dict
import argparse
import configparser
import os
import pathlib
import re
import shutil
import subprocess
import tarfile
import tempfile

GDB_SERVER_PATH = '/opt/gdbserver'
TEMP_BINARY_PATH = '/opt/vrte/debug.tmp.out'
LD_LIBRARY_PATHS = [
    '/proc/boot',
    '/lib',
    '/usr/lib',
    '/opt/vrte/lib',
    '/opt/vrte/stm-project/lib',  # For the statically linked so in rb-stm
    '/opt/vrte/tests/UT/lib/'     # for libctchota.so
]
LOAD_STM_PLUGINS_PATH = '/opt/vrte/stm-project/lib'
REMOTE_HOST = 'localhost'
REMOTE_PORT = 2210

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

def get_libdirs(libs_path: str) -> str:
    ''' Return all directories in _bin containing a shared object. '''
    libdirs = set()
    for path in pathlib.Path(libs_path).rglob('*.so'):
        libdirs.add(str(path.parent))
    return list(libdirs)

def find_file_parent_dirs(path: str, filename: str) -> str:
    ''' Search for given file in any of the parent directories '''
    directory = pathlib.Path(os.path.dirname(path))
    while directory != pathlib.Path(directory.root):
        result_path = directory / filename
        if result_path.exists():
            return result_path
        directory = directory.parent
    return None

class ConanBuildInfo():
    ''' Parser for conanbuildinfo.txt files '''

    def __init__(self, path: str):
        print(f'Parsing {path}')
        if not pathlib.Path(path).is_file():
            raise Exception(f'Error: Could not read {path}')

        self.parser = configparser.ConfigParser(allow_no_value=True, strict=False, delimiters=['='])
        with open(path, 'r') as file:
            self.parser.read_file(file)

    def get(self, section: str) -> List[str]:
        ''' Get list of entries in section. '''
        if self.parser.has_section(section):
            return self.parser.options(section)
        return []

    def get_as_dict(self, section: str) -> Dict[str, str]:
        ''' Get list of entries in section as dictionary. '''
        ret = {}
        if self.parser.has_section(section):
            for option in self.parser.options(section):
                ret[option] = self.parser[section][option]
        return ret

    def has_section(self, section: str) -> bool:
        ''' Check if section exists. '''
        return self.parser.has_section(section)

class BuildEnvironment():
    ''' Build Environment
    This contains the conanbuildinfo.txt and activate.sh
    '''

    def __init__(self, binary: str):
        self.binary = binary

        # Search conanbuildinfo.txt
        self.conan_build_info_path = find_file_parent_dirs(self.binary, 'conanbuildinfo.txt')
        if not self.conan_build_info_path:
            raise Exception(f'conanbuildinfo.txt not found!')

        self.conan = ConanBuildInfo(self.conan_build_info_path)

    def is_qnx(self) -> bool:
        ''' Check if the environment is for QNX '''
        return not self.conan.has_section('ENV_yocto-sdk')

    def library_dirs(self) -> List:
        ''' Get all library dirs '''
        return self.conan.get('libdirs') + get_libdirs(os.path.dirname(self.conan_build_info_path))

    def sysroot(self) -> str:
        ''' Get sysroot of SDK '''
        return self.conan.get_as_dict('ENV_yocto-sdk')['sdktargetsysroot']

    def activate_sh_path(self) -> str:
        ''' Return path to the activate.sh script '''
        path = find_file_parent_dirs(self.binary, 'activate.sh')
        if not path:
            raise Exception(f'activate.sh not found!')
        return path

    def gdb_path(self) -> str:
        ''' Get the full path of gdb. '''
        if self.conan.has_section('ENV_qnx-sdk'):
            return '$QNX_HOST/usr/bin/ntox86_64-gdb'
        if self.conan.has_section('ENV_yocto-sdk'):
            return self.conan.get_as_dict('ENV_yocto-sdk')['gdb']
        print('Unknown build target. Trying to fall back to using default gdb')
        return 'gdb'

class Debugger():
    ''' Helper class for calling the GDB '''

    def __init__(self, env: BuildEnvironment = None):
        self.env = env

    def debug(self, binary: str, ecucfg: str, cgdb: str = None):
        ''' Upload a binary to the remote system and start it with GDB. '''
        env_vars = [
            'LD_LIBRARY_PATH=' + ':'.join(LD_LIBRARY_PATHS),
            'PROCESSIDENTIFIER=' + os.path.basename(binary).replace('-', '_'),
            'LOAD_STM_PLUGINS_PATH=' + LOAD_STM_PLUGINS_PATH
        ]

        if ecucfg:
            env_vars.append('ECUCFG_ENV_VAR_ROOTFOLDER' + ecucfg)

        # Create command file for gdb
        with tempfile.NamedTemporaryFile('w+t') as gdb_tmp:
            if self.env.is_qnx():
                environment = '\n'.join([f"set environment {e}" for e in env_vars])
                gdb_tmp.write(
                    'set confirm off\n'
                    'show confirm\n'
                    f'set solib-search-path {":".join(self.env.library_dirs())}\n'
                    'set sysroot $QNX_TARGET/x86_64\n'
                    'set nto-inherit-env 0\n'
                    'unset environment QNX_TARGET\n'
                    f'{environment}\n'
                    f'file {binary}\n'
                    'target qnx localhost:8010\n'
                    f'upload {binary} {TEMP_BINARY_PATH}\n'
                    f'set nto-executable {TEMP_BINARY_PATH}\n')
            else:
                gdb_tmp.write(
                    'set confirm off\n'
                    'show confirm\n'
                    f'target extended-remote | ssh -p {REMOTE_PORT} root@{REMOTE_HOST} {"".join(env_vars)} {GDB_SERVER_PATH} --multi -\n'
                    f'file {binary}\n'
                    f'set solib-search-path {":".join(self.env.library_dirs())}\n'
                    f'set sysroot {self.env.sysroot()}\n'
                    f'remote put {binary} {TEMP_BINARY_PATH}\n'
                    f'set remote exec-file {TEMP_BINARY_PATH}\n')
            gdb_tmp.flush()
            self.__start_gdb(gdb_tmp.name, cgdb=cgdb)

    def analyze_core(self, corefile: str, binary: str, solibs: List[str], cgdb: str, interactive: bool = True):
        ''' Analyze a core file. '''
        with tempfile.NamedTemporaryFile('w+t') as gdb_tmp:
            if self.env:
                if self.env.is_qnx():
                    gdb_tmp.write('set sysroot $QNX_TARGET/x86_64\n')
                else:
                    gdb_tmp.write('set sysroot $SDKTARGETSYSROOT\n')
                gdb_tmp.write('set solib-search-path ' + ':'.join(self.env.library_dirs() + solibs) + '\n')
            else:
                gdb_tmp.write('set solib-search-path ' + ':'.join(solibs) + '\n')
            gdb_tmp.write('bt\n')
            gdb_tmp.flush()
            self.__start_gdb(gdb_tmp.name, f'{binary} {escape(corefile)}', cgdb=cgdb, interactive=interactive)

    def __start_gdb(self, gdb_commands_file: str, gdb_arg: str = '', cgdb: str = None, interactive: bool = True):
        command = ''
        if cgdb:
            command = f'{cgdb} -d {self.env.gdb_path()} -- {gdb_arg} -command {gdb_commands_file}'
        else:
            command = f'env -i QNX_TARGET=${{QNX_TARGET}} PATH=${{PATH}} {self.env.gdb_path()} {gdb_arg} -command {gdb_commands_file}'

        if not interactive:
            command += ' --batch'

        activate_sh_path = self.env.activate_sh_path()
        print('###################################')
        print(f'. {activate_sh_path}')
        print(command)
        with open(gdb_commands_file, 'r') as file:
            print(''.join(file.readlines()))
        print('###################################')

        subprocess.run(f'/bin/bash --rcfile {activate_sh_path} -ci \'{command}\'', shell=True, check=False)

def main():
    ''' Main '''

    parser = argparse.ArgumentParser(
        description='Setup GDB for debugging and/or core-dump analysis.',
        epilog='''This script has three use-cases:

#1 Upload a binary to remote target and start it with gdb
    $ ./scripts/debug.py _build/qnx/_build/bin/rb-stm --ecucfg=/opt/vrte/stm-project/etc/ecu-cfg/cfg001

    NOTE: Without specifying an ecucfg, the started binary is not able to load the correct configuration.
    If there is no config required (e.g. for UT binaries) you can skip this parameter.

    NOTE: When used for Linux/Yocto targets, we have to install a gdbserver first.
    scp -P 2210 gdbserver-7.10.1-x64 root@localhost:/opt/gdbserver
    On the target, make it executable (chmod +x /opt/gdbserver)

#2 Analyze a core file with local build artifacts
    $ ./scripts/debug.py rb-stm.core --binary=_build/linux/_build/bin/rb-stm
    $ ./scripts/debug.py core.123 --binary=_build/linux/_build/bin/rb-stm

#3 Analyze a core file with build artifacts from Azure pipeline
    $ ./scripts/debug.py rb-stm.core --binary=_build/linux/_build/bin/rb-stm --artifacts=_buildJobArtifacts.tar

    You have to download the correct build artifact tar from Azure pipeline and specify the path to it with --artifacts.
''', formatter_class=argparse.RawTextHelpFormatter)
    parser.add_argument('input', help='Core file or binary to debug')
    parser.add_argument('--binary', help='Name of binary under test (in case input is a core file)')
    parser.add_argument('--artifacts', help='Path to Azure build artifacts tar file')
    parser.add_argument('--ecucfg', help='Path to ecucfg on target')
    parser.add_argument('--cgdb', type=str, action='store', const='cgdb',
                        nargs='?', help='Use cgdb')
    parser.add_argument('--quit', action='store_true', help='Close gdb immediately')
    args = parser.parse_args()

    if not os.path.exists(args.input):
        raise Exception(f'{args.input} does not exist.')

    if is_corefile(args.input):
        env = None
        solibs = []

        if args.artifacts:
            # A remote core file comes with an artifacts.jar.
            # We do not have a conanbuildinfo.txt nor an activate.sh script.

            if not os.path.exists(args.artifacts):
                raise Exception(f'{args.artifacts} does not exist.')

            # Extract artifacts
            tar = tarfile.open(args.artifacts)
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
            solibs = get_libdirs(artifacts_temp_dir)
        else:
            if not os.path.exists(args.binary):
                raise Exception(f'{args.binary} does not exist.')
            env = BuildEnvironment(args.binary)

        debugger = Debugger(env)
        debugger.analyze_core(args.input, args.binary, solibs, args.cgdb, not args.quit)
    else:
        env = BuildEnvironment(args.input)
        debugger = Debugger(env)
        debugger.debug(args.input, args.ecucfg, args.cgdb)

if __name__ == '__main__':
    main()
