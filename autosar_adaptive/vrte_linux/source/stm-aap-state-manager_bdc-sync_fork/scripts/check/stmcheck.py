#!/usr/bin/env python3

'''
(C) 2020-2021 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''

import glob
import os
import re
import subprocess
import sys
import datetime
import platform
from subprocess import Popen

__author__                  = 'VRTE StM Team'
__current_year__            = str(datetime.datetime.now().year)
__copyright__               = 'Robert Bosch GmbH 2018-' + __current_year__
__bosch_copyright__         = 'Robert Bosch GmbH'
__pinteam_copyright__       = 'DENSO Corporation'
__bosch_pinteam_copyright__ = __pinteam_copyright__ + ' and ' + __bosch_copyright__

class bcolors:
    FINE      = '\033[92m'  # Green
    FIXED     = '\033[95m'  # Magenta
    WARNING   = '\033[93m'  # Yellow
    ERRONEOUS = '\033[91m'  # Red
    SPACE     = '\033[96m'  # Grey
    ENDC      = '\033[0m'   # end formating

reLicenseCpp = '''\/{2}={77}
\/{2} C O P Y R I G H T
\/{2}-{77}
\/{2} Copyright \(c\) $$YEAR$$-$$CURRENT_YEAR$$ by $$COPYRIGHT$$\. All rights reserved\.
\/{2}\n\/{2} This file is property of $$COPYRIGHT$$\. Any unauthorized copy, use or
\/{2} distribution is an offensive act against international law and may be
\/{2} prosecuted under federal law\. Its content is company confidential\.
\/{2}={77}
\/{2}
\/{3} @file\s+$$SINGLE_LINE$$
\/{3} @brief\s+$$MULTI_LINE$$
\/{3} @copyright\s+$$COPYRIGHT$$ $$YEAR$$-$$CURRENT_YEAR$$
\/{3} @author\s+$$SINGLE_LINE$$((?:\n\/{3} @image\s+$$MULTI_LINENC$$)*)
\/{2}
\/{2}={77}'''.replace('$$YEAR$$', '(\d{4})')\
             .replace('$$YEARNC$$', '(?:\d{4})')\
             .replace('$$CURRENT_YEAR$$', __current_year__)\
             .replace('$$SINGLE_LINE$$', '(.*)')\
             .replace('$$MULTI_LINE$$', '((?:.|\n)*)')\
             .replace('$$MULTI_LINENC$$', '(?:(?:.|\n)*)')\
             .replace('$$COPYRIGHT$$', '(' + __bosch_copyright__ + '|' + __pinteam_copyright__ + '|' + __bosch_pinteam_copyright__ +')')\

templateLicenseCpp = header = '''//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) $$START$$-$$CURRENT_YEAR$$ by $$COPYRIGHT$$. All rights reserved.
//
// This file is property of $$COPYRIGHT$$. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      $$FILE$$
/// @brief     $$BRIEF$$
/// @copyright $$COPYRIGHT$$ $$START$$-$$CURRENT_YEAR$$
/// @author    $$AUTHOR$$$$IMAGES$$
//
//============================================================================='''\
             .replace('$$CURRENT_YEAR$$', __current_year__)

reLicenseBash =  '''#{1}={78}
#{1} C O P Y R I G H T
#{1}-{78}
#{1} Copyright \(c\) 2018-$$CURRENT_YEAR$$ by $$COPYRIGHT$$\. All rights reserved\.
#{1}\n#{1} This file is property of $$COPYRIGHT$$\. Any unauthorized copy, use or
#{1} distribution is an offensive act against international law and may be
#{1} prosecuted under federal law\. Its content is company confidential\.
#{1}={78}'''\
            .replace('$$CURRENT_YEAR$$', __current_year__)\
            .replace('$$COPYRIGHT$$', '(' + __bosch_copyright__ + '|' + __pinteam_copyright__ + '|' + __bosch_pinteam_copyright__ +')')\

templateLicenseBash = '''#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-$$CURRENT_YEAR$$ by $$COPYRIGHT$$. All rights reserved.
#
# This file is property of $$COPYRIGHT$$. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"'''\
             .replace('$$CURRENT_YEAR$$', __current_year__)


reLicenseBat =  '''rem \*{118}
rem \*{1}
rem \*{1} COPYRIGHT RESERVED, $$COPYRIGHT$$, 2018-$$CURRENT_YEAR$$. All rights reserved.
rem \*{1} The reproduction, distribution and utilization of this document as well as the communication of its contents to
rem \*{1} others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
rem \*{1} All rights reserved in the event of the grant of a patent, utility model or design.
rem \*{1}
rem \*{118}'''\
            .replace('$$CURRENT_YEAR$$', __current_year__)\
            .replace('$$COPYRIGHT$$', '(' + __bosch_copyright__ + '|' + __pinteam_copyright__ + '|' + __bosch_pinteam_copyright__ +')')\

templateLicenseBat = '''rem **********************************************************************************************************************
rem *
rem * COPYRIGHT RESERVED, $$COPYRIGHT$$, 2018-$$CURRENT_YEAR$$. All rights reserved.
rem * The reproduction, distribution and utilization of this document as well as the communication of its contents to
rem * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
rem * All rights reserved in the event of the grant of a patent, utility model or design.
rem *
rem **********************************************************************************************************************
echo "Run %0 (date: %DATE%  %TIME%), user: %username%, node: %computername%)"'''\
             .replace('$$CURRENT_YEAR$$', __current_year__)

reLicenseCmake =  '''#{1}={78}
#{1} C O P Y R I G H T
#{1}-{78}
#{1} Copyright \(c\) 2018-$$CURRENT_YEAR$$ by $$COPYRIGHT$$\. All rights reserved\.
#{1}\n#{1} This file is property of $$COPYRIGHT$$\. Any unauthorized copy, use or
#{1} distribution is an offensive act against international law and may be
#{1} prosecuted under federal law\. Its content is company confidential\.
#{1}={78}'''\
            .replace('$$CURRENT_YEAR$$', __current_year__)\
            .replace('$$COPYRIGHT$$', '(' + __bosch_copyright__ + '|' + __pinteam_copyright__ + '|' + __bosch_pinteam_copyright__ +')')\

templateLicenseCmake = '''#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-$$CURRENT_YEAR$$ by $$COPYRIGHT$$. All rights reserved.
#
# This file is property of $$COPYRIGHT$$. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================='''\
             .replace('$$CURRENT_YEAR$$', __current_year__)

class File(object):
    def __init__(self, path, brief_dict):
        self.path = path

        if path.endswith('.h') \
            or path.endswith('.hpp') \
            or path.endswith('.c') \
            or path.endswith('.cpp') \
            or path.endswith('CMakeLists.txt') \
            or path.endswith('.cmake') \
            or path.endswith('.sh') \
            or path.endswith('.bat') \
            or path.endswith('.py'):
            with open(self.path, 'r') as f:
                self.lines = f.readlines()

        self.firstLog = True
        self.changes = False
        self.erroneous = False
        self.indent = '    '
        self.brief_dict = brief_dict

    def fix(self):
        '''
        Run all fix subroutines
        '''

        if self.path.endswith('.h') or self.path.endswith('.hpp'):
            self.fix_copyright_header()
            self.fix_whitespaces()
            self.fix_guards()
            self.fix_namespace()
        elif self.path.endswith('.c') or self.path.endswith('.cpp'):
            self.fix_copyright_header()
            self.fix_whitespaces()
            self.fix_namespace()
        elif self.path.endswith('CMakeLists.txt') or self.path.endswith('.cmake') or self.path.endswith('.cmake') or self.path.endswith('.sh') or self.path.endswith('.bat') or self.path.endswith('.py'):
            self.fix_whitespaces()

        if self.path.endswith('.sh'):
            self.fix_copyright_header_sh()
        if self.path.endswith('.bat'):
            self.fix_copyright_header_bat()
        if self.path.endswith('CMakeLists.txt') or self.path.endswith('.cmake'):
            self.fix_copyright_header_cmake()
        if self.path.endswith('.fsm'):
            self.regenerate_plantUML()

        if self.erroneous:
            print('[' + bcolors.ERRONEOUS + 'erroneous' + bcolors.ENDC + '] ' + self.path)
        elif self.changes:
            print('[' + bcolors.FIXED + 'error' + bcolors.ENDC + '] ' + self.path)

    def fix_copyright_header(self):
        '''
        Make sure that the license header follows the VRTE style.
        '''

        text = ''.join(self.lines)
        matches = re.match(reLicenseCpp, text, re.MULTILINE)
        if matches:
            start1 = matches.group(1)
            copyright1 = matches.group(2).strip()
            copyright2 = matches.group(3).strip()
            path = matches.group(4)
            brief = matches.group(5).strip()
            copyright3 = matches.group(6).strip()
            start2 = matches.group(7)
            author = matches.group(8)
            images = matches.group(9).strip()

            if brief in self.brief_dict:
                self.print_warning(-1, '', 'Description in @brief is the same as in {:s}. Copy and paste?'.format(self.brief_dict[brief]))
            else:
                self.brief_dict[brief] = self.path

            if '' == brief:
                brief = '<tbd>'

            header = templateLicenseCpp.replace('$$START$$', start1)\
                                       .replace('$$FILE$$', self.path)\
                                       .replace('$$BRIEF$$', brief)\
                                       .replace('$$COPYRIGHT$$', copyright1)\
                                       .replace('$$AUTHOR$$', author)\
                                       .replace('$$IMAGES$$', '\n' + images if images else '')

            if header != matches.group(0):
                self.lines = text.replace(matches.group(0), header).splitlines(True)
                self.print_warning(-1, '', 'Fixing license header')
                self.changes = True
        else:
            self.print_error(-1, '', 'Invalid copyright header.')
            self.print_error(-1, '', 'expected = \n' + templateLicenseCpp)
            self.erroneous = True

    def fix_copyright_header_sh(self):
        '''
        Make sure that the license header follow a common form.
        '''

        text = ''.join(self.lines)

        # Skip files already licensed by other companies.
        if 'Copyright (c) 20' in text and ' Ltd.' in text:
            return

        if None is re.search(reLicenseBash, text, re.MULTILINE):
            self.print_error(-1, '', 'Invalid copyright header.')
            self.print_error(-1, '', 'expected = \n' + templateLicenseBash)
            self.erroneous = True

    def fix_copyright_header_bat(self):
        '''
        Make sure that the license header follow a common form.
        '''

        text = ''.join(self.lines)

        if None is re.search(reLicenseBat, text, re.MULTILINE):
            self.print_error(-1, '', 'Invalid copyright header.')
            self.print_error(-1, '', 'expected = \n' + templateLicenseBat)
            self.erroneous = True

    def fix_copyright_header_cmake(self):
        '''
        Make sure that the license header follow a common form.
        '''

        text = ''.join(self.lines)

        if None is re.search(reLicenseCmake, text, re.MULTILINE):
            self.print_error(-1, '', 'Invalid copyright header.')
            self.erroneous = True

    def fix_whitespaces(self):
        '''
        Fix whitespaces:
        * strip all trailing whitespaces
        * replace all tabs with four spaces
        '''

        for idx, line in enumerate(self.lines):
            # Strip trailing whitespaces
            line_ = line.rstrip() + '\n' # rstrip removed the linebreak

            # Replace tabs with spaces
            line_ = line_.replace('\t', '    ')

            if line_ != line:
                self.lines[idx] = line_
                self.print_fix(idx, line, self.lines[idx], 'Whitespaces')
                self.changes = True

    def fix_guards(self):
        '''
        Fix wrong header guard names.
        '''

        good_guard = self.create_guard()
        real_guard = self.find_guard()

        if real_guard == None:
            self.print_error(-1, '', 'No header guard found.')
            self.erroneous = True
            return

        if good_guard == '_INCLUDED':
            # We were unable to determine the include guard.
            # Skip this file.
            return

        guardsFound = 0 # Make sure we find all three occurrences of the guards.
        for idx, line in enumerate(self.lines):
            if real_guard in line:
                guardsFound += 1
        if guardsFound != 3:
            self.print_error(-1, '', 'Invalid number of occurrences of the include guard (expected: 3, actual: {:d}).'.format(guardsFound))
            self.erroneous = True

        if real_guard != good_guard:
            for idx, line in enumerate(self.lines):
                if real_guard in line:
                    self.lines[idx] = line.replace(real_guard, good_guard)
                    self.print_fix(idx, line, self.lines[idx], 'Header guard')
                    self.changes = True

    def fix_namespace(self):
        '''
        Try to find all namespace declarations in the correct order.
        '''

        namespace = self.get_namespace()
        namespaceIdx = 0

        if len(namespace) == 0:
            return

        for idx, line in enumerate(self.lines):
            if 'namespace' in line and namespace[namespaceIdx] in line:
                namespaceIdx += 1
                # All namespace found?
                if namespaceIdx + 1 == len(namespace):
                    return

        self.print_error(-1, '', 'File is in wrong namespace (expected {:s})'.format('::'.join(namespace)))
        self.erroneous = True

    def fix_using_in_header(self):
        '''
        Check whether there are "using" commands in this file.
        '''

        for idx, line in enumerate(self.lines):
            if line.lstrip().startswith('using '):
                self.print_warning(idx, line, 'Do not use "using" in a header.')

    def regenerate_plantUML(self):
        '''
        Regenerate the plantUML file and png file to keep documentation up-to date
        '''

        plt = platform.system()
        git_command = ""
        python_command = ""
        if plt == "Windows":
            git_command='''git diff  -w -G "^\\s*[^/]" __FILE__'''.replace("__FILE__", self.path)
            python_command = "python.exe"
        elif plt == "Linux":
            git_command='''git diff  -w -G '^\\s*[^/]' __FILE__'''.replace("__FILE__", self.path)
            python_command = "python3"
        else:
            print("Unidentified system -- " + plt)
            exit(1)
        process=Popen(git_command,shell=True,stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True)
        output, errors=process.communicate()
        if output != '':
            git_command='''__PYTHON__ ./scripts/fsm_parser/fsm_parser.py -f __FILE__ -a'''.replace("__FILE__", self.path).replace("__PYTHON__", python_command)
            print(git_command)
            process=Popen(git_command,shell=True,stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True)
            output, errors=process.communicate()
            if errors != '':
                self.print_error(-1, '', 'Generation of plantUML and PNG failed for {:s}'.format(self.path))
                self.erroneous = True
            else:
                self.print_fix(-1, '', 'Generation of plantUML and PNG succeeded {:s}'.format(self.path), "PNG generation from fsm")

    def create_guard(self):
        '''
        Create a header guard string for this file.
        '''

        parts = []
        for n in self.get_namespace() + [os.path.basename(self.path)]:
            n = n.replace('.', '_')
            n = n.replace('-', '_')
            parts.append(n)

        return '_'.join(parts).upper() + '_INCLUDED'

    def find_guard(self):
        '''
        Find header guard string.
        '''

        for line in self.lines:
            matches = re.match(r'^\s*#ifndef\s+(.+)\s*$', line)
            if matches:
                return matches.group(1)
        return None

    def get_namespace(self):
        '''
        Determine the namespace of a header file by its location.
        '''

        # Skip until 'include' directory reached.
        includeReached = False

        namespace = []
        for p in self.path.split('/')[:-1]:
            if p == 'include':
                includeReached = True
                continue
            if not includeReached:
                continue
            namespace.append(p)

        return namespace

    def save(self):
        '''
        Update the file on disk if any changes were made.
        '''

        if self.changes:
            with open(self.path, 'w') as f:
                for line in self.lines:
                    f.write(line)

    def print_fix(self, idx, old, new, desc):
        if self.firstLog:
            print(' >> ' + self.path)
            self.firstLog = False;
        print('{:s}{:s}{:d}{:s}: < {:s}'.format(
            self.indent,
            bcolors.WARNING,
            idx,
            bcolors.ENDC,
            self.escape_line(old)))
        print('{:s}{:s}{:d}{:s}: > {:s}'.format(
            self.indent,
            bcolors.FIXED,
            idx,
            bcolors.ENDC,
            self.escape_line(new)))
        print('{:s}{:s}fixed{:s} {:s}'.format(
            self.indent,
            bcolors.FIXED,
            bcolors.ENDC,
            desc))

    def print_warning(self, idx, line, warning):
        if self.firstLog:
            print(' >> ' + self.path)
            self.firstLog = False;
        if idx != -1:
            print('{:s}{:s}{:d}{:s}: {:s}'.format(
                self.indent,
                bcolors.WARNING,
                idx,
                bcolors.ENDC,
                self.escape_line(line)))
        print('{:s}{:s}WARNING{:s}: {:s}'.format(
            self.indent,
            bcolors.WARNING,
            bcolors.ENDC,
            warning))

    def print_error(self, idx, line, error):
        if self.firstLog:
            print(' >> ' + self.path)
            self.firstLog = False;
        if idx != -1:
            print('{:s}{:s}{:d}{:s}: {:s}'.format(
                self.indent,
                bcolors.ERRONEOUS,
                idx,
                bcolors.ENDC,
                self.escape_line(line)))
        print('{:s}{:s}ERROR{:s}: {:s}'.format(
            self.indent,
            bcolors.ERRONEOUS,
            bcolors.ENDC,
            error))

    def escape_line(self, line):
        '''
        Escape a line for a debuggable print.
        '''

        escapes = [
        [ ' ', '.' ],
        [ '\t', '--->' ],
        [ '\r', '\\r' ],
        [ '\n', '\\n' ],
        ]

        line_ = line
        for e in escapes:
            line_ = line_.replace(e[0],  bcolors.SPACE + e[1] + bcolors.ENDC)
        return line_

if __name__ == '__main__':
    autofix = '--fix' in sys.argv
    if autofix:
        sys.argv.remove('--fix')

    paths = []
    brief_dict = {}

    # Are there any files given?
    if len(sys.argv) > 1:
        paths = sys.argv[1:]
    else:
        os.chdir(os.path.dirname(__file__) + '/../..') # change to base directory
        os.system("") # to enable colored outputs on Windows

        # Get list of files in this repository in order to filter
        # out files that are not under version control.
        result = subprocess.run(['git', 'ls-files'], stdout=subprocess.PIPE)
        paths = set(str(result.stdout).split('\\n'))

    problemsFound = False
    for path in paths:
        # Skip generated files
        if 'src-gen' in path:
            continue

        file = File(path, brief_dict)

        file.fix()
        if autofix:
            file.save()
        elif file.changes or file.erroneous:
            problemsFound = True

    if problemsFound:
        sys.exit(1)

    sys.exit(0)
