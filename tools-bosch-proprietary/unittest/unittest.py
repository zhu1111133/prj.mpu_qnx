#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import argparse
import logging
import os
import re
import shutil
import subprocess
import sys
import glob

if sys.platform == 'win32':
    BASH = 'C:\\Program Files\\Git\\bin\\bash.exe'
else:
    BASH = '/bin/bash'
BASH_OPTIONS = '-c'


def get_script_path():
    return os.path.dirname(os.path.realpath(sys.argv[0]))

def bash_check_output(cmd, cwd=None):
    logging.info(' '.join([BASH, BASH_OPTIONS, ' '.join(cmd)]))
    try:
        output = subprocess.check_output([BASH, BASH_OPTIONS, ' '.join(cmd)], stderr=subprocess.STDOUT, cwd=cwd, universal_newlines=True)
    except subprocess.CalledProcessError as e:
        logging.error(e.output)
        logging.error('Error occurred while calling:\n %s' % ' '.join(e.cmd))
        raise
    return output

def execute_testfile(filename, addition=None):
    logging.info(filename)
    output = bash_check_output([f'{filename} {addition}'] )
    logging.info(output)

def execute_tests(args):
    logging.basicConfig(format='%(message)s', level=logging.INFO)
    if not os.path.exists(args.workspace):
        logging.error(f'ERROR: directory not found: {args.workspace}')
        sys.exit(1)
    if not args.domain:
        logging.error('domain variable is necessary')
        sys.exit(1)
    if not args.platform:
        logging.error('platform variable is necessary')
        sys.exit(1)
    dirs = args.dirs.split(',')
    script_path = os.getcwd()
    logging.info(script_path)
    logging.info(os.path.realpath(__file__))
    try:
        if args.command == 'report':
            if args.domain == 'MW' or args.domain == 'BSW':
                xml_files = list()
                regex_xml = re.compile(f'.*{args.endwith}\.xml$')
                for directory in dirs:
                    current_dir = os.path.realpath(os.path.join(os.getcwd(), args.workspace, directory))
                    logging.info(f'Root directory: {current_dir}')
                    for dirpath, dirnames, filenames in os.walk(current_dir):
                        for filename in filenames:
                            if regex_xml.match(filename):
                                absolute_file = os.path.join(dirpath, filename)
                                logging.info(absolute_file)
                                xml_files.append(absolute_file)
                                continue
                xml_file_path = ' '.join(xml_files)
            else:
                xml_files = sorted(glob.glob(f'{args.workspace}/ut_report/xml/*.xml'))
                xml_file_path = ' '.join(xml_files)
            logging.info(f"XML files: {len(xml_files)}")
            xslt_path = get_script_path()
            logging.info(xslt_path)
            xslt_file =  'gtest2html.xslt'
            if args.domain == 'MW':
                htmlcmd = f'xsltproc {xslt_path}/{xslt_file} {xml_file_path} > {args.workspace}/ut_report.html'
            else:
                htmlcmd = f'xsltproc {xslt_path}/{xslt_file} {xml_file_path} > {args.workspace}/ut_report/ut_report.html'
            logging.info(htmlcmd)
            os.system(htmlcmd)
            COCO_DIR = '/opt/coco-7.2.0/bin/'
            COCO_CMMERGE = 'cmmerge'
            COCO_CMCSEXEIMPORT = 'cmcsexeimport'
            COCO_CMREPORT = 'cmreport'
            if args.platform == 'linux':
                CSMES_FILE_PATH = f'{args.workspace}/unit_test.csmes'
            if args.platform == 'windows':
                CSMES_FILE_PATH = f'{args.workspace}/unit_test.exe.csmes'
            csmes_files = list()
            csexe_files = list()
            regex_csmes = re.compile(f'.*{args.endwith}\.csmes$')
            regex_csexe = re.compile(f'.*{args.endwith}\.csexe$')
            for directory in dirs:
                current_dir = os.path.realpath(os.path.join(os.getcwd(), args.workspace, directory))
                logging.info(f'Root directory: {current_dir}')
                for dirpath, dirnames, filenames in os.walk(current_dir):
                    for filename in filenames:
                        if regex_csmes.match(filename):
                            absolute_file = os.path.join(dirpath, filename)
                            logging.info(absolute_file)
                            csmes_files.append(absolute_file)
                            continue
                        if regex_csexe.match(filename):
                            absolute_file = os.path.join(dirpath, filename)
                            logging.info(absolute_file)
                            csexe_files.append(absolute_file)
                            continue
            csmes_files = [f for f in csmes_files if not f.endswith('.a.csmes')]
            logging.info( csmes_files )
            logging.info( f"CSMES files: {len(csmes_files)}" )
            csexe_files = [f for f in csexe_files]
            logging.info( csexe_files )
            logging.info( f"CSEXE files: {len(csexe_files)}" )
            cmd_cmmerge = os.path.join(COCO_DIR, COCO_CMMERGE) + f' -o {CSMES_FILE_PATH} ' + ' '.join(csmes_files)
            logging.info(cmd_cmmerge)
            os.system(cmd_cmmerge)
            cmd_cmcsexeimport = os.path.join(COCO_DIR, COCO_CMCSEXEIMPORT) + f' --csmes={CSMES_FILE_PATH} ' + ' '.join(csexe_files) + ' --policy=merge --title="UT_Coverage_report"'
            logging.info(cmd_cmcsexeimport)
            os.system(cmd_cmcsexeimport)
            cmd_report_C1 = os.path.join(COCO_DIR, COCO_CMREPORT) + f' -m {CSMES_FILE_PATH} --html={args.workspace}/{args.domain}_ut_coverage_C1 --coverage-decision' #C1 coverage
            logging.info(cmd_report_C1)
            os.system(cmd_report_C1)
            cmd_report_C0 = os.path.join(COCO_DIR, COCO_CMREPORT) + f' -m {CSMES_FILE_PATH} --html={args.workspace}/{args.domain}_ut_coverage_C0 --coverage-statement-block' #C0 coverage
            logging.info(cmd_report_C0)
            os.system(cmd_report_C0)
        else:
            regex_filename = re.compile(f'.*{args.endwith}$')
            file_list = list()
            for directory in dirs:
                current_dir = os.path.realpath(os.path.join(os.getcwd(), args.workspace, directory))
                logging.info(f'Root directory: {current_dir}')
                for dirpath, dirnames, filenames in os.walk(current_dir):
                    for filename in filenames:
                        if regex_filename.match(filename):
                            absolute_file = os.path.join(dirpath, filename)
                            logging.info(absolute_file)
                            file_list.append(absolute_file)
                            continue
            logging.info(file_list)
            if args.command == 'build':
                logging.info(f"Compile UT files: {len(file_list)}")
                if args.domain == 'ASW' or args.domain == 'ASW_BSW':
                    asw_result_file = f'{script_path}/asw_result.groovy'
                    asw_counts = len(file_list)
                    asw_count = 0
                    if os.path.exists(asw_result_file):
                        os.remove(asw_result_file)
                    os.system(f'echo env.asw_counts={asw_counts} > {asw_result_file} ')
                    for filename in file_list:
                        asw_count += 1
                        component = filename[len(script_path)+1:].replace('/','%')
                        try:
                            logging.info(f'Compile Testfile: {filename}')
                            output = bash_check_output([f'./{os.path.basename(filename)}'],os.path.dirname(filename))
                            logging.info(output)
                            cmd = f'echo env.asw_component{asw_count}=\\\'{component}:SUCCESS\\\' >> {asw_result_file} '
                            os.system(cmd)
                            logging.info(f'Compile Testfile: {filename}')
                        except Exception as ex:
                            logging.error(ex)
                            cmd = f'echo env.asw_component{asw_count}=\\\'{component}:FAILURE\\\' >> {asw_result_file} '
                            os.system(cmd)
                            logging.info(f'Compile Testfile: {filename}')
                else:
                    for filename in file_list:
                        try:
                            logging.info(f'Compile Testfile: {filename}')
                            execute_testfile(filename)
                            logging.info(f'Compile Testfile: {filename}')
                        except Exception as ex:
                            logging.error(ex)
                            logging.info(f'Compile Testfile: {filename}')
            elif args.command == 'execute':
                if os.path.exists("ut_report"):
                    shutil.rmtree("ut_report")
                logging.info(f"Execute UT files: {len(file_list)}")
                if args.domain == 'ASW' or args.domain == 'ASW_BSW':
                    file_list = [ff for ff in file_list if not ff.endswith(f'qnx{args.endwith}')]
                    logging.info(file_list)
                    logging.info(f"Execute UT files: {len(file_list)}")
                    for filename in file_list:
                        try:
                            logging.info(f'Execute Testfile: {filename}')
                            logging.info(os.path.basename(filename))
                            logging.info(os.path.dirname(filename))
                            os.chdir(os.path.dirname(filename))
                            cmd = f'./{os.path.basename(filename)} --gtest_output=xml:{script_path}/{args.workspace}/ut_report/xml/'
                            logging.info(cmd)
                            os.system(cmd)
                            logging.info(f'Execute Testfile: {filename}')
                            os.chdir(script_path)
                        except Exception as ex:
                            logging.error(ex)
                else:
                    for filename in file_list:
                        try:
                            logging.info(f'Execute Testfile: {filename}\n')
                            cmd = f'cd {script_path}/{args.workspace} && {filename} --gtest_output=xml:{script_path}/{args.workspace}/ut_report/xml/'
                            logging.info(cmd)
                            os.system(cmd)
                            logging.info(f'Execute Testfile: {filename}')
                        except Exception as ex:
                            logging.error(ex)
            else:
                sys.exit(1)
    except Exception as ex:
        logging.error(ex)
        sys.exit(1)

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('command', choices=['build','execute','report'])
    parser.add_argument('--domain', help='domain', default='BSW')
    parser.add_argument('--platform', help='platform', default='linux')
    parser.add_argument('--workspace', help='workspace',default=os.getcwd())  #os.path.realpath(__file__)
    parser.add_argument('--dirs', help='comma separated list of directories to be considered', default='./')
    parser.add_argument('--endwith', help='endwith',default='')
    parsed_args = parser.parse_args()
    execute_tests(parsed_args)

if __name__ == '__main__':
    main()
