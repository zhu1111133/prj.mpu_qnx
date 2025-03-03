# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

import pathlib
import time
from lib.uds_if.dia_svc_baseclass import uds_svc_base
import lib.uds_if.uds_if as high_level_if
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import lib.dia_fnv1a_hash as dia_fnv1a_hash
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

class SVC_85_ControlDTCSetting(uds_svc_base):
    """
    Class for accessing Service 0x85 - ControlDTCSetting
    """

    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    # ControlDTCSetting, Service 0x85
    def send_0x85_ControlDTCSetting(self, f_Data, logEnabled=1, f_ExpectedResponseString='C5>', f_ecu_logical_address=None ) :
       return self.transmitMessage('85 %s'%f_Data, f_ExpectedResponseString=f_ExpectedResponseString, f_LogString='CDTCS', f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok

    # f_SubFunction '01' = on, '02' = off
    def VRTE_ControlDTCSetting(self, f_SubFunction='01', f_DTC='', f_ExpectedResponseString='C5>', f_ecu_logical_address=None) :
       l_Data = '%s %s'%(f_SubFunction,f_DTC)
       return self.send_0x85_ControlDTCSetting( l_Data, f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address)

    ########################################################################################################################
    ## Test for ControlDTCSetting
    #
    # 1) Set DiagnosticSession to default
    # 2) ClearDTC (FF FF FF)
    # 3) ReadDTC (expect empty result)
    # 4) optional: enable SecurityAccess
    # 5) ControlDTCSettings
    # 6) GenerateFakeErrorEntry
    # 7) ReadDTC (expect result depending from settings)
    #
    # @param f_ControlDTCSettingOn:            Set to True to use subfunction 0x01,
    #                                          set to False to use subfunction 0x02
    # @param f_ExpectErrorMemoryEntry:         Set to True to expect an entry in error memory after generating a fake entry
    #                                          set to False if no error memory entry is expected
    # @param f_ExpectControlDTCSettingSuccess: Set to True to expect a positive result from ControlDTCSetting,
    #                                          set to False to expect a negative result from ControlDTCSetting
    # @param f_Session:                        Set the session as hex value in which the ControlDTCSetting message shall be sent (0x01=default, 0x02=programming, 0x03=extended)
    # @param f_EnableSecurityAccess:           Set to True if SecurityAccess shall be activated before sending ControlDTCSetting (if True the parameter f_Session will not be used because
    #                                          in this case always extended session will be used
    #
    # @return True on success, otherwise False
    def VRTE_CheckControlDTCSetting(self, f_netConfig, f_DTC='FF FF FF', f_ControlDTCSettingOn=True, f_ExpectErrorMemoryEntry=True, f_ExpectControlDTCSettingSuccess=True, f_Session=0x03, f_EnableSecurityAccess=False) :
        # create HighLevelIF for DM access via doip
        doip = high_level_if.UdsIf(self.get_dc())

        # Default Session
        doip.SVC_10_DiagnosticSessionControl.VRTE_DiagnosticSession(session=0x01)
        # ClearDTC
        doip.SVC_14_ClearDTC.send_0x14_ClearDiagnosticInformation('FF FF FF',f_ExpectedResponseString='54')

        # Enable the test case once the business feature 19 03 delivered
        # # ReadDTC
        # send_0x19_ReadDTCInformation(dc,'03',f_ExpectedResponseString='59 03')

        # ReadDTC
        doip.SVC_19_ReadDTC.send_0x19_ReadDTCInformation('02 FF',
            f_ExpectedResponseString=[
                'regex(59 02 7F.*)',
                'regex(.*11 22 33 50.*)',
                'regex(.*12 34 56 50.*)',
                'regex(.*AB CD EF 50.*)',
            ]
        )

        if(f_EnableSecurityAccess==True) :
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(f_netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json"))
            doip.SVC_10_DiagnosticSessionControl.VRTE_DiagnosticSession(session=0x03)
            key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
            doip.SVC_27_SecurityAccess.VRTE_UnlockSecurityLevel(secLevel=0x01, keyValue=key)
        else :
            # Set Session
            doip.SVC_10_DiagnosticSessionControl.VRTE_DiagnosticSession(session=f_Session)

        # ControlDTCSetting
        if(f_ControlDTCSettingOn == True) :
            l_ControlDTCSettingReturn = self.VRTE_ControlDTCSetting('01', f_DTC)
        else :
            l_ControlDTCSettingReturn = self.VRTE_ControlDTCSetting('02', f_DTC)

        if(f_ExpectControlDTCSettingSuccess == False) :
           if(l_ControlDTCSettingReturn == False) :
              return True
           else :
              return False

        if((f_ExpectControlDTCSettingSuccess == True) and (l_ControlDTCSettingReturn == False)) :
           return False
        if((f_ExpectControlDTCSettingSuccess == False) and (l_ControlDTCSettingReturn == True)) :
           return False

        # Wait for all DTCs to be enabled or disabled.
        # Call VRTE_ControlDTCSetting is fire and forget. It is not assured that after the call all DTCs are yet enabled or disabled.
        time.sleep(1)

        # GenerateFakeErrorEntry for DTC_0x112233_Event
        DiaTestAppManager(f_netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456") # former DTC 112233


        # Enable the test case once the business feature 19 03 delivered
        # # ReadDTC afterwards
        # if(f_ExpectErrorMemoryEntry == True) :
           # return send_0x19_ReadDTCInformation(dc,'03',f_ExpectedResponseString='59 03 12 34 56 01')
        # else :
           # return send_0x19_ReadDTCInformation(dc,'03',f_ExpectedResponseString='59 03')

        # ReadDTC 19 02 afterwards
        if(f_ExpectErrorMemoryEntry == True) :
           return doip.SVC_19_ReadDTC.send_0x19_ReadDTCInformation('02 01',f_ExpectedResponseString='59 02 7F 12 34 56 27')
        else :
           return doip.SVC_19_ReadDTC.send_0x19_ReadDTCInformation('02 01',f_ExpectedResponseString='59 02 7F')