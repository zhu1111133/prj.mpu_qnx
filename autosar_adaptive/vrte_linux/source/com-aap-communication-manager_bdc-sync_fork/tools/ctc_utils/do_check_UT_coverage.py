#!/usr/bin/env python3
#!/usr/bin/env python2
#!/usr/bin/env python2.7
import os
from pathlib import Path  # might need: pip install pathlib2
from bs4 import BeautifulSoup  # might need pip install BeautifulSoup4
import re
import sys

# Files and directories to be excluded
exclude_files = set(['ISerializer.hpp', 'e2e_types.hpp', 'runtime.h', 'ISkeletonMethod.hpp', 'IServiceIntfCfg.hpp', 'IStateManagement.hpp', 'result.h', 'IProxyField.hpp', 'method_settings.hpp', 'ISkeletonField.hpp', 'IDeserializer.hpp', 'DataNodeStructure4COM_constexpr.h', 's2s_types.hpp', 'IProxyMethod.hpp', 'someip_gateway_version.hpp', 'IConnectionStorageUnit.hpp', 'ISkeletonEvent.hpp', 'someip_runtime_interface.hpp',
                     'someip_runtime_facade.hpp', 's2s_validation.hpp', 'Profile07_Common.hpp',	 'StateMachine.hpp',	 'E2EFactory.hpp',	 's2s_utils.hpp', 'Profile04m_Protector.hpp', 'Crc.hpp', 's2s_e2e_factory.hpp', 's2s_log.hpp',
                     'JsonRouDiConfigFileProvider.hpp',	'Profile06_Checker.hpp',	'Profile11_Protector.hpp', 's2s_translation.hpp',	'someip_service.hpp',	'Profile05_Checker.hpp',	'ConnectionStorageUnit.hpp',	'Profile04_Protector.hpp',	'Profile04m_Common.hpp', 'someip_runtime.hpp',	'Profile06_Protector.hpp',	'ProfileDisabled_Checker.hpp',	'Runtime.hpp',	'Profile04_Common.hpp',	'MethodThreadPool.hpp',	'method_transport_binding.hpp', 'bind_common.hpp',	'Profile11_Common.hpp',
                     'MethodQueue.hpp',
                     'ConfigReader.hpp',
                     'Profile11_Checker.hpp',
                     'Profile04m_Checker.hpp',
                     'ProfileDisabled_Protector.hpp',
                     'ServiceDiscoveryNotifier.hpp',
                     'Profile07_Checker.hpp',
                     'Profile05_Common.hpp',
                     'Profile04_Checker.hpp',
                     'someip_log.hpp',
                     'StateManagement.hpp',
                     'Profile06_Common.hpp',
                     'Profile05_Protector.hpp',
                     'Profile07_Protector.hpp'])
exclude_dirs = set(['prototypes'])

# Function to get path argument


def get_ctc_report_path():
    if len(sys.argv) > 1:
        path = sys.argv[1]
        return path

# Function to collect .hpp/.cpp/.h files from local repository


def get_source_files():
    path = Path("../../source/")
    src_files = []
    for path, dirs, files in os.walk(path, topdown="True"):
        dirs[:] = [d for d in dirs if d not in exclude_dirs]
        files[:] = [f for f in files if f not in exclude_files]
        for name in files:
            if name.endswith((".cpp", ".hpp", ".h")):
                src_files.append(name)
    return src_files


# Function to parse CTC report .html to .txt
def report_parser():
    if os.path.exists(str(get_ctc_report_path())):
        ctc_report = open(get_ctc_report_path(), "r")
    else:
        return False
    ctc_parser = BeautifulSoup(ctc_report, "html.parser")
    ctc_txt = ctc_parser.get_text()
    f = open("ctc_parsed.txt", "w")
    for line in ctc_txt:
        f.write(line)
    f.close()
    return True

# Function to collect .hpp/.cpp/.h files from CTC report


def source_files_report():
    if report_parser() is True:
        regex = '[a-zA-Z0-9._]+\.hpp|[a-zA-Z0-9._]+\.cpp|[a-zA-Z0-9._]+\.h'
        f = open('ctc_parsed.txt')
        source_files = re.findall(regex, f.read())
        f.close()
        return source_files
    else:
        print("Incorrect path provided")

# Function to print the files which are not found in the CTC report


def source_files_Not_tested(source_files, source_files_report):
    difference = list(set(source_files) - set(source_files_report))
    for diff in difference:
        print(diff)


if __name__ == "__main__":

    source_files = get_source_files()
    source_files_report = source_files_report()
    print("\nFiles which are not tested:\n")
    source_files_Not_tested(source_files, source_files_report)
