########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################
'''
Utilities for pytest marks
'''


import pytest
def rqm_id(id):
    return pytest.mark.rqm_id(id)
def tests(*needs_ids):
    'Specifies which Needs IDs (e.g. requirement ID) are tested by this testcase'
    return pytest.mark.tests(*needs_ids)
