""" Class providing gtest parsing capability to switch test cases from fail to skip for the xfail case. """
# Input is not User generated - no security risk
import xml.etree.ElementTree as ET   # nosec
import csv
import re
from typing import List

# Declaring constants
CSVELEMENT_FILE_NAME = 0
CSVELEMENT_TEST_NAME = 1
CSVELEMENT_PWI = 2
CSVELEMENT_COMMENT = 3


class GTestParse():
    ''' Class to change gtest XML reports to take into account XFAIL tests '''

    def csv_read(self, file):
        ''' Opens the csv file with the list of failing tests, csv needs to have the following columns: 'Test File Name', 'Test Name', 'PWI', 'Comment'
        This step can be skipped and a list with the same properties can be directly fed to the xml_parse method to the xpectedtofail variable '''
        csvdata = []
        with open(file, newline='', encoding='utf-8') as csvfile:
            expectedtofailist = csv.reader(csvfile, delimiter=',')
            index = 0
            for rows in expectedtofailist:
                if (index != 0):
                    csvdata.append(rows)
                index += 1

        return(csvdata)

    def check_report(self, reportcategories, report, data):
        ''' Retrieves the report's results within the different possible categories: 'tests', 'failures', 'disabled', 'skipped', 'errors' '''
        for idx, cat in enumerate(reportcategories):
            if (cat in data):
                report[idx] = int(data[cat])
            else:
                report[idx] = 0

        return(report)

    def xml_parse(self, xmlfilepath, xmlfilename, xpectedtofail, logger):
        ''' Opens, analyses and changes the XFAIL error reporting to skipped with comments '''
        comment = ''
        status = ''

        if (xmlfilename[-3:] != 'xml'):
            return ('Success')

        try:
            tree = ET.parse(xmlfilepath + xmlfilename)
            root = tree.getroot()

            totalreport = [0] * 5
            reportcategories = ['tests', 'failures', 'disabled', 'skipped', 'errors']

            for treeroot in root:
                status = ''
                nberror = treeroot.attrib['failures']
                foundxfail = 0

                data = treeroot.attrib

                # logger.info('Initial test results:')
                # logger.info(data)

                report = [0] * 5
                report = self.check_report(reportcategories, report, data)

                if (report[1] == 0 and report[2] == 0 and report[3] == 0 and report[4] == 0):
                    status = 'Success'
                else:
                    for idx, rep in enumerate(report):
                        if (rep != 0):
                            if (status != 'failures'):
                                status = reportcategories[idx]

                if (status == 'failures'):
                    for testcase in treeroot.iter('testcase'):
                        testdata = testcase.attrib
                        comment = ''

                        for element in xpectedtofail:
                            if (xmlfilename == element[CSVELEMENT_FILE_NAME] and testdata['name'] == element[CSVELEMENT_TEST_NAME]):
                                comment = 'Comment: ' + element[CSVELEMENT_COMMENT] + ' - PWI #: ' + element[CSVELEMENT_PWI]

                        if(bool(re.match('xfail', testdata['name'], re.I))):
                            logger.info('********* XFAIL - test is marked as fail *********')
                            foundxfail += 1
                            foundfailure = 0

                            for failcase in reversed(testcase):
                                logger.info(failcase.tag)
                                if (failcase.tag == 'failure'):
                                    testcase.remove(failcase)
                                    foundfailure = 1

                            if (foundfailure == 1):
                                # Removed the fail from the logs and in the recap - add a skip
                                report[1] -= 1
                                treeroot.attrib['failures'] = str(report[1])
                                report[3] += 1
                                treeroot.attrib['skipped'] = str(report[3])
                                # add an element to it
                                new_data = ET.SubElement(testcase, 'skipped')

                                if (comment != ''):
                                    new_data.attrib['message'] = comment
                                else:
                                    new_data.attrib['message'] = 'No documentation available explaining the XFail status'
                                new_data.attrib['type'] = 'pytest.mark.xfail'

                # Unexepected Pass usecase
                if (foundxfail == 0 or int(foundxfail) > int(nberror)):
                    for testcase in treeroot.iter('testcase'):
                        testdata = testcase.attrib
                        if(bool(re.match('xfail', testdata['name'], re.I)) and testcase.find('skipped') is None):
                            # add an element to it
                            new_data = ET.SubElement(testcase, 'failures')
                            new_data.attrib['message'] = 'Unexpected Pass - Please update the test'
                            new_data.attrib['type'] = 'pytest.mark.xpass'

                            # Remove a Pass and add a Fail
                            logger.info('********* XPASS - Please adjust your XFail list - test is marked as fail *********')
                            report[1] += 1
                            treeroot.attrib['failures'] = str(report[1])
                            report[0] -= 1
                            treeroot.attrib['tests'] = str(report[0])

                for idx, rep in enumerate(report):
                    totalreport[idx] = totalreport[idx] + rep

                # logger.info('After taking XFail and XPass into account:')
                # logger.info(data)

            if (totalreport[1] == 0 and totalreport[4] == 0):
                status = 'Success'
            else:
                # logger.info(totalreport)
                for idx, rep in enumerate(totalreport):
                    if (rep != 0):
                        if (status != 'failures'):
                            status = reportcategories[idx]

            root.set('skipped', str(totalreport[3]))
            root.attrib['tests'] = str(totalreport[0])
            root.attrib['failures'] = str(totalreport[1])
            root.attrib['disabled'] = str(totalreport[2])
            root.attrib['errors'] = str(totalreport[4])
            tree.write(xmlfilepath + xmlfilename)

        except ET.ParseError:
            logger.warning("XML file is empty or erroneous, status set to Error...")
            status = 'Error'
            # raise ValueError('Test Report is erroneous')

        return (status)
