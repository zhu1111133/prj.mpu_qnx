#!/usr/bin/python
####################################################################################################
# \file
#
# \brief  Fetch the total number of rule violations from file
#        _quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml
#
# \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
####################################################################################################
import xml.etree.ElementTree as ET

def fetch_number_of_rule_violations():
    """
    Open the file '_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml'
    and parse it to get the value of the total number of rule violations.
    """
    tree = ET.parse('_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml')
    root = tree.getroot()

    for child in root:
        if 'analysis' in child.tag:
            for sub_child in child:
                if 'summary' in sub_child.tag:
                    for attrib in sub_child.attrib:
                        if 'rule_violations' in attrib:
                            return sub_child.attrib["rule_violations"]
    print("ERROR: Cannot determine number of rule_violations")
    return 0

if __name__ == '__main__':
    print (f"Rule-Violations: {fetch_number_of_rule_violations()}")
