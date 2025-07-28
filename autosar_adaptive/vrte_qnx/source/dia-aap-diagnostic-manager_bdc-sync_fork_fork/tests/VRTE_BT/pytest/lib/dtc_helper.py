# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

"""
DTC helper functions
"""

import time
from lib.uds_if.uds_if import UdsIf
from lib.dia_debug import ScopeTrace
import lib.dia_fnv1a_hash as dia_fnv1a_hash
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
import lib.utils as utils
import pathlib
import json

### method to check NRC72
def make_dem_log_folder(ssh_client, fileName):
    result = 0 # indicate, if the folder is created
    ssh_cmd = f'test -e /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}'
    exit_status, _, _ = utils.exec_ssh_command_blocking(ssh_client, ssh_cmd)
    if (exit_status != 0):
        result = 1
        # folder does not exist, create
        print(F'make {fileName} folder')
        ssh_cmd = f'mkdir -p /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}'
        utils.exec_ssh_command_blocking(ssh_client, ssh_cmd)
    return result

def delete_dem_log_folder(ssh_client, makeFlag, fileName):
    if (makeFlag == 1):
        print(F'delete {fileName} folder')
        ssh_cmd = f'rmdir /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}'
        utils.exec_ssh_command_blocking(ssh_client, ssh_cmd)

def rename_master_file_name(ssh_client, fileName):
    result = 0 # indicate, if the file is renamed
    ssh_cmd = f'test -e /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}/master'
    exit_status, _, _ = utils.exec_ssh_command_blocking(ssh_client, ssh_cmd)
    if (exit_status == 0):
        result = 1
        # file exists, rename
        print(f'rename {fileName}/master')
        ssh_cmd = f'mv /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}/master /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}/master_save'
        exit_status, stdout, stderr = utils.exec_ssh_command_blocking(ssh_client, ssh_cmd)
        if (exit_status != 0):
            print(f'command rename {fileName}/master failed')
            print(stdout)
            print(stderr)
        # wait for the file to be renamed
        for _ in range(10):
            ssh_cmd = f'test -e /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}/master'
            exit_status, _, _ = utils.exec_ssh_command_blocking(ssh_client, ssh_cmd)
            if (exit_status != 0):
                break
            time.sleep(0.3)
        else:
            print(f'rename {fileName}/master failed')
    return result

def revert_master_file_name(ssh_client, renameFlag, fileName):
    if (renameFlag == 1):
        print(F'revert {fileName}/master')
        ssh_cmd = f'mv /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}/master_save /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}/master'
        exit_status, stdout, stderr = utils.exec_ssh_command_blocking(ssh_client, ssh_cmd)
        if (exit_status != 0):
            print(f'command revert {fileName}/master failed')
            print(stdout)
            print(stderr)
        # wait for the file to be reverted
        for _ in range(10):
            ssh_cmd = f'test -e /opt/vrte/dia-diagnostic-manager/per/var/user_data/{fileName}/master_save'
            exit_status, _, _ = utils.exec_ssh_command_blocking(ssh_client, ssh_cmd)
            if (exit_status != 0):
                break
            time.sleep(0.3)
        else:
            print(f'revert {fileName}/master failed')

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
F190_DATA = '30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 '\
            '38'

F190_DATA_LIST = [0x30, 0x30, 0x31, 0x31, 0x32, 0x32, 0x33, 0x33, 0x34, 0x34, 0x35, 0x35, 0x36, 0x36, 0x37, 0x37,\
            0x38]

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

def cause_fail_event(f_net_config, f_event_short_name):
    '''
    Cause fail event for the ITC with the event short name f_event_short_name.
    '''
    instance_specifier = DiagnosticEventDatabase.get_diagnostic_event(f_event_short_name).get_instance_specifier()
    # Call MonitorAction(fail)
    if not DiaTestAppManager(f_net_config).monitor_request_cause_fail_event(f_instance_specifier = instance_specifier):
        print(f'ERROR: monitor_request_cause_fail_event for instance_specifier \'{instance_specifier}\' failed')
        return False

    return True

def cause_passed_event(f_net_config, f_event_short_name):
    '''
    Cause passed event for the ITC with the event short name f_event_short_name.
    '''
    instance_specifier = DiagnosticEventDatabase.get_diagnostic_event(f_event_short_name).get_instance_specifier()
    if not DiaTestAppManager(f_net_config).monitor_request_cause_normal_event(f_instance_specifier = instance_specifier):
        print(f'ERROR: monitor_request_cause_fail_event for instance_specifier \'{instance_specifier}\' failed')
        return False

    return True

def generateFakeErrorEntryAndPersistData(f_dc, f_ssh_client, f_event_short_name, f_net_config):
    """
    Generates a fake error entry with the given event short name.

    Hint:
    Currently there is a bug in the production code that data is not written
    after the first BB service. Therefore it has to be called a second time.
    This should be removed as soon as the problem is fixed.
    """
    dummy = ScopeTrace('generateFakeErrorEntry')
    (dummy)

    uds_if = UdsIf(f_dc)

    # GenerateFakeErrorEntry for DTC which is connected to snapshot data
    if False == cause_fail_event(f_net_config, f_event_short_name):
        return False

    # wait for 1 second
    if False == uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1):
        return False

    # initiate persisting the event memory
    return persist_error_memory(f_dc, f_ssh_client)


def persist_error_memory(f_dc, f_ssh_client):
    return utils.restartDaemon(f_ssh_client, f_dc)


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
        self.dict_of_bits = {   'testFailed'                        : 0x01,
                                'testFailedThisOperationCycle'      : 0x02,
                                'pendingDTC'                        : 0x04,
                                'confirmedDTC'                      : 0x08,
                                'testNotCompletedSinceLastClear'    : 0x10,
                                'testFailedSinceLastClear'          : 0x20,
                                'testNotCompletedThisOperationCycle': 0x40,
                                'warningIndicatorRequested'         : 0x80 }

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

class DiagnosticEvent:
    '''
    Class for storing diagnostic event.
    '''
    def __init__(self, f_event_short_name, f_itc, f_instance_specifier, f_dtc, f_dtc_short_name, f_tripCounterThreshold, f_agingAndDisplacement, f_recordNumber, f_location):
        '''
        Constructor.
        '''
        self.event_short_name = f_event_short_name
        self.itc = f_itc
        self.instance_specifier = f_instance_specifier
        self.dtc = f_dtc
        self.dtc_short_name = f_dtc_short_name
        self.tripCounterThreshold = f_tripCounterThreshold
        self.agingAndDisplacement = f_agingAndDisplacement
        self.recordNumber = f_recordNumber
        self.location = f_location

    def get_event_short_name(self):
        '''
        Returns self.event_short_name .
        '''
        return self.event_short_name

    def get_itc(self):
        '''
        Returns ITC of  event.
        '''
        return self.itc

    def get_instance_specifier(self):
        '''
        Returns self.instance_specifier.
        '''
        return self.instance_specifier

    def get_dtc(self):
        '''
        Returns self.dtc.
        '''
        return self.dtc

    def get_dtc_short_name(self):
        '''
        Returns self.dtc_short_name.
        '''
        return self.dtc_short_name

    def get_tripCounterThreshold(self):
        '''
        Returns self.tripCounterThreshold.
        '''
        return self.tripCounterThreshold

    def get_agingAndDisplacement(self):
        '''
        Returns self.agingAndDisplacement.
        '''
        return self.agingAndDisplacement

    def get_record_number(self):
        '''
        Returns self.recordNumber.
        '''
        return self.recordNumber

    def get_location(self):
        '''
        Returns self.location.
        '''
        return self.location

    def set_record_number(self, f_record_number):
        '''
        Returns self.location.
        '''
        self.recordNumber = f_record_number

class DiagnosticEventDatabase():
    '''
    Class for storing diagnostic event database.
    '''
    _diagnostic_event_database = {}

    @classmethod
    def get_diagnostic_event(cls, f_event_short_name):
        '''
        Returns DiagnosticEvent object in case event_short_name exists or throws illegal argument exception
        '''
        try:
            return cls._diagnostic_event_database[f_event_short_name]
        except:
            raise Exception(f'ERROR: ITC{f_event_short_name} not found in diagnostic event database')

    @classmethod
    def init_diagnostic_event_database(cls):
        cls._diagnostic_event_database = cls.create_diagnostic_event_database_from_config()

    #
    # Following is the parsing code to get the diagnostic event database from json files.
    #
    '''
    The following methods are for extracting diagnostic event information from related json files

    'itc' is the hash from the name of the DTC. It is taken from  'aradiagd__prp_class1_SWCL_flatcfg.json/dia_vrteplugin_rbdiag_eventmanagement/diagnosticEvents'
    'instance_specifier' can be found in 'aradiagd__prp_class1_SWCL_flatcfg.json', field 'diagnosticEvents/rbdiagInstanceSpecifier' for the monitors of the DTCs.
    'dtc' can be found as field 'dtc' in 'aradiagd__prp_class1_SWCL_flatcfg.json'. Here the string for usage in the UDS messages will be defined.
    'tripCounterThreshold' can be found as field 'tripCounterThreshold' in 'aradiagd__prp_class1_SWCL_flatcfg.json'. Currently this info is not used in the tests.
    'agingAndDisplacement' is related to the setting 'statusBitHandlingTestFailedSinceLastClear == StatusBitAgingAndDisplacement' and can be found in 'aradiagd__prp_class1_SWCL_flatcfg.json' Currently this info is not used in the tests.
    'recordNumber' results from code. Currently the records are ordered by event memory and dtc short name alphabetically in ConfigParserVrteFlatCfg::createCoreDemMemories()
    'location' for the DTCs can be found in 'aradiagd__prp_class1_SWCL_flatcfg.json' in field 'fileName' and signifies the memory storage location.
    '''
    @classmethod
    def create_diagnostic_event_database_from_config(cls):
        '''
        Return diagnostic event database from config file.
        '''
        flat_config_path = str(pathlib.Path(__file__).parent/"aradiagd__prp_class1_SWCL_flatcfg.json")

        with open (flat_config_path,'r') as flat_config_json:
            flat_config_json = json.load(flat_config_json)

            event_itc_mappings = cls.get_event_itc_mappings(flat_config_json)
            event_records = cls.get_event_records(flat_config_json)
            return cls.create_diagnostic_event_database(event_itc_mappings, event_records)

    @classmethod
    def get_event_itc_mappings(cls, f_flat_config_json_object):
        '''
        Return a dictionary of diagnostic events and their corresponding itc and instance specifier.

        :param f_flat_config_json_object: flat config json object.
        :return: Return a dictionary of dictionary {eventName, {itc, instanceSpecifier}}.
        '''
        events = f_flat_config_json_object['dia_vrteplugin_rbdiag_eventmanagement'][0]['diagnosticEvents']
        event_itc_mappings = {}
        for event in events:
            event_itc_mappings[event["eventName"]] = {}
            event_itc_mappings[event["eventName"]]["itc"] = event["itc"]
            event_itc_mappings[event["eventName"]]["instanceSpecifier"] = event["rbdiagInstanceSpecifier"]

        return event_itc_mappings

    @classmethod
    def get_event_records(cls, f_flat_config_json):
        '''
        Return list of diagnostic event records from flat config json file.

        :param f_flat_config_json_object: flat config json object.
        :return: Return list of diagnostic event records.
        '''
        memories = f_flat_config_json['dia_vrte_rbdm_flatcfg'][0]['dem'][0]['eventMemoryConfigurationData'][0]['memories']

        event_records = []
        for memory in memories:
            if "eventRecords" in memory:
                for eventRecord in memory["eventRecords"]:
                    event_record = {}
                    event_record['itc'] = eventRecord["itc"]
                    event_record['dtc'] = cls.extract_dtc(eventRecord["dtc"])
                    event_record['dtc_short_name'] = eventRecord["dtcName"]
                    event_record['tripCounterThreshold'] = eventRecord["tripCounterThreshold"]
                    event_record['agingAndDisplacement'] = cls.extract_agingAndDisplacement(eventRecord["statusBitHandlingTestFailedSinceLastClear"])
                    event_record['recordNumber'] = 0 # The recordNumber is initialized to 0 and will be updated later.
                    event_record['location'] = memory["fileName"][1:] # remove leading "/" to get the file name
                    event_records.append(event_record)
        return event_records

    @classmethod
    def create_diagnostic_event_database(cls, f_event_itc_mappings, f_event_records):
        '''
        Create "raw" diagnostic event database, using itc to search.
        '''
        diagnostic_event_database = {}
        for event_short_name, event_info in f_event_itc_mappings.items():
            for record in f_event_records:
                if event_info['itc'] == record['itc']:
                    diagnostic_event_database[event_short_name] = DiagnosticEvent(event_short_name, record['itc'], event_info['instanceSpecifier'], record['dtc'], record['dtc_short_name'], record['tripCounterThreshold'], record['agingAndDisplacement'], record['recordNumber'], record['location'] )
                    break;

        return cls.update_record_number(diagnostic_event_database)

    @classmethod
    def update_record_number(cls, f_diagnostic_event_database):
        '''
        Update record number
        '''
        # Sort the event name according memory location first, then dtc short name alphabetically.
        sorted_event_name_list = sorted(f_diagnostic_event_database, key=lambda k: (f_diagnostic_event_database[k].get_location(), f_diagnostic_event_database[k].get_dtc_short_name()))

        counter = 0
        prev_location = ""
        for event_name in sorted_event_name_list:
            current_location = f_diagnostic_event_database[event_name].get_location()
            if prev_location and  current_location != prev_location :
                counter = 0 # New memory location, need to reset counter
            f_diagnostic_event_database[event_name].set_record_number(counter + 1)
            counter += 1
            prev_location = current_location

        return f_diagnostic_event_database

    @classmethod
    def extract_dtc(cls, f_dtc_from_json):
        '''
        "dtc" : 1193046 -> 12 34 56
        '''
        dtc_hex = str(hex(f_dtc_from_json))[2:]
        return (' '.join(dtc_hex[i:i+2] for i in range(0, len(dtc_hex), 2)) ).upper()

    @classmethod
    def extract_agingAndDisplacement(cls, f_statusBitHandlingTestFailedSinceLastClear):
        return 1 if f_statusBitHandlingTestFailedSinceLastClear == "StatusBitAgingAndDisplacement" else 0
