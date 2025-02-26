#!/usr/bin/python
# ************************************************************************
# *                                                                      *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.    *
# * The reproduction, distribution and utilization of this document as   *
# * well as the communication of its contents to others without explicit *
# * authorization is prohibited. Offenders will be held liable for the   *
# * payment of damages. All rights reserved in the event of the grant of *
# * a patent, utility model or design.                                   *
# *                                                                      *
# ************************************************************************

"""
sca_check_local_machine Module
"""

from sca_analysis import analyze_sca_report

def sca_check_local_machine():
    """
    sca_check_local_machine function
    """
    data = ''
    data, _ = analyze_sca_report('.', False)
    print(data)

# main
if __name__ == "__main__":
    sca_check_local_machine()
