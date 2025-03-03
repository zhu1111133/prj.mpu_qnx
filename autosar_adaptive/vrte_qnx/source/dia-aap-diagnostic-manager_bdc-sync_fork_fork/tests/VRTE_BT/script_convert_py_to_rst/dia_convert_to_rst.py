from helper_parser import Analyzer
import pathlib
import textwrap
from datetime import datetime
import os
import filecmp
# this script converts a python file with testcases into a .rst file.
# This .rst file can be converted to a html file using sphinx.

# for all files which are created before 2023 but were modified 2023 or later
COMPANY_NAME_BEFORE_2023_AND_MODIFIED_LATER = "Robert Bosch GmbH and ETAS GmbH"
# for all files which are created 2023 or later
COMPANY_NAME_2023_AND_LATER = "ETAS GmbH"

folder_path = pathlib.Path('tests/VRTE_BT/pytest/BT')
can_path = pathlib.Path(
    'tests/VRTE_BT/capl_tests/doip/BinaryTest/TestScript/DoIP')
report_path = pathlib.Path('docs/reports/missing_test_design_report.rst')
report_csv_path = pathlib.Path('docs/reports')
csv_files = ['missingTestDesign.csv',
             'missingTestDesignWithDecorator.csv', 'hasTestDesignWithDecorator.csv']
report_table_names = ["Test functions without Test Design",
                      "Test functions without Test Design - Process Debt",
                      "Test functions where decorator '@MissingTestDesign' must be removed"]


# insert the information about the @MissingTestDesign into the corresponding csv_file
def insert_into_csv(file: str, function_list: list, csv_file: str):
    """
    Insert into csv.
    """
    if not function_list:
        return

    count = len(open(os.path.join(report_csv_path, csv_file), encoding="utf-8").readlines())
    with open(os.path.join(report_csv_path, csv_file), "a+", encoding="utf-8") as f:
        input_string = str(os.path.basename(file))
        for function in function_list:
            input_string += ", " + function + "\n"
            f.write(str(count) + ', ' + input_string)
            input_string = ''
            count += 1
    return

# generate the rst content for the missing_test_design_report


def create_report_table():
    """
    Creates the report table.
    """
    with open(report_path, "a+", newline='\n', encoding="utf-8") as f:
        f.write(textwrap.dedent(
                        f'''\
                        Missing Test Design Report
                        ==========================

                        '''
                    ))
        for count, csv_file in enumerate(csv_files):
            if len(open(os.path.join(report_csv_path, csv_file), encoding="utf-8").readlines()) > 1:
                f.write(textwrap.dedent(
                            f'''\
                            **{report_table_names[count]}**

                            '''
                        ))
                f.write(textwrap.dedent(
                            f'''\
                            .. csv-table::
                               :header: "Test file", "Test function"
                               :file: {csv_file}

                            '''
                        ))
    return


testFiles = []

testFiles.extend(sorted(can_path.glob('**/*.can')))
testFiles.extend(sorted(folder_path.glob('**/test_*.py')))

RST_FILENAME = ""
TEMP_RST = ""

# delete csv file content
for csv in csv_files:
    f = open(os.path.join(report_csv_path, csv), "w+", encoding="utf-8")
    f.write(', File, Function\n')
    f.close()
for test_file in testFiles:
    if test_file.is_file():
        if test_file.suffix == '.py':
            relpath = test_file.relative_to(folder_path.parent)
        elif test_file.suffix == '.can':
            relpath = test_file.relative_to(can_path.parent)

        # get all relevant information about the testcase
        a = Analyzer(test_file)
        testcase_data = a.getTestCaseData()

        insert_into_csv(test_file, testcase_data["noDecorator"], csv_files[0])
        insert_into_csv(test_file, testcase_data["hasDecorator"], csv_files[1])
        insert_into_csv(
            test_file, testcase_data["hasDecorator_and_TestDesign"], csv_files[2])

        RST_FILENAME = test_file.with_suffix(".rst")
        TEMP_RST = pathlib.Path(os.path.splitext(
            test_file)[0] + "_temp").with_suffix(".rst")

        current_year = datetime.now().year
        YEAR_STRING = str(current_year)
        OLD_YEAR = current_year

        # if the file already exists, if it had been changed and if the copyright year in the file is different to the current year,
        # we write "oldYear - currentYear" into the file, e.g. "2020 - 2021"
        # if the oldYear is identical to the currentYear or the file does not exist yet or if it has not been changed, we simply write the current year
        # initialize copyright line with default information
        COMPANY_NAME = COMPANY_NAME_2023_AND_LATER
        SECOND_LINE = "  @copyright {year_string} {company_name}. All rights reserved.".format(year_string = YEAR_STRING, company_name = COMPANY_NAME)
        if RST_FILENAME.exists():
            with open(RST_FILENAME, "r", encoding="utf-8") as f:
                # get copyright line from current rst file and cut off the closing \n
                SECOND_LINE = f.readlines()[1][0:-1]

        with open(TEMP_RST, "w", newline='\n', encoding="utf-8") as f:
            f.write(textwrap.dedent(
                f'''\
                ..
                {SECOND_LINE}
                   ATTENTION: This file is automatically generated! Please don't edit it manually.

                   Please add the necessary information into the test script itself and then run do_build_doc.py or trigger cmake build to regenerate this file.


                '''
            ))
            CURRENT_CLASS = ''
            for i, (func_name, class_name) in enumerate(testcase_data["functions"]):

                # write class definition as title
                if not CURRENT_CLASS == class_name:
                    f.write(textwrap.dedent(
                        f'''\
                        {class_name}
                        {'='*len(class_name)}

                        '''
                    ))
                    CURRENT_CLASS = class_name

                # check if any tags were matched, otherwise append empty string
                if( not testcase_data["tags"]):
                    testcase_data["tags"].append("")

                f.write(textwrap.dedent(
                    f'''\
                    .. test_spec:: {'.'.join(relpath.with_suffix('').parts)}.{class_name}::{func_name}
                       :id: TS_BT_{class_name}_{func_name}
                       :status: {testcase_data["status"][i]}
                       :tests:{testcase_data["req_ids"][i]}{"," if testcase_data["req_ids"][i] else ""} [[tr_link_bin_testspec()]]
                       :tags: {testcase_data["tags"][i]}

                    '''
                ))

                if testcase_data["testDesign"][i]:
                    f.write(textwrap.indent(
                       testcase_data["testDesign"][i], "   "))
                    f.write('\n\n\n')

                f.write(
                    textwrap.indent(
                        textwrap.dedent(
                            f'''\
                               Test Steps
                               ----------

                            '''
                        ),
                        "   ",
                    )
                )

                for j, s in enumerate(testcase_data["testSteps"][i]):
                    step_rst = textwrap.dedent(
                        f'''\
                        {j+1}. {s}

                           **Expected Result:**
                           {testcase_data["exp_result"][i][j]}

                        '''
                    )

                    f.write(textwrap.indent(step_rst, "   "))

                f.write('\n\n\n')

        # check if the .rst file was updated, if not discard created file
        if RST_FILENAME.is_file():
            if filecmp.cmp(RST_FILENAME, TEMP_RST):
                os.remove(TEMP_RST)
            else:
                print("Updated test specification " +
                      os.path.splitext(test_file.name)[0] + ".rst for " + test_file.name)
                os.remove(RST_FILENAME)
                os.rename(TEMP_RST, RST_FILENAME)

                # update copyright year, if needed
                if RST_FILENAME.exists():
                    UPDATE_OF_YEAR_NEEDED = False
                    copyrightPos = SECOND_LINE.find("@copyright ")
                    if copyrightPos > 0:
                        # copyright is found directly after the search string.
                        # Since search string has length of 11,
                        # the year can be found between pos+11 and pos+15
                        OLD_YEAR = int(
                            SECOND_LINE[copyrightPos+11:copyrightPos+15])
                        OLD_YEAR_2 = OLD_YEAR
                        if SECOND_LINE[copyrightPos+15:copyrightPos+16] == "-":
                            OLD_YEAR_2 = int(
                                SECOND_LINE[copyrightPos+16:copyrightPos+17])
                        if OLD_YEAR_2 != current_year:
                            UPDATE_OF_YEAR_NEEDED = True
                            YEAR_STRING = str(OLD_YEAR) + \
                                '-' + str(current_year)
                    if UPDATE_OF_YEAR_NEEDED:
                        if OLD_YEAR < 2023:
                            COMPANY_NAME = COMPANY_NAME_BEFORE_2023_AND_MODIFIED_LATER
                        else:
                            COMPANY_NAME = COMPANY_NAME_2023_AND_LATER
                        with open(RST_FILENAME, "r", encoding="utf-8") as f:
                            f.seek(0)
                            lines = f.readlines()
                            lines[1] = "   @copyright " + YEAR_STRING + \
                                " " + COMPANY_NAME + ". All rights reserved.\n"
                        with open(RST_FILENAME, "w", encoding="utf-8") as f:
                            f.writelines(lines)

        else:
            print("Created test specification " +
                  os.path.splitext(test_file.name)[0] + ".rst for " + test_file.name)
            os.rename(TEMP_RST, RST_FILENAME)

    else:
        print(test_file.name + "does not exists")
        testFiles.remove(test_file)


if os.path.exists(report_path):
    os.remove(report_path)


create_report_table()
