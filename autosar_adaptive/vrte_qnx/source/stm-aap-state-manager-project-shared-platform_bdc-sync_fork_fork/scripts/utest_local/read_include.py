#!/usr/bin/env python3
'''
This script is used to collect include pathes from other clusters
needed to get the local host unit tests compiled.
'''

file1 = open('../.././_build/qnx/conanbuildinfo.txt', 'r')
print('CONAN_INCLUDES = \\')
for line in file1.readlines():
    if not line:
        break
    # break if first scetion is over
    if line.strip() == '':
        break
    # filter out first include and google test
    if line.strip() != '[include]' and not 'googletest-vrte' in line :
        print('-I{} \\'.format(line.strip()))
    # add additional line for stm
    if 'stm-generic' in line:
        print('-I{}/stm-generic \\'.format(line.strip()))
        print('-I{}/stm-generic/include \\'.format(line.strip()))
        print('-I{}/stm-generic/mocks \\'.format(line.strip()))
    if 'phm-recovery-lib' in line:
        print('-I{}/../share/include/mocks \\'.format(line.strip()))
    if 'per-lib' in line:
        print('-I{}/ar_21_11 \\'.format(line.strip()))

#find out ara version

file2 = open('../../_build/qnx/conaninfo.txt', 'r')
for line in file2.readlines():
    if not line:
        # add empty line
        print('')
        break
    if ' ARA_VERSION=ar-21-11' in line:
        print('-DARA_VERSION_21_11')
        break
# add empty line
print('')
