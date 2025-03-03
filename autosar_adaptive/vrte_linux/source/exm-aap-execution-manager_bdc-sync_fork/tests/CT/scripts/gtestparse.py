import xml.etree.ElementTree as ETo
import defusedxml.ElementTree as ET
import csv
import re
from typing import List


class GTestParse():

    test_list: List[str] = []
    all_test: List[str] = []

    def CSVRead(self, file):
        csvdata = []
        with open(file, newline='') as csvfile:
            expectedtofailist = csv.reader(csvfile, delimiter=',')
            index = 0
            for rows in expectedtofailist:
                if (index != 0):
                    csvdata.append(rows)
                index += 1

        return(csvdata)

    def CheckReport(self, reportcategories, report, data, logger):
        for idx, cat in enumerate(reportcategories):
            report[idx] = int(data[cat])

        return(report)

    def XMLParse(self, xmlfilename, xpectedtofail, logger):
        comment = ''

        if (xmlfilename[-3:] == 'xml'):
            try:
                tree = ET.parse(xmlfilename)
                root = tree.getroot()

                logger.info(root.attrib)
                totalreport = [0] * 5
                reportcategories = ['tests', 'failures', 'disabled', 'skipped', 'errors']

                for treeroot in root:
                    name = ''
                    status = ''

                    data = treeroot.attrib

                    logger.info('Initial test results:')
                    logger.info(data)

                    name = data['name']

                    report = [0] * 5
                    report = self.CheckReport(reportcategories, report, data, logger)

                    if (report[1] == 0 and report[2] == 0 and report[3] == 0 and report[4] == 0):
                        status = 'Success'
                    else:
                        for idx, rep in enumerate(report):
                            if (rep != 0):
                                status = reportcategories[idx]

                    for element in xpectedtofail:
                        logger.info(element[0])
                        if (name == element[0]):
                            foundfail = 0
                            if (status == 'failures'):
                                comment = 'Comment: ' + element[2] + ' - PWI #: ' + element[1]

                                for testcase in treeroot.iter('testcase'):
                                    testdata = testcase.attrib
                                    if(bool(re.match('xfail', testdata['name'], re.I))):
                                        logger.info(testdata)

                                        for failcase in testcase:
                                            if (failcase.tag == 'failure'):
                                                testcase.remove(failcase)

                                                foundfail = 1
                                                # Removed the fail from the logs and in the recap - add a skip
                                                report[1] -= 1
                                                treeroot.attrib['failures'] = str(report[1])
                                                report[3] += 1
                                                treeroot.attrib['skipped'] = str(report[3])
                                                # add an element to it
                                                new_data = ETo.SubElement(testcase, 'skipped')

                                                if (comment != ''):
                                                    new_data.attrib['message'] = comment
                                                else:
                                                    new_data.attrib['message'] = 'No documentation available explaining the XFail status'
                                                new_data.attrib['type'] = 'pytest.mark.xfail'

                            if (status == 'Success'):
                                # Unexepected Pass usecase
                                if (foundfail == 0):
                                    # Remove a Pass and add a Fail
                                    logger.info('********* XPASS - Please adjust your XFail list - test is marked as fail *********')
                                    report[1] += 1
                                    treeroot.attrib['failures'] = str(report[1])
                                    report[0] -= 1
                                    treeroot.attrib['tests'] = str(report[0])

                                    for testcase in treeroot.iter('testcase'):
                                        testdata = testcase.attrib
                                        if(bool(re.match('xfail', testdata['name'], re.I))):
                                            # add an element to it
                                            new_data = ETo.SubElement(testcase, 'failures')
                                            new_data.attrib['message'] = 'Unexpected Pass - Please update the test'
                                            new_data.attrib['type'] = 'pytest.mark.xpass'

                    for idx, rep in enumerate(report):
                        totalreport[idx] = totalreport[idx] + rep

                    logger.info('After taking XFail and XPass into account:')
                    logger.info(data)
                    logger.info(totalreport)

                root.set('skipped', str(totalreport[3]))
                root.attrib['tests'] = str(totalreport[0])
                root.attrib['failures'] = str(totalreport[1])
                root.attrib['disabled'] = str(totalreport[2])
                root.attrib['errors'] = str(totalreport[4])
                tree.write(xmlfilename)

            except ET.ParseError:
                logger.warning("XML file is empty or erroneous, status set to Error...")
                # raise ValueError('Test Report is erroneous')

    def CheckXpeckToFail(self, csvlist, logger):

        logger.info(self.test_list)
        for test in self.test_list:
            logger.info(test)
            if (test[0] != ''):
                for element in csvlist:
                    comment = ''
                    # logger.info('Test: %s, has the following status: %s', name, element)
                    if (test[0] == element[0]):
                        if (test[1] == 'Fail'):
                            # logger.info('%s marked as expected to fail found and failed', name)
                            test[1] = 'XFail'
                            comment = element[2] + ' - PWI #: ' + element[1]
                        else:
                            if (test[1] == 'Success'):
                                # logger.info('%s marked as expected to fail found and Unexepectedly was successful', name)
                                test[1] = 'XPass'

            self.all_test.append([test[0], test[1], comment])

    def Get_all_test_list(self):
        return (self.all_test)
