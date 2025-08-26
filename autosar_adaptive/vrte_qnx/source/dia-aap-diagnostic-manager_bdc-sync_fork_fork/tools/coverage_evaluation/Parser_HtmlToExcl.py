########################################################################################################################
# \file
#
# \brief  Python script for processing index.html from CTC++ coverage report and
#         generating further analysis information from the data.
#
# This python script makes usage of (https://pypi.org/project/beautifulsoup4/)
# If not already done please install it via
#    pip install beautifulsoup4
#    pip install lxml
#
# Further it could be that you need to install prettytable:
#    pip install prettytable
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
########################################################################################################################
#!/usr/bin/python
import re
import csv
from bs4 import BeautifulSoup
from prettytable import PrettyTable
import argparse
import os.path
from cov_statistics import Statistics
from pathlib import Path


def write_headline(writer, folder_mode):
    """
    writes the headline of the .csv file
    """
    if folder_mode:
        writer.writerow(
            [
                "Directory",
                "TER%-C1(Decision)",
                "Diff2C1min",
                "Diff-Lines-C1",
                "Lines-C1",
                "Total Lines C1",
                "TER%-C0(Statement)",
                "Diff2C0min",
                "Diff-Lines-C0",
                "Lines-C0",
                "Total Lines C0"
            ]
        )
    else:
        writer.writerow(
            [
                "Directory",
                "Filename",
                "TER%-C1(Decision)",
                "Diff2C1min",
                "Diff-Lines-C1",
                "Lines-C1",
                "Total Lines C1",
                "TER%-C0(Statement)",
                "Diff2C0min",
                "Diff-Lines-C0",
                "Lines-C0",
                "Total Lines C0"
            ]
        )


def write_row(writer, f_dict):
    """
    Writes a single row into .csv file with the given data.
    """
    if f_dict['filename'] != None:
        writer.writerow(
            [
                f_dict['directory'],
                f_dict['filename'],
                f_dict['c1_percent'],
                f_dict['diff_2_c1_min'],
                f_dict['diff_c1_lines'],
                f_dict['c1_covered_lines'],
                f_dict['c1_total_lines'],
                f_dict['c0_percent'],
                f_dict['diff_2_c0_min'],
                f_dict['diff_c0_lines'],
                f_dict['c0_covered_lines'],
                f_dict['c0_total_lines']
            ]
        )
    else:
        writer.writerow(
            [
                f_dict['directory'],
                f_dict['c1_percent'],
                f_dict['diff_2_c1_min'],
                f_dict['diff_c1_lines'],
                f_dict['c1_covered_lines'],
                f_dict['c1_total_lines'],
                f_dict['c0_percent'],
                f_dict['diff_2_c0_min'],
                f_dict['diff_c0_lines'],
                f_dict['c0_covered_lines'],
                f_dict['c0_total_lines']
            ]
        )


def shorten_path(file_path, length):
    """Split the path into separate parts, select the last
    'length' elements and join them again"""
    return Path(*Path(file_path).parts[-length:])


def parse_html(input_filename='index.html', folder_mode=False, debug=False):
    """
    Parses index.html. Assumes that the file is located in the same folder like this script.
    The determined contents will be written into a .csv file with the filename specified with
    'output_filename' in the same folder like this script.
    The path of the filenames will be shortened automatically as maximal as possible to avoid
    too long pathes with irrelevant information.

    @param directory_overall    If True, also a row for the overall values will be written into the .csv file,
                                otherwise not.
    @param single_files         If True, for each single file a row will be written into the .csv file,
                                otherwise not.
    @param debug                If True, additional debug traces will be activated.
    """
    list_of_dict = []

    with open(input_filename, 'r') as f:
        contents = f.read()
        soup = BeautifulSoup(contents, 'lxml')
        if debug:
            print(soup.th)

    short_dir = ''

    folder_dict = {}
    files_dict = {}

    statistics = Statistics()

    ter_dict = {}

    root_path_found = False

    for every_tr in soup.find_all('tr'):

        filename = ''
        count = 0

        if debug:
            td = [every_td.name for every_td in every_tr.find_all(
                'td', attrs={'class': 'dirb'}) if every_td.name is not None]
            dirname = every_tr.find('td', attrs={'class': 'dirb'})
            print(every_tr.find('td', attrs={'class': 'dirb'}))

        # Analysis for 'TER structural' and 'TER statement' overall values
        for every_info in every_tr.find_all('td', attrs={'class': 'info'}):
            if (every_info.text.startswith('TER')):
                # print(every_tr)
                # print(every_info)
                count = 0
                description = 'N/A'
                for every_td in every_tr.find_all('td'):
                    # print('count=',count)
                    if count == 0:
                        description = every_td.text
                        # print('%s:'%every_td.text)
                    if count == 2:
                        # print(every_td.text)
                        temp_text = every_td.text
                        temp_text = re.sub('.*% ', '', temp_text)
                        temp_text = re.sub('.* %', '', temp_text)
                        temp_text = re.sub('\(', '', temp_text)
                        temp_text = re.sub('\)', '', temp_text)
                        temp_text = re.sub(' decision', '', temp_text)
                        # print(temp_text)
                        temp_parts = temp_text.split('/')
                        # print(temp_parts[0])
                        # print(temp_parts[1])
                        percentage = (
                            float(temp_parts[0]) / float(temp_parts[1])) * 100
                        # print('%.1f'%percentage)
                        ter_dict[description] = percentage
                    count += 1
            if (every_info.text.startswith('Source lines')):
                # print(every_info)
                count = 0
                description = 'N/A'
                for every_td in every_tr.find_all('td'):
                    # print('count=',count)
                    if count == 0:
                        description = every_td.text
                        # print('%s'%every_td.text)
                    if count == 2:
                        # print('%s'%every_td.text)
                        sourceLines = int(every_td.text)
                        ter_dict[description] = sourceLines
                    count += 1

        # Analysis for directory overall lines
        for every_dir in every_tr.find_all('td', attrs={'class': 'dirb'}):
            if every_dir.text.startswith('Directory'):
                if debug:
                    print("DIRECTORY: ", every_dir.text)

                # shorten the pathes automatically
                directory = every_dir.text

                # shorten the path
                directory = re.sub('Directory: ', '', directory)
                short_dir = directory
                short_dir = shorten_path(short_dir, 1)

                if ('root_path' in folder_dict):
                    directory = directory.replace(folder_dict['root_path'], '')

                folder_dict['directory'] = directory
                folder_dict['short_dir'] = short_dir
            else:
                filename = every_dir.text
                if (filename == "DIRECTORY OVERALL"):
                    filename = short_dir
                if debug:
                    print("short_dir = ", short_dir)
                for every_td in every_tr.find_all('td'):
                    if debug:
                        print("count:{} dirname:{}".format(
                            count, every_td.text))
                    if count == 0:
                        folder_dict['c1_percent'] = every_td.text
                    elif count == 2:
                        folder_dict['c1_covered_lines'] = every_td.text.split(
                            '/')[0].replace('(', '')
                        folder_dict['c1_total_lines'] = every_td.text.split(
                            '/')[1].replace(')', '')
                    elif count == 4:
                        folder_dict['c0_percent'] = every_td.text
                    elif count == 6:
                        folder_dict['c0_covered_lines'] = every_td.text.split(
                            '/')[0].replace('(', '')
                        folder_dict['c0_total_lines'] = every_td.text.split(
                            '/')[1].replace(')', '')
                    count += 1
                if (folder_mode):
                    folder_dict['filename'] = None
                    list_of_dict.append(dict(folder_dict))

        # Analysis for single files
        for every_a in every_tr.find_all('a', attrs={'class': 'underline'}):
            if every_a.text.endswith('.cpp') or every_a.text.endswith('.h') or every_a.text.endswith('.hpp'):
                if debug:
                    print(every_a.text)
                filename = every_a.text

                files_dict['directory'] = directory
                files_dict['short_dir'] = short_dir
                files_dict['filename'] = filename

                if debug:
                    print("short_dir =", short_dir)
                if debug:
                    print("filename =", filename)
                for every_td in every_tr.find_all('td'):
                    if debug:
                        print("count:{} filename:{}".format(
                            count, every_td.text))
                    if count == 0:
                        files_dict['c1_percent'] = every_td.text
                    elif count == 2:
                        files_dict['c1_covered_lines'] = every_td.text.split(
                            '/')[0].replace('(', '')
                        files_dict['c1_total_lines'] = every_td.text.split(
                            '/')[1].replace(')', '')
                    elif count == 4:
                        files_dict['c0_percent'] = every_td.text
                    elif count == 6:
                        files_dict['c0_covered_lines'] = every_td.text.split(
                            '/')[0].replace('(', '')
                        files_dict['c0_total_lines'] = every_td.text.split(
                            '/')[1].replace(')', '')
                    count += 1
                if (not folder_mode):
                    list_of_dict.append(dict(files_dict))
                    statistics.overall.covered_lines.c0 += int(
                        files_dict['c0_covered_lines'])
                    statistics.overall.covered_lines.c1 += int(
                        files_dict['c1_covered_lines'])
                    statistics.overall.total_lines.c0 += int(
                        files_dict['c0_total_lines'])
                    statistics.overall.total_lines.c1 += int(
                        files_dict['c1_total_lines'])

                    if (re.match(".*libs/rb-diag.*", every_dir.text)):
                        statistics.rb_diag.total_lines.c0 += int(
                            files_dict['c0_total_lines'])
                        statistics.rb_diag.total_lines.c1 += int(
                            files_dict['c1_total_lines'])
                        statistics.rb_diag.covered_lines.c0 += int(
                            files_dict['c0_covered_lines'])
                        statistics.rb_diag.covered_lines.c1 += int(
                            files_dict['c1_covered_lines'])

                    if (re.match(".*libs/core.*", every_dir.text)):
                        statistics.core.total_lines.c0 += int(
                            files_dict['c0_total_lines'])
                        statistics.core.total_lines.c1 += int(
                            files_dict['c1_total_lines'])
                        statistics.core.covered_lines.c0 += int(
                            files_dict['c0_covered_lines'])
                        statistics.core.covered_lines.c1 += int(
                            files_dict['c1_covered_lines'])
        for every_a in every_tr.find_all('a', attrs={'class': 'underlineb'}):
            if every_a.text.endswith('OVERALL'):
                # print(every_a.text)
                count = 0
                for every_td in every_tr.find_all('td'):
                    if (count == 2):
                        # print('count = %d'%count)
                        # print(every_td)
                        ter_dict['c1_covered_lines_overall'] = int(
                            every_td.text.split('/')[0].replace('(', ''))
                        ter_dict['c1_total_lines_overall'] = int(
                            every_td.text.split('/')[1].replace(')', ''))
                    if (count == 6):
                        # print('count = %d'%count)
                        # print(every_td)
                        ter_dict['c0_covered_lines_overall'] = int(
                            every_td.text.split('/')[0].replace('(', ''))
                        ter_dict['c0_total_lines_overall'] = int(
                            every_td.text.split('/')[1].replace(')', ''))
                    count += 1
        if (root_path_found == False):
            for every_info in every_tr.find_all('td', attrs={'class': 'info'}):
                # print(every_info.text)
                if (every_info.text.endswith('Symbol file(s)')):
                    count = 0
                if (count == 2):
                    text = every_info.text
                    text = re.sub('\(.*\)', '', text)
                    root_path = re.sub('_build\/ALL.sym ', '', text)
                    # print(root_path)
                    files_dict['root_path'] = root_path
                    folder_dict['root_path'] = root_path
                    root_path_found = True
                count += 1

    return list_of_dict, ter_dict, statistics


def write_csv_file(file_name, list_of_dict, folder_mode):
    """
    Write list_of_dict content to a csv file.
    """
    with open(file_name, 'w', newline='') as file:
        writer = csv.writer(file, delimiter=";")
        write_headline(writer, folder_mode)
        for element in list_of_dict:
            write_row(writer, element)


def add_calculated_values(list_of_dict, c0_min, c1_min):
    """
    The following information will be generated from the given values:
        diff_2_c0_min:  The amount of lines which must be additionally covered to reach a coverage percentage of c0_min
        diff_2_c1_min:  The amount of lines which must be additionally covered to reach a coverage percentage of c1_min
        diff_c0_lines:  The amount of lines which must be additionally covered to reach a coverage percentage of 100 %
        diff_c1_lines:  The amount of lines which must be additionally covered to reach a coverage percentage of 100 %
    """
    for element in list_of_dict:
        element['diff_2_c0_min'] = int(
            (float(element['c0_total_lines']) * c0_min - float(element['c0_covered_lines'])))
        element['diff_2_c1_min'] = int(
            (float(element['c1_total_lines']) * c1_min - float(element['c1_covered_lines'])))
        element['diff_c0_lines'] = (
            int(element['c0_total_lines']) - int(element['c0_covered_lines']))
        element['diff_c1_lines'] = (
            int(element['c1_total_lines']) - int(element['c1_covered_lines']))

        if (element['diff_2_c0_min'] < 0):
            element['diff_2_c0_min'] = 0
        if (element['diff_2_c1_min'] < 0):
            element['diff_2_c1_min'] = 0
        if (element['diff_c0_lines'] < 0):
            element['diff_c0_lines'] = 0
        if (element['diff_c1_lines'] < 0):
            element['diff_c1_lines'] = 0


def print_compare_and_print_to_console(list_of_dict_1, list_of_dict_2):
    """
    Compare two list_of_dict and print out the compare result
    in a pretty table to console.
    """
    diff_table = PrettyTable()
    diff_table.field_names = [
        'filepath', 'c1% (1)', 'c1% (2)', 'c0% (1)', 'c0% (2)', 'c1 (1)', 'c1 (2)', 'c0 (1)', 'c0 (2)']

    for index in range(0, len(list_of_dict_1)):
        element_1 = list_of_dict_1[index]
        element_2 = next(item for item in list_of_dict_2 if (
            item['directory'] == element_1['directory']) and (item['filename'] == element_1['filename']))

        if ((element_1['c1_covered_lines'] != element_2['c1_covered_lines']) or
            (element_1['c1_total_lines'] != element_2['c1_total_lines']) or
            (element_1['c0_covered_lines'] != element_2['c0_covered_lines']) or
            (element_1['c0_total_lines'] != element_2['c0_total_lines']) or
            (element_1['c1_percent'] != element_2['c1_percent']) or
                (element_1['c0_percent'] != element_2['c0_percent'])):
            # print("Difference found:")
            if (element_1['directory'] == element_2['directory'] and element_1['filename'] == element_2['filename']):
                file_path = '%s/%s' % (element_1['directory'],
                                       element_1['filename'])
                c1_lines_1 = '%s/%s' % (element_1['c1_covered_lines'],
                                        element_1['c1_total_lines'])
                c1_lines_2 = '%s/%s' % (element_2['c1_covered_lines'],
                                        element_2['c1_total_lines'])
                c0_lines_1 = '%s/%s' % (element_1['c0_covered_lines'],
                                        element_1['c0_total_lines'])
                c0_lines_2 = '%s/%s' % (element_2['c0_covered_lines'],
                                        element_2['c0_total_lines'])
                diff_table.add_row([file_path, element_1['c1_percent'], element_2['c1_percent'],
                                   element_1['c0_percent'], element_2['c0_percent'], c1_lines_1, c1_lines_2, c0_lines_1, c0_lines_2])
            else:
                print("Compare error (names are different)")
    diff_table.align = "r"
    diff_table.align["filepath"] = "l"
    print(diff_table)

def check_percentage_thresholds(f_core_percentage, f_rb_diag_percentage, f_threshold):
    """
    Check if the given percentages are below the threshold.

    Args:
        f_core_percentage (object): Object containing core percentages.
        f_rb_diag_percentage (object): Object containing rb_diag percentages.
        threshold (float): The threshold value.

    Returns:
        tuple: A tuple of booleans indicating if the percentages are below the threshold.
            - core_percentage__c0_too_low (bool): True if core percentage c0 is below the threshold, False otherwise.
            - core_percentage__c1_too_low (bool): True if core percentage c1 is below the threshold, False otherwise.
            - rb_diag_percentage_c0_too_low (bool): True if rb_diag percentage c0 is below the threshold, False otherwise.
            - rb_diag_percentage_c1_too_low (bool): True if rb_diag percentage c1 is below the threshold, False otherwise.
    """
    core_c0_too_low = False
    core_c1_too_low = False
    rb_diag_c0_too_low = False
    rb_diag_c1_too_low = False

    if(f_core_percentage.c0 < f_threshold):
        core_c0_too_low = True
    if(f_core_percentage.c1 < f_threshold):
        core_c1_too_low = True
    if(f_rb_diag_percentage.c0 < f_threshold):
        rb_diag_c0_too_low = True
    if(f_rb_diag_percentage.c1 < f_threshold):
        rb_diag_c1_too_low = True

    return core_c0_too_low, core_c1_too_low, rb_diag_c0_too_low, rb_diag_c1_too_low


if __name__ == '__main__':
    # Parse output file from CTC++ which must be located in the same folder like this script.
    # Generates two .csv files:
    #     'Coverage_Folders.csv: which contains only the overall values for the folders
    #     'Coverage_Files.csv':  which contains only the information for all single files

    # Use Excel to import the .csv files. Then you are able to sort for folder names/ file names etc.

    # Generated columns:
    #     diff_2_c0_min
    #     diff_2_c1_min
    #     diff_c0_lines
    #     diff_c1_lines

    parser = argparse.ArgumentParser("CTCppConvert")
    parser.add_argument("--mode",  dest="mode", help="convert or compare")
    parser.add_argument("--file1", dest="file_1", default='index.html',
                        help="index.html (1st to compare or the one to convert)")
    parser.add_argument("--file2", dest="file_2", default=None,
                        help="index.html (2nd to compare (only in compare mode))")
    parser.add_argument("--c0min", dest="c0_min", default=90,
                        help="c0 min in %% (statement coverage), default is 90 (Goal for QM). This parameter will be used to calculate the missing to be covered LOC in the .csv output file for each individual file.")
    parser.add_argument("--c1min", dest="c1_min", default=90,
                        help="c1 min in %% (decision coverage), default is 90 (Goal for QM). This parameter will be used to calculate the missing to be covered LOC in the .csv output file for each individual file.")
    parser.add_argument("--outpath", dest="outpath", default='',
                        help="outpath: storage location of generated files, defaults to current working dir")

    RETURN_VALUE = 0

    args = parser.parse_args()

    c0_min = float(args.c0_min) / 100
    c1_min = float(args.c1_min) / 100

    if (args.mode == "convert"):
        if ((args.file_1 != None) and os.path.isfile(args.file_1)):
            outpath = args.outpath
            if outpath != '':
                if not outpath.endswith(os.sep):
                    outpath += os.sep
                if not os.path.isdir(outpath):
                    print('Error: Path "%s" does not exist!' % (outpath))
                    exit(1)

            fileNameCoverageFolder = outpath + 'CoverageReport_Folders.csv'
            fileNameCoverageFiles = outpath + 'CoverageReport_Files.csv'
            fileNameCoverageRbDiag = outpath + 'CoverageReport_Statistics.csv'

            print('\nConverting "%s" to csv files %s, %s and %s ' % (
                args.file_1, fileNameCoverageFolder, fileNameCoverageFiles, fileNameCoverageRbDiag))
            print()
            print(
                'Current coverage goals (to calculate the missing to be covered LOC in the .csv output file):')
            print(
                '============================================================================================')
            print("c0_min= %d %%" % (c0_min * 100))
            print("c1_min= %d %%" % (c1_min * 100))
            print()

            # folders
            list_of_dict, ter_dict, statistics = parse_html(args.file_1, folder_mode=True)
            add_calculated_values(list_of_dict, c0_min, c1_min)
            write_csv_file(fileNameCoverageFolder, list_of_dict, True)

            # files
            list_of_dict, ter_dict, statistics = parse_html(
                args.file_1, folder_mode=False)
            add_calculated_values(list_of_dict, c0_min, c1_min)
            write_csv_file(fileNameCoverageFiles, list_of_dict, False)

            # statistics
            print(
                'Statistics (calculated from the values of CTC++ html report file):')
            print(
                '============================================================================')
            print()

            statistics.calculate()
            statistics.write_to_csv_file(fileNameCoverageRbDiag)
            statistics.print_to_console()

            core_percentage = statistics.get_core_percentage()
            rb_diag_percentage = statistics.get_rb_diag_percentage()

            # Call the function
            core_percentage_c0_too_low, core_percentage_c1_too_low, rb_diag_percentage_c0_too_low, rb_diag_percentage_c1_too_low = check_percentage_thresholds(core_percentage, rb_diag_percentage, 90.0)

            print()
            print('Statistics (directly from html report file):')
            print('==========================================')
            if (len(ter_dict)):
                print('"from file %s":' % args.file_1)
                # if ('Source lines' in ter_dict):
                #    print('Source lines       = %d' %
                #          (ter_dict['Source lines']))
                if ('TER statement' in ter_dict):
                    print('TER statement (c0) = %.1f %%' %
                          (ter_dict['TER statement']))
                if ('TER structural' in ter_dict):
                    print('TER decision  (c1) = %.1f %%' %
                          (ter_dict['TER structural']))

                print()

                # Plausibility check
                print('Plausibility check output:')
                print('==========================')
                warning_occurred = False

                overall_values = statistics.getOverallValues()

                if ('c0_covered_lines_overall' in ter_dict):
                    if (overall_values.covered_lines.c0 != ter_dict['c0_covered_lines_overall']):
                        warning_occurred = True
                        print('WARNING: Overall covered lines c0 is inconsistent:')
                        print('Value from CTC++ report = %d' %
                              ter_dict['c0_covered_lines_overall'])
                        print('Calculated value        = %d' %
                              overall_values.covered_lines.c0)
                        print('Difference              = %d' % (
                            ter_dict['c0_covered_lines_overall'] - overall_values.covered_lines.c0))
                        print()
                if ('c0_total_lines_overall' in ter_dict):
                    if (overall_values.total_lines.c0 != ter_dict['c0_total_lines_overall']):
                        warning_occurred = True
                        print('WARNING: Overall total lines c0 is inconsistent:')
                        print('Value from CTC++ report = %d' %
                              ter_dict['c0_total_lines_overall'])
                        print('Calculated value        = %d' %
                              overall_values.total_lines.c0)
                        print('Difference              = %d' % (
                            ter_dict['c0_total_lines_overall'] - overall_values.total_lines.c0))
                        print()
                if ('c1_covered_lines_overall' in ter_dict):
                    if (overall_values.covered_lines.c1 != ter_dict['c1_covered_lines_overall']):
                        warning_occurred = True
                        print('WARNING: Overall covered lines c1 is inconsistent:')
                        print('Value from CTC++ report = %d' %
                              ter_dict['c1_covered_lines_overall'])
                        print('Calculated value        = %d' %
                              overall_values.covered_lines.c1)
                        print('Difference              = %d' % (
                            ter_dict['c1_covered_lines_overall'] - overall_values.covered_lines.c1))
                        print()
                if ('c1_total_lines_overall' in ter_dict):
                    if (overall_values.total_lines.c1 != ter_dict['c1_total_lines_overall']):
                        warning_occurred = True
                        print('WARNING: Overall total lines c1 is inconsistent:')
                        print('Value from CTC++ report = %d' %
                              ter_dict['c1_total_lines_overall'])
                        print('Calculated value        = %d' %
                              overall_values.total_lines.c1)
                        print('Difference              = %d' % (
                            ter_dict['c1_total_lines_overall'] - overall_values.total_lines.c1))
                        print()
                if (not warning_occurred):
                    print('SUCCESS')

            print()
        else:
            print('Error: file "%s" not found' % args.file_1)
            exit(1)

        # if one of the percentage values is too low
        if core_percentage_c0_too_low or core_percentage_c1_too_low or rb_diag_percentage_c0_too_low or rb_diag_percentage_c1_too_low:
            print("\n#######################################################")
            if core_percentage_c0_too_low:
                print('WARNING: Core percentage c0 is below 90%')
            if core_percentage_c1_too_low:
                print('WARNING: Core percentage c1 is below 90%')
            if rb_diag_percentage_c0_too_low:
                print('WARNING: rb_diag percentage c0 is below 90%')
            if rb_diag_percentage_c1_too_low:
                print('WARNING: rb_diag percentage c1 is below 90%')
            print()
            print("This will be treated as Error in the future !")
            print("#######################################################\n")
            RETURN_VALUE = 1 # Error occurred

    if (args.mode == "compare"):
        if ((args.file_1 != None) and (args.file_2 != None) and os.path.isfile(args.file_1) and os.path.isfile(args.file_2)):
            print('\nComparing "%s" (1) with "%s" (2)' %
                  (args.file_1, args.file_2))
            list_of_dict_1, ter_dict_1, statistics_1 = parse_html(
                args.file_1, folder_mode=False)
            list_of_dict_2, ter_dict_2, statistics_2 = parse_html(
                args.file_2, folder_mode=False)
            print_compare_and_print_to_console(list_of_dict_1, list_of_dict_2)

            print()
            print('Overall Values:')
            print('===============')
            if (len(ter_dict_1)):
                print('(1)', args.file_1, ':')
                if ('TER statement' in ter_dict_1):
                    print('TER statement (c0) = %.1f %%' %
                          (ter_dict_1['TER statement']))
                if ('TER structural' in ter_dict_1):
                    print('TER decision (c1) = %.1f %%' %
                          (ter_dict_1['TER structural']))
                print()
            if (len(ter_dict_2)):
                print('(2)', args.file_2, ':')
                if ('TER statement' in ter_dict_1):
                    print('TER statement (c0) = %.1f %%' %
                          (ter_dict_2['TER statement']))
                if ('TER structural' in ter_dict_1):
                    print('TER decision  (c1) = %.1f %%' %
                          (ter_dict_2['TER structural']))
                print()
        else:
            print('Error: file "%s" or file "%s" not found' %
                  (args.file_1, args.file_2))
            exit(1)

    # future extension: treat warnings as errors
    #if RETURN_VALUE != 0:
    #    print('ERROR occurred')
    #exit(RETURN_VALUE)

    exit(0)
