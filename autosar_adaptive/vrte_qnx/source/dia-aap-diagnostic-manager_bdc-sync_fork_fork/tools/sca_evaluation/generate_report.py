#!/usr/bin/python
####################################################################################################
# \file
#
# \brief  Generate report / difference report from SCA quality report XML
#
# python generate_report.py -b '_quality_qnx_aarch64_comp/staticcodeanalysis/vrte_astree_report_xml-report.xml'
# python generate_report.py -b '_quality_qnx_aarch64_comp/staticcodeanalysis/vrte_astree_report_xml-report.xml' -c '_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml'
#
# use -f <<Filename>> for filtering only for a specific string i.e. a file name
#
# -c and -f are optional parameters
#
# \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
####################################################################################################
import xml.etree.ElementTree as ET
from prettytable import PrettyTable
import argparse
import os

def read_xml(file_path, location_nested_dict, findings_list_of_dict, files_list_of_dict, files_nested_dict, code_snippets_nested_dict):
    """
    Open the file '_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml'
    and parse it. Determine location_nested_dict, findings_list_of_dict, files_list_of_dict
    and rule_violations_total_number.

    """
    tree = ET.parse(file_path)
    root = tree.getroot()

    for root_child in root:
        if 'analysis' in root_child.tag:
            for analysis_child in root_child:
                if 'files' in analysis_child.tag:
                    for files_child in analysis_child:
                        files_list_of_dict.append(files_child.attrib)
                        files_nested_dict[files_child.attrib['id']] = files_child.attrib
                if 'locations' in analysis_child.tag:
                    for location_child in analysis_child:
                        location_nested_dict[location_child.attrib['id']] = location_child.attrib
                if 'code-snippets' in analysis_child.tag:
                    for code_snippet_child in analysis_child:
                        if('location_id' in code_snippet_child.attrib):
                            code_snippets_nested_dict[code_snippet_child.attrib['location_id']] = []
                            for code_snippet in code_snippet_child:
                                code_snippets_nested_dict[code_snippet_child.attrib['location_id']].append(code_snippet.text)

                if 'findings' in analysis_child.tag:
                    num_of_false_positives = 0
                    for findings_child in analysis_child:

                        # filter out commented false positives
                        is_false_positive = False
                        if 'comment_kind' in findings_child.attrib:
                            if findings_child.attrib['comment_kind'] == 'false':
                                is_false_positive = True
                                num_of_false_positives += 1
                        if not is_false_positive:
                            part_dict = findings_child.attrib
                            part_list = []

                            for finding_child in findings_child:
                                part_list.append(finding_child.text)
                            part_dict['text'] = part_list
                            findings_list_of_dict.append(part_dict)

                if 'summary' in analysis_child.tag:
                    for attrib in analysis_child.attrib:
                        if 'rule_violations' in attrib:
                            rule_violations_total_number = analysis_child.attrib["rule_violations"]

    return rule_violations_total_number

def process_xml_report(file_path):
    """
    Open the file <file_path> and process it for further analysis.

    Output:
    rule_violations_total_number
        The total number of rule violations, counted by Astree.
    finding_cnt
        The total number of findings.
    finding_dict
        Dictionary with finding text as key which contains the number of rule violations for each finding category.
    finding_description_dict
        Dictionary with finding text as key which contains the finding textual description
    text_report_list
        List of dict which can be used to generate a text report.
            Elements:
            ["name"]
                The complete file path
            ["start_line"]
                start line of finding
            ["end_line"]:
                end line of finding
            ["start_col"]
                start column of finding
            ["end_col"]
                end column of finding
            ["key"]
                finding text
            ["code_snippet"]
                code snippet of finding
    """

    location_nested_dict = {}
    findings_list_of_dict = []
    files_list_of_dict = []
    files_nested_dict = {}
    code_snippets_nested_dict = {}
    rule_violations_total_number = 0

    rule_violations_total_number = read_xml(file_path, location_nested_dict, findings_list_of_dict, files_list_of_dict, files_nested_dict, code_snippets_nested_dict)

    text_report_list = []

    finding_cnt = 0
    finding_dict = {}
    finding_description_dict = {}

    for finding in findings_list_of_dict:
        if 'location_id' in finding:

            temp_dict = {} # for text report

            location_id = finding["location_id"]
            if(location_id in location_nested_dict):
                location = location_nested_dict[location_id]
                p_file = 'N/A'
                p_start_line = 'N/A'
                p_end_line = 'N/A'
                p_start_col = 'N/A'
                p_end_col = 'N/A'
                if 'p_file' in location:
                    p_file = location["p_file"]
                if 'p_start_line' in location:
                    p_start_line = location["p_start_line"]
                if 'p_end_line' in location:
                    p_end_line = location["p_end_line"]
                if 'p_start_col' in location:
                    p_start_col = location["p_start_col"]
                if 'p_end_col' in location:
                    p_end_col = location["p_end_col"]
                if p_file in files_nested_dict:
                    file_entry = files_nested_dict[p_file]
                    if 'name' in file_entry:
                        name = file_entry["name"]
                        temp_dict['name'] = name
                        temp_dict['basename'] = os.path.basename(name)
                        temp_dict['start_line'] = p_start_line
                        temp_dict['start_col'] = p_start_col
                        temp_dict['end_line'] = p_end_line
                        temp_dict['end_col'] = p_end_col
                        temp_dict['code_snippet'] = []

                        if(location_id in code_snippets_nested_dict):
                            for line in code_snippets_nested_dict[location_id]:
                                temp_dict['code_snippet'].append(line)

            else:
                print("Not found")

            finding_cnt += 1
            key = finding['key']
            temp_dict['key'] = key
            temp_dict['text'] = finding['text']

            if key in finding_dict:
                finding_dict[key] += 1
            else:
                # generate 1st element
                finding_dict[key] = 1
            if key not in finding_description_dict:
                finding_description_dict[key] = finding['text']

            text_report_list.append(temp_dict)

    return rule_violations_total_number, finding_cnt, finding_dict, finding_description_dict, text_report_list

def generate_output(output_dict, finding_dict, finding_description_dict, total_num_key, list_of_known_false_positives_keys):
    """
    Generate output dict.
    - filter out false positives

    @param: output_dict
            Input and output dict. Will be enriched with data. Will not be reset here.
    @param: finding_dict
            Dict which contains all findings
    @param: finding_description_dict
            Dict which contains all descriptions of the findings
    @param: total_num_key
            The key for the total number field.
    @param: list_of_known_false_positives
            A list of strings of known false positives for filtering them out
    """

    total_num_wo_false_positives = 0

    # iterate over the dic of all findings
    for elem in finding_dict.items():
        #print(f'elem = {elem}')

        finding_key = elem[0]
        total_num = elem[1]
        description_text = ''

        # analyze the description of the currently processed finding element
        if finding_key in finding_description_dict:
            first_element = True
            # iterate over the descriptions of the currently processed finding element
            # and generate a string from all description lines separated by '\n'.
            for description in finding_description_dict[finding_key]:
                if 'ALARM' in description:
                    if not first_element:
                        description_text += '\n'
                    else:
                        first_element = False
                    description_text += description

        # filter out false positives
        is_false_positive = False
        if finding_key in list_of_known_false_positives_keys:
            is_false_positive = True
            #print(f'Filtering out {finding_key}')

        if not is_false_positive:
            # if finding category is not already contained in output_dict, then generate the element
            if finding_key not in output_dict:
                output_dict[finding_key] = {}
                output_dict[finding_key]['DescriptionText'] = description_text

            # increase the number of findings for the individual finding category
            output_dict[finding_key][total_num_key] = total_num
            total_num_wo_false_positives += total_num

    #print(total_num_wo_false_positives)

    return output_dict, total_num_wo_false_positives

def print_header(
        file_path_1,
        file_path_2,
        filter_string,
        rule_violations_total_number_1,
        rule_violations_total_number_2,
        rule_violations_filtered_number_1,
        rule_violations_filtered_number_2,
        total_num_wo_false_positives_1,
        total_num_wo_false_positives_2
        ):
    """
    Print header on console.
    """
    # Headline
    headline_table = PrettyTable()
    headline_table.field_names = ['INFO', 'PATH']
    headline_table.add_row(['FILE-1', file_path_1])
    headline_table.add_row(['FILE-2', file_path_2])
    headline_table.add_row(['FILTER', filter_string])

    headline_table.align['FILE'] = "l"
    headline_table.align['PATH'] = "l"
    #headline_table.hrules = 1
    print(headline_table)
    print()

    # Rule Violations
    rv_table = PrettyTable()
    rv_table.field_names = ['CATEGORY', 'FILE-1', 'FILE-2', 'DELTA']

    remark_tot = ''
    if rule_violations_total_number_2 != rule_violations_total_number_1:
        remark_tot = str(int(rule_violations_total_number_2)-int(rule_violations_total_number_1))
        if int(remark_tot) > 0:
            remark_tot = '+' + remark_tot

    remark_filt = ''
    if rule_violations_filtered_number_2 != rule_violations_filtered_number_1:
        remark_filt = str(rule_violations_filtered_number_2 - rule_violations_filtered_number_1)
        if int(remark_filt) > 0:
            remark_filt = '+' + remark_filt

    remark_wo_false_positive = ''
    if total_num_wo_false_positives_2 != total_num_wo_false_positives_1:
        remark_wo_false_positive = str(total_num_wo_false_positives_2 - total_num_wo_false_positives_1)
        if int(remark_wo_false_positive) > 0:
            remark_wo_false_positive = '+' + remark_wo_false_positive

    rv_table.add_row(['Total (Astree)', rule_violations_total_number_1, rule_violations_total_number_2, remark_tot])
    rv_table.add_row(['Counted by script', rule_violations_filtered_number_1, rule_violations_filtered_number_2, remark_filt])
    rv_table.add_row(['- w/o false positive', total_num_wo_false_positives_1, total_num_wo_false_positives_2, remark_wo_false_positive])
    rv_table.align['CATEGORY'] = "l"
    rv_table.align['FILE-1'] = "r"
    rv_table.align['FILE-2'] = "r"
    rv_table.align['DELTA'] = "r"
    #rv_table.hrules = 1
    print(rv_table)
    print()


def print_single_report_table(file_path, filter_string, output_dict):
    """
    Print single report table.
    """

    # Headline
    headline_table = PrettyTable()
    headline_table.field_names = ['INFO', 'PATH']
    headline_table.add_row(['FILE-1', file_path])
    headline_table.add_row(['FILTER', filter_string])

    headline_table.align['FILE'] = "l"
    headline_table.align['PATH'] = "l"
    #headline_table.hrules = 1
    print(headline_table)
    print()

    statistics_table = PrettyTable()
    statistics_table.field_names = ['FINDINGS w/o false positives', 'FILE']
    for elem in output_dict.items():

        description_text = elem[1]['DescriptionText']
        total_num = 0
        if 'total_num' in elem[1]:
            total_num = elem[1]['total_num']

        statistics_table.add_row([description_text, total_num])

    statistics_table.align = "l"
    statistics_table.align['FILE'] = "r"
    #statistics_table.hrules = 1
    print(statistics_table)

def print_compare_table(output_dict):
    """
    Print compare table.
    """
    statistics_table = PrettyTable()
    statistics_table.field_names = ['FINDING (w/o false positives)', 'FILE-1', 'FILE-2', 'DELTA']
    for elem in output_dict.items():

        description_text = elem[1]['DescriptionText']
        total_num_1 = 0
        total_num_2 = 0
        if 'total_num_1' in elem[1]:
            total_num_1 = elem[1]['total_num_1']
        if 'total_num_2' in elem[1]:
            total_num_2 = elem[1]['total_num_2']

        remark_tot = ''
        if total_num_2 != total_num_1:
            remark_tot = str(total_num_2 - total_num_1)
            if int(remark_tot) > 0:
                remark_tot = '+' + remark_tot

        statistics_table.add_row([description_text, total_num_1, total_num_2, remark_tot])

    statistics_table.align = "l"
    statistics_table.align['FILE-1'] = "r"
    statistics_table.align['FILE-2'] = "r"
    statistics_table.align['DELTA'] = "r"
    #statistics_table.hrules = 1
    print(statistics_table)


def print_references():
    """
    Print reference hints.
    """
    print('For AUTOSAR Warnings refer to AUTOSAR_RS_CPP14Guidelines_21-11.pdf')
    print('For MISRA Warnings refer to MISRA-Cpp-2008.pdf')
    print('For CERT Warnings refer to sei-cert-cpp-coding-standard-2016-v01.pdf')

def quasi_same_elem_existing_in_list(f_elem, f_text_report_list):
    """
    Compare all elements except start_line and end_line.
       Available elements:
       elem["name"]
       elem["start_line"]
       elem["end_line"]
       elem["start_col"]
       elem["end_col"]
       elem["key"]
       elem["code_snippet"]
    """
    for elem in f_text_report_list:
        if ((elem["name"] == f_elem["name"])
            and (elem["start_col"] == f_elem["start_col"] )
            and (elem["end_col"] == f_elem["end_col"] )
            and( elem["key"] == f_elem["key"] )
            and( elem["code_snippet"] == f_elem["code_snippet"] )):
            return True
    return False

def generate_extracted_report(text_report_list_a, text_report_list_b):
    """
    Compare text_report_list_a and text_report_list_b.
    If there are finding entries which have exactly the same content except the line number,
    they will be left out in the result list. All other entries will be copied into
    the result list.
    """
    extracted_text_report_list = []

    for elem in text_report_list_a:
        found_quasi_same = quasi_same_elem_existing_in_list(elem, text_report_list_b)
        if not found_quasi_same:
            extracted_text_report_list.append(elem)

    return extracted_text_report_list

def run_compare(file_path_1, file_path_2, list_of_false_positives_keys):
    """
    Compare files and print out a difference report on console.
    """
    rule_violations_total_number_1, rule_violations_filtered_1, findings_dict_1, findings_description_dict_1, text_report_list_1 = process_xml_report(
        file_path_1)
    rule_violations_total_number_2, rule_violations_filtered_2, findings_dict_2, findings_description_dict_2, text_report_list_2 = process_xml_report(
        file_path_2)

    output_dict = {}
    output_dict, total_num_wo_false_positives_1 = generate_output(output_dict, findings_dict_1, findings_description_dict_1, 'total_num_1', list_of_false_positives_keys)
    output_dict, total_num_wo_false_positives_2 = generate_output(output_dict, findings_dict_2, findings_description_dict_2, 'total_num_2', list_of_false_positives_keys)


    print_header(
        file_path_1,
        file_path_2,
        'NONE',
        rule_violations_total_number_1,
        rule_violations_total_number_2,
        rule_violations_filtered_1,
        rule_violations_filtered_2,
        total_num_wo_false_positives_1,
        total_num_wo_false_positives_2)

    print_compare_table(output_dict)
    print_references()

    print()

    generate_text_report(text_report_list_1, '_quality_qnx_aarch64/staticcodeanalysis/report_filtered_base.log', list_of_false_positives_keys)
    generate_text_report(text_report_list_2, '_quality_qnx_aarch64/staticcodeanalysis/report_filtered_pull_request.log', list_of_false_positives_keys)

    extracted_report_12 = generate_extracted_report(text_report_list_1, text_report_list_2)
    generate_text_report(extracted_report_12, '_quality_qnx_aarch64/staticcodeanalysis/report_findings_gone.log', list_of_false_positives_keys)

    extracted_report_21 = generate_extracted_report(text_report_list_2, text_report_list_1)
    generate_text_report(extracted_report_21, '_quality_qnx_aarch64/staticcodeanalysis/report_findings_new.log', list_of_false_positives_keys)

def print_footer_for_single_report(rule_violations_total_number, rule_violations_filtered, total_num_wo_false_positives):
    """
    Print a footer for single report.
    """
    rv_table = PrettyTable()
    rv_table.field_names = ['CATEGORY', 'FILE']

    rv_table.add_row(['Total (Astree)', rule_violations_total_number])
    rv_table.add_row(['Counted by script', rule_violations_filtered])
    rv_table.add_row(['- w/o false pos', total_num_wo_false_positives])
    rv_table.align['CATEGORY'] = "l"
    rv_table.align['FILE'] = "r"
    #rv_table.hrules = 1
    print(rv_table)
    print()

def generate_text_report(text_report_list, filename, list_of_false_positives_keys):
    """
    Generate a text report file.
    """
    with open(filename, 'w', encoding="utf-8") as report_file:
        for elem in text_report_list:
            if elem["key"] not in list_of_false_positives_keys:
                if elem["start_line"] == 'N/A':
                    report_file.write(f'{elem["name"]}\n')
                else:
                    if elem["start_line"] == elem["end_line"]:
                        report_file.write(f'{elem["name"]}:{elem["start_line"]}.{elem["start_col"]}-{elem["end_col"]}\n')
                    else:
                        report_file.write(f'{elem["name"]}:{elem["start_line"]}.{elem["start_col"]} - {elem["end_line"]}.{elem["end_col"]}\n')

                report_file.write('Finding:\n')
                report_file.write(f'\t{elem["key"]}\n')
                for text_line in elem["text"]:
                    report_file.write(f'\t{text_line}\n')
                report_file.write('Code-Snippet:\n')
                for code_snippet_line in elem["code_snippet"]:
                    report_file.write(f'\t{code_snippet_line}\n')
                report_file.write('\n')
        print(f'written {filename}')

def run_single_report(file_path, list_of_false_positives):
    """
    Analyze and Print out a report on console.
    """
    rule_violations_total_number, rule_violations_filtered, findings_dict, findings_description_dict, text_report_list = process_xml_report(file_path)

    output_dict = {}
    output_dict, total_num_wo_false_positives = generate_output(output_dict, findings_dict, findings_description_dict, 'total_num', list_of_false_positives)

    print_single_report_table(file_path, 'NONE', output_dict)
    print_footer_for_single_report(rule_violations_total_number, rule_violations_filtered, total_num_wo_false_positives)

    generate_text_report(text_report_list, '_quality_qnx_aarch64/staticcodeanalysis/report_filtered_single.log', list_of_false_positives)

if __name__ == '__main__':
    parser = argparse.ArgumentParser(
        description="Generate a report / difference from one or two SCA analysis result(s)")
    parser.add_argument('-b', '--base', help='path to base quality report', required=True)
    parser.add_argument('-c', '--compare', help='path to compare quality report', required=False)
    args = vars(parser.parse_args())


    # The following list of known false positives is a proposal to reduce the amount of
    # findings to the more important ones.
    # For some findings there are already Problem WorkItems existing (VRTE-Infastructure).
    # But some of the entries are from the experience of already analyzed findings.
    #
    # A query of the existing Workitems can be generated with the following link:
    # https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_queries/query/5d7677d1-95dc-4ee8-9c54-2f157230b2ea/
    #
    # There is no official decision that all of these findings can be ignored !
    #
    # TODO: move this hardcoded list into a json file which can be read here.
    #
    LIST_OF_KNOWN_FALSE_POSITIVES_KEYS = [
        'check_expensive_to_copy_in_parameter', # AZB 34528 (VRTE-Infastructure)
        'check_definition_duplicate',
        'check_parameter_name_match', # AZB 34995 (VRTE-Infastructure)
        'check_clean_global_namespace',
        'check_bitop_type',
        'check_enum_usage_overloaded_operator', # AZB 34303 (VRTE-Infastructure)

        'check_union_object', # AZB 34869 (VRTE-Infastructure)
        #'check_member_function_missing_static' # needs more complex filtering
        #'check_member_function_missing_const',
        #'check_define_in_block',
        'check_cheap_to_copy_in_parameter',
        'check_friend_declaration',
        'check_non_private_non_pod_field',
        'check_include_guard_missing',
        'check_max_parameters', # AZB 34512 (VRTE-Infastructure)
        'check_static_object_dynamic_initialization',
        'check_new_operator',
        'check_delete_operator',
        'check_multiple_non_interface_bases' # AZB35001 (VRTE-Infastructure)
        ]
    if args['compare'] is not None:
        run_compare(args['base'], args['compare'], LIST_OF_KNOWN_FALSE_POSITIVES_KEYS)

    else:
        run_single_report(args['base'], LIST_OF_KNOWN_FALSE_POSITIVES_KEYS)
