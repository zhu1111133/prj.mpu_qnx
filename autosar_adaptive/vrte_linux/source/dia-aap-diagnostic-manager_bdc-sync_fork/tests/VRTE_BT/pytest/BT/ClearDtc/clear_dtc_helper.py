########################################################################################################################
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
ClearDtc subfunctions
"""

import os
import sys
import pathlib
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
from lib.uds_if.uds_if import UdsIf
from lib.dia_debug import ScopeTrace
import lib.utils as utils
import lib.dia_fnv1a_hash as dia_fnv1a_hash
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

### method to check NRC72
def make_dem_log_folder(netConfig, fileName):
    result = os.system(F"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {netConfig.sshPort} root@{netConfig.ipAddress} test -e /opt/vrte/dia-diagnostic-manager/var/{fileName} && exit 0 || exit 1") >> 8
    if (result == 1):
        # dem.log folder not exist
        print(F'make {fileName} folder')
        os.system(F"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {netConfig.sshPort} root@{netConfig.ipAddress} mkdir /opt/vrte/dia-diagnostic-manager/var/{fileName} && exit 0 || exit 1")
    return result

def delete_dem_log_folder(netConfig, makeFlag, fileName):
    if (makeFlag == 1):
        print(F'delete {fileName} folder')
        os.system(F"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {netConfig.sshPort} root@{netConfig.ipAddress} rmdir /opt/vrte/dia-diagnostic-manager/var/{fileName}/")

def rename_master_file_name(netConfig, fileName):
    result = os.system(F"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {netConfig.sshPort} root@{netConfig.ipAddress} test -e /opt/vrte/dia-diagnostic-manager/var/{fileName}/master && exit 0 || exit 1") >> 8
    if (result == 0):
        # dem.log folder exist
        print(F'rename {fileName}/master')
        os.system(F"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {netConfig.sshPort} root@{netConfig.ipAddress} mv /opt/vrte/dia-diagnostic-manager/var/{fileName}/master /opt/vrte/dia-diagnostic-manager/var/{fileName}/master_save")
    return result

def revert_master_file_name(netConfig, renameFlag, fileName):
    if (renameFlag == 0):
        print(F'revert {fileName}/master')
        os.system(F"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {netConfig.sshPort} root@{netConfig.ipAddress} mv /opt/vrte/dia-diagnostic-manager/var/{fileName}/master_save /opt/vrte/dia-diagnostic-manager/var/{fileName}/master")

### Expected response data for SF04 and SF18
# DID 61823 (0xF17F)
F17F_DATA = '00 02 01 00 02 01 00 02 01 00 02 01 01 01'

F17F_DATA_LIST = [0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x01, 0x01]

# DID 61825 (0xF181)
F181_DATA = '00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 '\
            '02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 '\
            '00 02 01 00 02 01 00 02 00 01 01 00 02 01 00 02 '\
            '01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 '\
            '02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 '\
            '00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 '\
            '02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 '\
            '00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 '\
            '01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 '\
            '02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 '\
            '00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 '\
            '02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 '\
            '00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 '\
            '01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 '\
            '02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 '\
            '00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 '\
            '02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 '\
            '00 02 01 00 02 01 00 02'

F181_DATA_LIST = [0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00,\
            0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01,\
            0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x00, 0x01, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02,\
            0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00,\
            0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02,\
            0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00,\
            0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01,\
            0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02,\
            0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00,\
            0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02,\
            0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00,\
            0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01,\
            0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02,\
            0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00,\
            0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02,\
            0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00,\
            0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02, 0x01,\
            0x00, 0x02, 0x01, 0x00, 0x02, 0x01, 0x00, 0x02]

# DID 61456 (0xF010)
F010_DATA = '00 02 01 00 03 06 06'

F010_PADDING_DATA_LIST = [0xFF for i in range(366)]

F010_PADDING_DATA = 'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF '\
                    'FF FF FF FF FF FF'

F010_DATA_LIST = [0x00, 0x02, 0x01, 0x00, 0x03, 0x06, 0x06]

# DID 61840 (0xF190)
F190_DATA = '00 02 01 00 03 06 06 00 02 01 00 03 06 06 01 02 '\
            '03'

F190_DATA_LIST = [0x00, 0x02, 0x01, 0x00, 0x03, 0x06, 0x06, 0x00, 0x02, 0x01, 0x00, 0x03, 0x06, 0x06, 0x01, 0x02,\
            0x03]

# DID 61841 (0xF191)
F191_DATA_LIST = [0x00, 0x02, 0x01, 0x00, 0x03, 0x06, 0x06, 0x00, 0x02, 0x01, 0x00, 0x03, 0x06, 0x06]

# DID 61842 (0xF192)
F192_DATA = '0D 0E 0F 02 03 04 05 06 07 08 09 0A 0B 0C 01 02'
### Expected response data for SF04 and SF18

# DID 61842 (0xF192). Other value which comes from TestAppData.json file
F192_DATA_LIST = [0x0D, 0x0E, 0x0F, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x01, 0x02]

EXTENDED_DATA_EDR1_LIST = [0xAA, 0xBB, 0xBB, 0xCC, 0xCC, 0xCC, 0xCC, 0xDD]

EXTENDED_DATA_EDR2_LIST = [0xAB, 0xCC, 0xCC, 0xCC, 0xCC, 0xDD, 0xBB, 0xBB]

EXTENDED_DATA_EDR3_LIST = [0xDD, 0xDD, 0xBB, 0xDD, 0xCC, 0xCC, 0xCC]

EXTENDED_DATA_EDR4_LIST = [0xDD]

EXTENDED_DATA_EDR5_LIST = [0xFE, 0xAC, 0xDC]

EXTENDED_DATA_EDR1_LIST_AFTER_UPDATE = [0x99, 0xBB, 0xBB, 0xCC, 0xCC, 0xCC, 0xCC, 0xDD]

EXTENDED_DATA_EDR2_LIST_AFTER_UPDATE = [0x98, 0xCC, 0xCC, 0xCC, 0xCC, 0xDD, 0xBB, 0xBB,]

EXTENDED_DATA_EDR3_LIST_AFTER_UPDATE = [0x97, 0xDD, 0xBB, 0xDD, 0xCC, 0xCC, 0xCC]

EXTENDED_DATA_EDR4_LIST_AFTER_UPDATE = [0x96]

EXTENDED_DATA_EDR5_LIST_AFTER_UPDATE = [0xDE, 0xAC, 0xDC]

def cause_fail_event(f_net_config, f_itc_index):
    '''
    Cause fail event for the ITC with the index f_itc_index.
    '''
    if f_itc_index in ITC_MAPPING_DICT:
        mapping_id = ITC_MAPPING_DICT[f_itc_index]['mapping']
        # Call MonitorAction(fail)
        if not DiaTestAppManager(f_net_config).monitor_request_cause_fail_event(f_id = mapping_id):
            print(f'ERROR: monitor_request_cause_fail_event for id \'{mapping_id}\' failed')
            return False
    else:
        print(f'ERROR: ITC{f_itc_index} not found in helper.ITC_MAPPING_DICT')
        return False

    return True

def generateFakeErrorEntryAndPersistData(f_dc, f_ITC, f_net_config):
    """
    Generates a fake error entry with the given ITC.

    Hint:
    Currently there is a bug in the production code that data is not written
    after the first BB service. Therefore it has to be called a second time.
    This should be removed as soon as the problem is fixed.
    """
    dummy = ScopeTrace('generateFakeErrorEntry')
    (dummy)

    uds_if = UdsIf(f_dc)

    # GenerateFakeErrorEntry for DTC which is connected to snapshot data
    if False == cause_fail_event(f_net_config, f_ITC):
        return False

    # wait for 1 second
    if False == uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1):
        return False

    # initiate persisting the event memory
    return persist_error_memory(f_dc)

def generateFakeErrorEntryAndPersistData_deprecated(f_dc, f_ITC, f_net_config):
    """
    Generates a fake error entry with the given ITC.

    This function is DEPRECATED. But it has to be used because some ITCs are not
    correctly mapped in the the Dext configuration files and therefore this old
    way has to be used until the configuration fiels are fixed.
    """
    dummy = ScopeTrace('generateFakeErrorEntry')
    (dummy)

    uds_if = UdsIf(f_dc)

    if f_ITC in ITC_MAPPING_DICT:
        itc = ITC_MAPPING_DICT[f_ITC]['itc']

    # GenerateFakeErrorEntry for DTC which is connected to snapshot data
    if (False == uds_if.SVC_BB_Utility.send_0xBB_GenerateFakeErrorEntry_FAILED(itc)):
        return False

    # wait for 1 second
    if (False == uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1)):
        return False

    # initiate persisting the event memory
    if (False == uds_if.SVC_BB_Utility.send_persist_error_memory()):
        return False

    # wait for 1 second
    if (False == uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1)):
        return False

    return True


def persist_error_memory(f_dc):
    uds_if = UdsIf(f_dc)

    # initiate persisting the event memory
    if False == uds_if.SVC_BB_Utility.send_persist_error_memory():
        return False

    # wait for 1 second
    if False == uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1):
        return False

    return True

class StatusOfDTC():
    '''
    Class for managing a status of DTC.
    '''
    def __init__(self, f_list_of_bits = [], f_value = 0x00):
        '''
        Constructor.
        Optional parameter 1 is a list of bits. The 8 bit status which is stored in <value>
        will be set from the content of <f_list_of_bits>.
        Optional parameter 2 is a hexadecimal value. If f_list_of_bits is empty, self.value will be set to f_value.
        In case that both parameters are set, f_list_of_bits has priority.
        '''
        self.dict_of_bits = {   'testFailed'                         : 0x01,
                                'testFailedThisOperationCycle'       : 0x02,
                                'pendingDTC'                         : 0x04,
                                'confirmedDTC'                       : 0x08,
                                'testNotCompletedSinceLastClear'     : 0x10,
                                'testFailedSinceLastClear'           : 0x20,
                                'testNotCompletedThisOperationCycle' : 0x40,
                                'warningIndicatorRequested'          : 0x80 }

        self.value = f_value

        if f_list_of_bits:
            self.set_status(f_list_of_bits)

    def get_numeric(self):
        '''
        Returns self.value as value.
        '''
        return self.value

    def get_as_string(self):
        '''
        Returns self.value as string, i.e. '27' in case of content is 0x27.
        '''
        return f'{self.value:x}'

    def get_list_of_bits(self):
        '''
        returns a list of bit names which are set in <self.value>
        '''
        return_value = []
        for key, value in self.dict_of_bits.items():
            if (self.value & value) == value:
                return_value.append(key)
        return return_value

    def check_if_bits_are_set(self, f_list_of_bits):
        '''
        Check if all the bits in f_list_of_bits are set in self.value.
        '''
        list_of_bits = self.get_list_of_bits()

        if(all(x in list_of_bits for x in f_list_of_bits)):
            return True

        return False

    def set_status(self, f_list_of_bits):
        '''
        Set self.value depending on the bits which are set in <f_list_of_bits>.
        '''
        self.value = self.generate_dtc_status(f_list_of_bits)

    def generate_dtc_status( self, f_list_of_bits ):
        '''
        Set <value> based on the bits in <f_list_of_bits>
        '''
        return_value = 0x00
        for entry in f_list_of_bits:
            print(f'entry = {entry}')
            if entry in self.dict_of_bits:
                return_value |= self.dict_of_bits[entry]
            else:
                print(f'ERROR: Unknown bit name: {entry}')
                return 0x00
        print(f'returning: {hex(return_value)}')
        return return_value

ITC_DTC_0x112233_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0x112233_Event") # ITC1
ITC_DTC_0x123456_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0x123456_Event") # ITC2
ITC_DTC_0x321654_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0x321654_Event") # ITC3
ITC_DTC_0xabcdef_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0xabcdef_Event") # ITC4
ITC_DTC_0xbbccdd_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0xbbccdd_Event") # ITC5
ITC_DTC_0xbcdefa_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0xbcdefa_Event") # ITC6
ITC_DTC_0xcdefab_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0xcdefab_Event") # ITC7
ITC_DTC_0xefabcd_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0xefabcd_Event") # ITC8
ITC_DTC_0xccbbdd_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0xccbbdd_Event") # ITC9
ITC_DTC_0xccddbb_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0xccddbb_Event") # ITC10
ITC_DTC_0x654321_Event = dia_fnv1a_hash.get_fnv_1a_hash("DTC_0x654321_Event") # ITC11

# The following map contains information from different locations.
# 'itc' is the hash from the name of the DTC. It will be taken here from clear_dtc_helper alias 'helper'. These hashes can also be found in 'aradiagd__prp_class1_SWCL_flatcfg.json'
# 'mapping' can be found in 'EventmanagementTestAppConfig.json', field 'test_app_id' for the monitors of the DTCs. 'FF' means 'unknown yet' because there is no entry in 'EventmanagementTestAppConfig.json'
# 'dtc' can be found as field 'dtcName' in 'aradiagd__prp_class1_SWCL_flatcfg.json'. Here the string for usage in the UDS messages will be defined.
# 'tripCounterThreshold' can be found as field 'tripCounterThreshold' in 'aradiagd__prp_class1_SWCL_flatcfg.json'. Currently this info is not used in the tests.
# 'agingAndDisplacement' is related to the setting 'statusBitHandlingTestFailedSinceLastClear == StatusBitAgingAndDisplacement' and can be found in 'aradiagd__prp_class1_SWCL_flatcfg.json' Currently this info is not used in the tests.
# 'recordNumber' results from code
# 'location' for the DTCs can be found in 'aradiagd__prp_class1_SWCL_flatcfg.json' in field 'fileName'

ITC_MAPPING_DICT = {
     1: { 'itc' : ITC_DTC_0x112233_Event, 'mapping': 'FF', 'dtc': '11 22 33', 'tripCounterThreshold': 1, 'agingAndDisplacement': 0, 'recordNumber':  1, 'location': '0001-demPrimary' }, # Hint: no mapping available
     2: { 'itc' : ITC_DTC_0x123456_Event, 'mapping': '0A', 'dtc': '12 34 56', 'tripCounterThreshold': 2, 'agingAndDisplacement': 0, 'recordNumber':  2, 'location': '0001-demPrimary' },
     3: { 'itc' : ITC_DTC_0x321654_Event, 'mapping': '0E', 'dtc': '32 16 54', 'tripCounterThreshold': 1, 'agingAndDisplacement': 0, 'recordNumber':  3, 'location': '0001-demPrimary' },
     4: { 'itc' : ITC_DTC_0xabcdef_Event, 'mapping': '0B', 'dtc': 'AB CD EF', 'tripCounterThreshold': 1, 'agingAndDisplacement': 0, 'recordNumber':  5, 'location': '0001-demPrimary' },
     5: { 'itc' : ITC_DTC_0xbbccdd_Event, 'mapping': 'FF', 'dtc': 'BB CC DD', 'tripCounterThreshold': 1, 'agingAndDisplacement': 1, 'recordNumber':  1, 'location': '0001-demUser000' }, # Hint: no mapping available
     6: { 'itc' : ITC_DTC_0xbcdefa_Event, 'mapping': '0C', 'dtc': 'BC DE FA', 'tripCounterThreshold': 1, 'agingAndDisplacement': 1, 'recordNumber':  2, 'location': '0001-demUser000' },
     7: { 'itc' : ITC_DTC_0xcdefab_Event, 'mapping': '0D', 'dtc': 'CD EF AB', 'tripCounterThreshold': 1, 'agingAndDisplacement': 0, 'recordNumber':  1, 'location': '0001-demUser255' },
     8: { 'itc' : ITC_DTC_0xefabcd_Event, 'mapping': '0F', 'dtc': 'EF AB CD', 'tripCounterThreshold': 1, 'agingAndDisplacement': 1, 'recordNumber':  3, 'location': '0001-demUser000' },
     9: { 'itc' : ITC_DTC_0xccbbdd_Event, 'mapping': '10', 'dtc': 'CC BB DD', 'tripCounterThreshold': 0, 'agingAndDisplacement': 0, 'recordNumber':  0, 'location': '?'               }, # Hint record number and location not available
    10: { 'itc' : ITC_DTC_0xccddbb_Event, 'mapping': 'FF', 'dtc': 'CC DD BB', 'tripCounterThreshold': 1, 'agingAndDisplacement': 0, 'recordNumber':  6, 'location': '0001-demPrimary' }, # Hint: no mapping available
    11: { 'itc' : ITC_DTC_0x654321_Event, 'mapping': '15', 'dtc': '65 43 21', 'tripCounterThreshold': 1, 'agingAndDisplacement': 0, 'recordNumber':  4, 'location': '0001-demPrimary' },
}