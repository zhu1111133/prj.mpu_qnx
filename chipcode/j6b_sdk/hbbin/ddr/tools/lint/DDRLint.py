#! /usr/bin/env python3
# -*- coding:utf-8 -*-
import json
import os
import sys
from os import path
import re

config_file = './.ddrlint'

# default option
default_option = {
    'c-lint': {
        'target_directory': ['--dir ', './'],
        'extension': ['--ext ', "\".py .c .h\""],
        'tab_size': ['--tab_size ', 8],
        'line_limit': ['--line_limit ', 120],
        "exclude": ['--exclude ', "scripts/"]
    },
    'c-coverity': {
        'build':
            [
                '''rm -rf '{cov_dir}'/ && mkdir -p '{cov_dir}'/ && '''
                '''(cov-build --dir '''
                ''' '{cov_dir}'/coverity ''',
                './build.sh'
            ],
        'analyze':
            [
                '''&& cov-analyze --dir '{cov_dir}'/coverity ''',
                ''
            ],
        'analyze-filter': [''' --tu-pattern "! file('{}')"''', ''],
        'format-error':
            [
                '''&& cov-format-errors --sort impact --dir '''
                ''' '{cov_dir}'/coverity '''
                ''' --html-output '{cov_dir}'/converity_html && '''
                ''' ./build.sh -d)''', ''
            ]
    }
}

pre_build = {
    'c-coverity': './build.sh -c && rm -rf analysis/'
}

tool_path = {
    'c-lint': './tools/lint/',
    'c-coverity': ''
}

platform_option = {
    'c-lint': {
        'Linux': 'c-lint',
        'Windows': 'c-lint.exe'
    },
    'c-coverity': {
        'Linux': '',
        'Windows': ''
    }
}

output_dir = {
    'c-coverity': 'analysis/',
    'c-lint': './'
}

result = {
    'c-lint': {
        'Log': {
            'Check': True,
            'Pattern': {
                r"""^error.*""": None
            }
        },
        'Fail': "\033[1;35;41m FAILED \033[0m {} lint warnings",
        'Pass': "\033[1;35;42m OKAY \033[0m {} No lint warnings"
    },
    'c-coverity': {
        'Log': {
            'Check': True,
            'Pattern': {
                r"""Processing[ ]+(?P<Err_Cnt>\d+)[ ]+errors.""":
                {
                    'group': 'Err_Cnt',
                    'threshold': '0'
                },
                r"""\[WARNING\].*""": None
            }
        },
        'Fail': "\033[1;35;41m Coverity \033[0m {} scan failed",
        'Pass': "\033[1;35;42m Coverity \033[0m {} scan successfully"
    }
}


def parse_c_coverity(options: dict) -> dict:
    tool = 'c-coverity'
    c_coverity_dict = {}
    for target in options:
        dir = output_dir[tool] + target
        option_str = ''
        if tool in default_option:
            for option in default_option[tool].keys():
                append_str = ''
                def_option = default_option[tool][option]
                if option in options[target]:
                    if option == 'analyze-filter':
                        for opt in options[target][option]:
                            append_str += def_option[0].format(opt) + \
                                        ' && '
                        append_str = append_str.rstrip("&& ")
                    else:
                        append_str = def_option[0] + \
                            str(options[target][option])
                else:
                    if option == 'analyze-filter':
                        continue
                    append_str = def_option[0] + str(def_option[1])
                option_str += append_str + ' '
                option_str = option_str.format(cov_dir=dir)

            if option_str not in c_coverity_dict:
                c_coverity_dict[option_str] = target

    return c_coverity_dict


def parse_option(inputfile: str) -> dict:
    tool_dict = {}
    tool_commad_dict = {}

    if path.exists(inputfile):
        with open(inputfile, 'r', encoding='utf-8') as inf:
            options = json.load(inf)
        for tool in options:
            option_str = ''
            if tool == 'c-coverity':
                tool_commad_dict = parse_c_coverity(options[tool])
            else:
                if tool in default_option:
                    for option in default_option[tool].keys():
                        append_str = ''
                        def_option = default_option[tool][option]
                        if option in options[tool]:
                            append_str = def_option[0] + \
                                str(options[tool][option])
                        else:
                            append_str = def_option[0] + str(def_option[1])
                        option_str += append_str + ' '

                if option_str not in tool_commad_dict:
                    tool_commad_dict[option_str] = ''

            if tool not in tool_dict:
                tool_dict[tool] = tool_commad_dict
    else:
        print("\033[1;35;41mFile %s not exists! Use default option!\033[0m"
              % inputfile)

        for tool in default_option.keys():
            tool_dict[tool] = ''

    return tool_dict


def log_check(logfile: str, pattern: dict) -> int:
    with open(logfile, 'r', encoding='utf-8') as logf:
        lines = logf.readlines()

    for line in lines:
        for key in pattern.keys():
            m = re.match(key, line)
            if m is not None:
                if pattern[key] is not None:
                    if m.group(pattern[key]['group']) != \
                       pattern[key]['threshold']:
                        return 1
                else:
                    return 1
    return 0


def run(tool_option: dict, platform: str) -> None:
    '''
    Distinguish platforms: Linux and Windows
    '''
    for tool in tool_option:

        if tool in pre_build:
            ret = os.system(pre_build[tool])
            if ret:
                exit(1)

        for tool_command in tool_option[tool]:
            command = ''
            log_prefix = tool_option[tool][tool_command]
            log_dir = output_dir[tool] + log_prefix + '/'
            log_file = log_dir + tool + '.log'
            redirect = " 2>&1 | tee " + log_file
            if platform.find('linux') != -1:
                command = tool_path[tool] + \
                            platform_option[tool]['Linux'] + ' '
            else:
                command = tool_path[tool] \
                            + platform_option[tool]['Windows'] + ' '

            print("%s running:" % tool)
            command += tool_command
            command = '(' + command + redirect + ')'
            # print(command)

            if tool in output_dir:
                command = command.format(cov_dir=output_dir[tool])

            ret = os.system(command)
            if ret:
                exit(1)

            if result[tool]["Log"]["Check"] is True:
                ret = log_check(log_file, result[tool]["Log"]["Pattern"])

            if not ret:
                print(result[tool]['Pass'].format(log_prefix))
            else:
                print(result[tool]['Fail'].format(log_prefix))
                exit(1)


if __name__ == '__main__':
    run(parse_option(config_file), sys.platform)
