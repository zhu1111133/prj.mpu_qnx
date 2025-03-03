# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

""" binary test setup """

import ast
import configparser
import logging
import os
import sys
import shutil
from pathlib import Path
from typing import List, Optional
from copy import deepcopy
import json
import xmltodict

from pytatoo import FsLocal, SetupBinaryTest, TargetImageBuilder
sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
from conan_requirements import *

LOGGER: logging.Logger = logging.getLogger(__name__)

#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    com_communication_manager_requirement,
    core_types_requirement,
    exm_executionclient_lib_requirement,
    flatcfg_lib_requirement,
    log_framework_if_requirement,
    per_lib_requirement
]


class DiaSetupBinaryTests(SetupBinaryTest):
    """ Setup binary tests implementation. """

    _emulated_target: bool = True
    _ara_version: str = ''
    _conanbuildinfo: Optional[configparser.ConfigParser] = None
    _test_image_config_dir: Path = Path()

    def _find_in_arxml(self, f_source, f_key, f_value):
        """
        Search recursively for a key-value pair in a dictionary or list.

        Parameters:
            f_source: The dictionary or list to search in.
            f_key:    The key to search for.
            f_value:  The value to search for.

        Return:
            dict or None: The first dictionary that contains the specified key-value pair or None if not found.
        """
        if isinstance(f_source, dict):
            for key, value in f_source.items():
                if key == f_key and value == f_value:
                    return f_source
                else:
                    result = self._find_in_arxml(value, f_key, f_value)
                    if result is not None:
                        return result
        elif isinstance(f_source, list):
            for item in f_source:
                result = self._find_in_arxml(item, f_key, f_value)
                if result is not None:
                    return result
        return None

    def _create_special_MaxNumOfBusyResp_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special MaxNumOfBusyResp configurations')

        ### Custom configuration for MaxNumOfBusyRespFinite
        config_path = dm_flatcfg_gen_dir/'MaxNumOfBusyRespFinite'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'P-2-STAR-SERVER-MAX' to 1.0
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()
        config = xmltodict.parse(arxmlconfig)

        ## DefaultSession
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'Default')
        if foundDict is not None:
            foundDict['P-2-STAR-SERVER-MAX'] = '1.0'
        ## ExtendedSession
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'Extended')
        if foundDict is not None:
            foundDict['P-2-STAR-SERVER-MAX'] = '1.0'

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

        ### Custom configuration for MaxNumOfBusyRespInfinite
        config_path = dm_flatcfg_gen_dir/'MaxNumOfBusyRespInfinite'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        ## Replace value of attribute 'MAX-NUMBER-OF-REQUEST-CORRECTLY-RECEIVED-RESPONSE-PENDING' to 255
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DiaContributionSet')
        if foundDict is not None:
            foundDict['COMMON-PROPERTIES']['DIAGNOSTIC-COMMON-PROPS-VARIANTS']['DIAGNOSTIC-COMMON-PROPS-CONDITIONAL']['MAX-NUMBER-OF-REQUEST-CORRECTLY-RECEIVED-RESPONSE-PENDING'] = '255'

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_SecurityAccessDelayTimeOnBoot_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special SecurityAccessDelayTimeOnBoot configuration')

        ### Custom configuration for SecurityAccessDelayTimeOnBoot
        config_path = dm_flatcfg_gen_dir/'SecurityAccessDelayTimeOnBoot'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'SECURITY-DELAY-TIME-ON-BOOT' to 12.0
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()
        config = xmltodict.parse(arxmlconfig)

        ## SECA_LEV_3_SecurityAccess
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'SECA_LEV_3_SecurityAccess')
        if foundDict is not None:
            foundDict['SECURITY-DELAY-TIME-ON-BOOT'] = '12.0'
        ## SECA_LEV_4_SecurityAccess
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'SECA_LEV_4_SecurityAccess')
        if foundDict is not None:
            foundDict['SECURITY-DELAY-TIME-ON-BOOT'] = '12.0'

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_ResponseOnEvent_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special ResponseOnEvent configuration')

        config_path = dm_flatcfg_gen_dir/'RoePowerWindowTimeConfigured'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'eventWindowTime' to PowerWindowTime
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)

        ## ResponseOnEvent_test
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'ResponseOnEvent_test')
        if foundDict is not None:
            foundDict['EVENT-WINDOWS']['DIAGNOSTIC-EVENT-WINDOW']['EVENT-WINDOW-TIME'] = 'POWER-WINDOW-TIME'

        ## ResponseOnEvent_test_start
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'ResponseOnEvent_test_start')
        if foundDict is not None:
            foundDict['EVENT-WINDOWS']['DIAGNOSTIC-EVENT-WINDOW']['EVENT-WINDOW-TIME'] = 'POWER-WINDOW-TIME'

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_ServiceValidationEnabled_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special ServiceValidationEnabled configuration')

        config_path = dm_flatcfg_gen_dir/'ServiceValidationEnabled'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Add Validation configurations to the swcluster
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'prp_class1_SWCL')
        if foundDict is not None:
            validationConfiguration = xmltodict.parse("""
                <VALIDATION-CONFIGURATION>
                    <MANUFACTURER-VALIDATION-ORDER-REFS>
                        <MANUFACTURER-VALIDATION-ORDER-REF DEST="DIAGNOSTIC-SERVICE-VALIDATION-MAPPING">/Diagnostics/Common/mapping/DiagnosticServiceValidationMapping_Manufacturer</MANUFACTURER-VALIDATION-ORDER-REF>
                    </MANUFACTURER-VALIDATION-ORDER-REFS>
                    <SUPPLIER-VALIDATION-ORDER-REFS>
                        <SUPPLIER-VALIDATION-ORDER-REF DEST="DIAGNOSTIC-SERVICE-VALIDATION-MAPPING">/Diagnostics/Common/mapping/DiagnosticServiceValidationMapping_Supplier</SUPPLIER-VALIDATION-ORDER-REF>
                    </SUPPLIER-VALIDATION-ORDER-REFS>
                </VALIDATION-CONFIGURATION>
                """)
            foundDict['DIAGNOSTIC-PROPS'].update(validationConfiguration)

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_ResponseOnSecondDeclinedRequest_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special ResponseOnSecondDeclinedRequest configuration')

        config_path = dm_flatcfg_gen_dir/'ResponseOnSecondDeclineRequest'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'RESPONSE-ON-SECOND-DECLINED-REQUEST' to false
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DiaContributionSet')
        if foundDict is not None:
            foundDict['COMMON-PROPERTIES']['DIAGNOSTIC-COMMON-PROPS-VARIANTS']['DIAGNOSTIC-COMMON-PROPS-CONDITIONAL']['RESPONSE-ON-SECOND-DECLINED-REQUEST'] = 'false'

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_OccurrenceCounterProcessing_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special OccurrenceCounterProcessing configuration')

        config_path = dm_flatcfg_gen_dir/'OccurrenceCounterProcessing'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'OCCURRENCE-COUNTER-PROCESSING' to CONFIRMED-DTC-BIT
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'OCCURRENCE-COUNTER-PROCESSING', 'TEST-FAILED-BIT')
        if foundDict is not None:
            foundDict['OCCURRENCE-COUNTER-PROCESSING'] = 'CONFIRMED-DTC-BIT'

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_ConfigurationUpdate_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special ConfigurationUpdate configuration')

        config_path = dm_flatcfg_gen_dir/'ConfigurationUpdate'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DataIdentifiers')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <DIAGNOSTIC-DATA-IDENTIFIER>
                  <SHORT-NAME>Config_Update_DataIdentifier</SHORT-NAME>
                  <ID>61827</ID>
                  <DATA-ELEMENTS>
                    <DIAGNOSTIC-PARAMETER>
                      <BIT-OFFSET>0</BIT-OFFSET>
                      <DATA-ELEMENTS>
                        <DIAGNOSTIC-DATA-ELEMENT>
                          <SHORT-NAME>DID_F183_PARAM_0_DDE_0</SHORT-NAME>
                          <ARRAY-SIZE-SEMANTICS>FIXED-SIZE</ARRAY-SIZE-SEMANTICS>
                          <MAX-NUMBER-OF-ELEMENTS>8</MAX-NUMBER-OF-ELEMENTS>
                          <SW-DATA-DEF-PROPS>
                            <SW-DATA-DEF-PROPS-VARIANTS>
                              <SW-DATA-DEF-PROPS-CONDITIONAL>
                                <BASE-TYPE-REF DEST="SW-BASE-TYPE">/Diagnostics/Common/BaseTypes/uint8_opaq</BASE-TYPE-REF>
                              </SW-DATA-DEF-PROPS-CONDITIONAL>
                            </SW-DATA-DEF-PROPS-VARIANTS>
                          </SW-DATA-DEF-PROPS>
                        </DIAGNOSTIC-DATA-ELEMENT>
                      </DATA-ELEMENTS>
                    </DIAGNOSTIC-PARAMETER>
                  </DATA-ELEMENTS>
                  <DID-SIZE>8</DID-SIZE>
                </DIAGNOSTIC-DATA-IDENTIFIER>
                """)
            foundDict['ELEMENTS'].setdefault('DIAGNOSTIC-DATA-IDENTIFIER', []).append(new_data['DIAGNOSTIC-DATA-IDENTIFIER'])

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'ServiceInstances')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <DIAGNOSTIC-READ-DATA-BY-IDENTIFIER>
                  <SHORT-NAME>RDBI_F183_Config_Update_DataIdentifier</SHORT-NAME>
                  <ACCESS-PERMISSION-REF DEST="DIAGNOSTIC-ACCESS-PERMISSION">/Diagnostics/Dcm/AP_All</ACCESS-PERMISSION-REF>
                  <DATA-IDENTIFIER-REF DEST="DIAGNOSTIC-DATA-IDENTIFIER">/Diagnostics/Common/DataIdentifiers/Config_Update_DataIdentifier</DATA-IDENTIFIER-REF>
                  <READ-CLASS-REF DEST="DIAGNOSTIC-READ-DATA-BY-IDENTIFIER-CLASS">/Diagnostics/Dcm/ServiceClasses/ReadDataByIdentifierClass</READ-CLASS-REF>
                </DIAGNOSTIC-READ-DATA-BY-IDENTIFIER>
                """)
            foundDict['ELEMENTS'].setdefault('DIAGNOSTIC-READ-DATA-BY-IDENTIFIER', []).append(new_data['DIAGNOSTIC-READ-DATA-BY-IDENTIFIER'])

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'MyEcuInstance_ServiceTable')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <SERVICE-INSTANCE-REF DEST="DIAGNOSTIC-READ-DATA-BY-IDENTIFIER">/Diagnostics/Common/ServiceInstances/RDBI_F183_Config_Update_DataIdentifier</SERVICE-INSTANCE-REF>
                """)
            foundDict['SERVICE-INSTANCE-REFS'].setdefault('SERVICE-INSTANCE-REF', []).append(new_data['SERVICE-INSTANCE-REF'])

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DiaContributionSet')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL>
                  <DIAGNOSTIC-COMMON-ELEMENT-REF DEST="DIAGNOSTIC-DATA-IDENTIFIER">/Diagnostics/Common/DataIdentifiers/Config_Update_DataIdentifier</DIAGNOSTIC-COMMON-ELEMENT-REF>
                </DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL>
                """)
            foundDict['ELEMENTS'].setdefault('DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL', []).append(new_data['DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL'])

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DiaContributionSet')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL>
                  <DIAGNOSTIC-COMMON-ELEMENT-REF DEST="DIAGNOSTIC-READ-DATA-BY-IDENTIFIER">/Diagnostics/Common/ServiceInstances/RDBI_F183_Config_Update_DataIdentifier</DIAGNOSTIC-COMMON-ELEMENT-REF>
                </DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL>
                """)
            foundDict['ELEMENTS'].setdefault('DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL', []).append(new_data['DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL'])

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'mapping')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <DIAGNOSTIC-DATA-PORT-MAPPING>
                  <SHORT-NAME>DiagnosticDataPortMapping_Config_Update_DataIdentifier</SHORT-NAME>
                  <DIAGNOSTIC-DATA-IDENTIFIER-REF DEST="DIAGNOSTIC-DATA-IDENTIFIER">/Diagnostics/Common/DataIdentifiers/Config_Update_DataIdentifier</DIAGNOSTIC-DATA-IDENTIFIER-REF>
                  <P-PORT-PROTOTYPE-IN-EXECUTABLE-IREF>
                    <CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF DEST="ROOT-SW-COMPONENT-PROTOTYPE">/RB/VRTE/Executables/RbdiagUdsservicesTestApp/RootSwComponentPrototype_0</CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF>
                    <CONTEXT-COMPONENT-PROTOTYPE-REF DEST="SW-COMPONENT-PROTOTYPE">/RB/VRTE/Executables/RbdiagUdsservicesTestApp_Composition/SwComponentPrototype_DIA</CONTEXT-COMPONENT-PROTOTYPE-REF>
                    <TARGET-P-PORT-PROTOTYPE-REF DEST="P-PORT-PROTOTYPE">/RB/VRTE/Diagnostics/RbdiagUdsservicesTestApp/RbdiagUdsservicesTestApp/PPortPrototype_Config_Update_DataIdentifier</TARGET-P-PORT-PROTOTYPE-REF>
                  </P-PORT-PROTOTYPE-IN-EXECUTABLE-IREF>
                  <PROCESS-REF DEST="PROCESS-DESIGN">/RB/VRTE/ProcessDesign/RbdiagUdsservicesTestApp_PD</PROCESS-REF>
                </DIAGNOSTIC-DATA-PORT-MAPPING>
                """)
            foundDict['ELEMENTS'].setdefault('DIAGNOSTIC-DATA-PORT-MAPPING', []).append(new_data['DIAGNOSTIC-DATA-PORT-MAPPING'])

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

        # update RbdiagUdsservicesTestApp.arxml
        with open (config_path/self._ara_version/'RbdiagUdsservicesTestApp.arxml', 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'RbdiagUdsservicesTestApp')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <P-PORT-PROTOTYPE>
                  <SHORT-NAME>PPortPrototype_Config_Update_DataIdentifier</SHORT-NAME>
                  <PROVIDED-INTERFACE-TREF DEST="DIAGNOSTIC-DATA-IDENTIFIER-GENERIC-INTERFACE">/RB/VRTE/Diagnostics/RbdiagUdsservicesTestApp/DiagnosticDataIdentifierGenericInterface</PROVIDED-INTERFACE-TREF>
                </P-PORT-PROTOTYPE>
                """)
            foundDict['ELEMENTS']['ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE']['PORTS'].setdefault('P-PORT-PROTOTYPE', []).append(new_data['P-PORT-PROTOTYPE'])

        with open (config_path/self._ara_version/'RbdiagUdsservicesTestApp.arxml', 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_VinFromDidDisabled_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special VinFromDidDisabled configuration')

        config_path = dm_flatcfg_gen_dir/'VinFromDidDisabled'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'REPRESENTS-VIN' to false
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'VINDataIdentifier')
        if foundDict is not None:
            foundDict['REPRESENTS-VIN'] = 'false'

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_ParallelConversations_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special ParallelConversations configuration')

        config_path = dm_flatcfg_gen_dir/'ParallelConversations'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'maxConversations' to 2
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        updateSuccessfully = False
        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DiaContributionSet')
        if foundDict is not None:
            for sd in foundDict['ADMIN-DATA']['SDGS']['SDG']['SDG']['SD']:
                if sd['@GID'] == 'maxConversations':
                    sd['#text'] = '2'
                    updateSuccessfully = True
                    break

        if not updateSuccessfully:
            raise RuntimeError('Failed to update maxConversations attribute.')

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_ControlDTCSecaLev1_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special ControlDTCSecaLev1 configuration')

        config_path = dm_flatcfg_gen_dir/'ControlDTCSecaLev1'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'securityAccessPermissionLevel' to DIA_SECURITY_LEVEL_SECA_LEV_1
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DiaContributionSet')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL>
                  <DIAGNOSTIC-COMMON-ELEMENT-REF DEST="DIAGNOSTIC-ACCESS-PERMISSION">/Diagnostics/Dcm/AP_Comb_0000</DIAGNOSTIC-COMMON-ELEMENT-REF>
                  </DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL>
                """)
            foundDict['ELEMENTS'].setdefault('DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL', []).append(new_data['DIAGNOSTIC-COMMON-ELEMENT-REF-CONDITIONAL'])

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'Dcm')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <DIAGNOSTIC-ACCESS-PERMISSION>
                  <SHORT-NAME>AP_Comb_0000</SHORT-NAME>
                    <DIAGNOSTIC-SESSION-REFS>
                      <DIAGNOSTIC-SESSION-REF DEST="DIAGNOSTIC-SESSION">/Diagnostics/Dcm/DiagnosticSessions/Extended</DIAGNOSTIC-SESSION-REF>
                      <DIAGNOSTIC-SESSION-REF DEST="DIAGNOSTIC-SESSION">/Diagnostics/Dcm/DiagnosticSessions/Programming</DIAGNOSTIC-SESSION-REF>
                  </DIAGNOSTIC-SESSION-REFS>
                  <SECURITY-LEVEL-REFS>
                    <SECURITY-LEVEL-REF DEST="DIAGNOSTIC-SECURITY-LEVEL">/Diagnostics/Dcm/SecurityLevels/SECA_LEV_1</SECURITY-LEVEL-REF>
                  </SECURITY-LEVEL-REFS>
                </DIAGNOSTIC-ACCESS-PERMISSION>
                """)
            foundDict['ELEMENTS'].setdefault('DIAGNOSTIC-ACCESS-PERMISSION', []).append(new_data['DIAGNOSTIC-ACCESS-PERMISSION'])

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'ControlDTCSettingService')
        if foundDict is not None:
            new_data = xmltodict.parse("""
                <ACCESS-PERMISSION-REF DEST="DIAGNOSTIC-ACCESS-PERMISSION">/Diagnostics/Dcm/AP_Comb_0000</ACCESS-PERMISSION-REF>
                """)
            foundDict.update(new_data)

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_OemSpecificResponseBytes_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special OemSpecificResponseBytes configuration')

        config_path = dm_flatcfg_gen_dir/'OemSpecificResponseBytes'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'oemSpecificRoutingActivationResponseBytesUsed' to true
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        updateSuccessfully = False
        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DoIpInstantiation_0')
        if foundDict is not None:
            for sd in foundDict['ADMIN-DATA']['SDGS']['SDG']['SDG']['SD']:
                if sd['@GID'] == 'oemSpecificRoutingActivationResponseBytesUsed':
                    sd['#text'] = 'true'
                    updateSuccessfully = True
                    break

        if not updateSuccessfully:
            raise RuntimeError('Failed to update oemSpecificRoutingActivationResponseBytesUsed attribute.')

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_EmptyGid_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special EmptyGid configuration')

        config_path = dm_flatcfg_gen_dir/'EmptyGid'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Remove item 'GID'
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DoIpInstantiation_0')
        if foundDict is not None:
            if 'GID' in foundDict:
                del foundDict['GID']
        else:
            raise RuntimeError('Failed to find DoIpInstantiation_0 in arxml file.')

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_EmptyEid_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special EmptyEid configuration')

        config_path = dm_flatcfg_gen_dir/'EmptyEid'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Remove item 'EID'
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DoIpInstantiation_0')
        if foundDict is not None:
            if 'EID' in foundDict:
                del foundDict['EID']
        else:
            raise RuntimeError('Failed to find DoIpInstantiation_0 in arxml file.')

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_VinFromDidDisabledAndStaticVinDisabled_dm_flatcfg(self, dm_flatcfg_gen_dir, dext_arxml_file_name, sw_cluster_arxml_file_name):
        LOGGER.info('Creating special VinFromDidDisabledAndStaticVinDisabled configuration')

        config_path = dm_flatcfg_gen_dir/'VinFromDidDisabledAndStaticVinDisabled'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Update item 'represents-vin' from DEXT arxml to 'false'
        with open (config_path/self._ara_version/dext_arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'VINDataIdentifier')
        if foundDict is not None:
            foundDict['REPRESENTS-VIN'] = 'false'

        with open (config_path/self._ara_version/dext_arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

        # Remove item 'vin' from SWCL arxml
        with open (config_path/self._ara_version/sw_cluster_arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        config = xmltodict.parse(arxmlconfig)
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DoIpInstantiation_0')
        if foundDict is not None:
            sdList = foundDict['ADMIN-DATA']['SDGS']['SDG']['SDG']['SD']
            for sd in sdList:
                if sd['@GID'] == 'vin':
                    deleteIndex = sdList.index(sd)
                    del sdList[deleteIndex]
                    break
        else:
            raise RuntimeError('Failed to find DoIpInstantiation_0 in arxml file.')

        with open (config_path/self._ara_version/sw_cluster_arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_TcpMaxMessageSize_dm_flatcfg(self, dm_flatcfg_gen_dir, arxml_file_name):
        LOGGER.info('Creating special TcpMaxMessageSize configuration')

        config_path = dm_flatcfg_gen_dir/'TcpMaxMessageSize'
        FsLocal.create_directory(config_path)
        FsLocal.copy(self._test_image_config_dir/'arxml'/self._ara_version, config_path)

        # Replace value of attribute 'MAX-REQUEST-BYTES' to 65528 bytes so that in the end 'TcpMaxMessageSize' is set to 64k
        with open (config_path/self._ara_version/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()

        updateSuccessfully = False
        config = xmltodict.parse(arxmlconfig)

        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DoIpInstantiation_0')
        if foundDict is not None:
            if 'MAX-REQUEST-BYTES' in foundDict:
                foundDict['MAX-REQUEST-BYTES'] = '65528'
                updateSuccessfully = True

        if not updateSuccessfully:
            raise RuntimeError('Failed to update MAX-REQUEST-BYTES attribute.')

        with open (config_path/self._ara_version/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_OS_target_config_variants(self, target_config_dir, arxml_file_name):
        LOGGER.info('Creating OS/target configuration variants')

        # Replace value of attribute ethernetName to eth0 for Linux and to ravb0 for rcarh3 HW on QNX
        with open (target_config_dir/arxml_file_name, 'r') as handle:
            arxmlconfig = handle.read()
        handle.close()

        config = xmltodict.parse(arxmlconfig)

        updateSuccessfully = False
        foundDict = self._find_in_arxml(config, 'SHORT-NAME', 'DoIpInstantiation_0')
        if foundDict is not None:
            for sd in foundDict['ADMIN-DATA']['SDGS']['SDG']['SDG']['SD']:
                if sd['@GID'] == 'ethernetName':
                    if self.variant_data.target_info.operating_system.name == 'Linux':
                        sd['#text'] = 'eth0'
                    elif 'rcarh3' in self.variant_data.variant:
                        sd['#text'] = 'ravb0'
                    updateSuccessfully = True
                    break

        if not updateSuccessfully:
            raise RuntimeError('Failed to update ethernetName attribute.')

        with open (target_config_dir/arxml_file_name, 'w') as handle:
            handle.write(xmltodict.unparse(config, pretty=True))

    def _create_special_dm_flatcfg(self, config_dir: Path):
        LOGGER.info('Creating special diagnostic manager daemon configs')
        dm_flatcfg_gen_dir=config_dir/'flatcfg'
        dm_dext_file_name = 'DEXT_dia-diagnostic-manager.arxml'
        sw_cluster_file_name = 'swcluster.arxml'

        # Create special configurations
        self._create_special_MaxNumOfBusyResp_dm_flatcfg(dm_flatcfg_gen_dir, dm_dext_file_name)
        self._create_special_ResponseOnEvent_dm_flatcfg(dm_flatcfg_gen_dir, dm_dext_file_name)
        self._create_special_SecurityAccessDelayTimeOnBoot_dm_flatcfg(dm_flatcfg_gen_dir, dm_dext_file_name)
        self._create_special_ServiceValidationEnabled_dm_flatcfg(dm_flatcfg_gen_dir, sw_cluster_file_name)
        self._create_special_ResponseOnSecondDeclinedRequest_dm_flatcfg(dm_flatcfg_gen_dir, dm_dext_file_name)
        self._create_special_OccurrenceCounterProcessing_dm_flatcfg(dm_flatcfg_gen_dir, dm_dext_file_name)
        self._create_special_ConfigurationUpdate_dm_flatcfg(dm_flatcfg_gen_dir, dm_dext_file_name)
        self._create_special_VinFromDidDisabled_dm_flatcfg(dm_flatcfg_gen_dir, dm_dext_file_name)
        self._create_special_ParallelConversations_dm_flatcfg(dm_flatcfg_gen_dir, dm_dext_file_name)
        self._create_special_ControlDTCSecaLev1_dm_flatcfg(dm_flatcfg_gen_dir, dm_dext_file_name)
        self._create_special_OemSpecificResponseBytes_dm_flatcfg(dm_flatcfg_gen_dir, sw_cluster_file_name)
        self._create_special_EmptyGid_dm_flatcfg(dm_flatcfg_gen_dir, sw_cluster_file_name)
        self._create_special_EmptyEid_dm_flatcfg(dm_flatcfg_gen_dir, sw_cluster_file_name)
        self._create_special_VinFromDidDisabledAndStaticVinDisabled_dm_flatcfg(dm_flatcfg_gen_dir,  dm_dext_file_name, sw_cluster_file_name)
        self._create_special_TcpMaxMessageSize_dm_flatcfg(dm_flatcfg_gen_dir, sw_cluster_file_name)

        for custom_config in dm_flatcfg_gen_dir.glob(f'**/{self._ara_version}'):
            dsl_parameters = f'-dsl {str(custom_config)}/ARADIAGD.ecucfgdsl -dsl {str(custom_config)}/LIBARADIAG.ecucfgdsl '
            LOGGER.info("*** Generate configuration for %s with %s.ecucfgdsl", {str(custom_config.parent.relative_to(dm_flatcfg_gen_dir))}, dsl_parameters)
            if(str(custom_config.parent.relative_to(dm_flatcfg_gen_dir)) == 'ParallelConversations'):
                dependency_dsls = self._conanbuildinfo[f'USER_com-communication-manager'].get('dsls')
                if dependency_dsls is None:
                    raise RuntimeError(f'"com-communication-manager" did not provide \'dsls\' in its user_info section of the conan package!')
                else:
                    for dsl in ast.literal_eval(dependency_dsls):
                        dsl_parameters += f'-dsl {dsl} '

                    result = os.system('$VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b {arxml_path} -fp **.arxml --sortElementsDuringSave modelupdate -j {communication_deployment_generator} -o {out_folder}'.format(
                        arxml_path = custom_config,
                        communication_deployment_generator = Path("src/generator/dia/CommunicationDeployment.java").resolve(),
                        out_folder = custom_config,
                    ))
                    if 0!= result:
                        raise RuntimeError(f'Failed to generate config. Executed command => {command}')

            command = f'$VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b {str(custom_config)} -fp "**.arxml" -ic "TPS_MANI_CONSTR_10062" flatbuffers -flatc flatc {dsl_parameters} -o {str(custom_config.parent)}'
            result = os.system(command)
            if 0!= result:
                raise RuntimeError(f'Failed to generate config. Executed command => {command}')



    def _copy_dm_flatcfg(self, dm_flatcfg_gen_dir: Path, dm_flatcfg_dest_dir: Path):
        # Copy rb-dm daemon configs
        dm_flatcfg_bin_file_name = 'aradiagd__prp_class1_SWCL_flatcfg.bin'
        prp_class1_swcl_dir = dm_flatcfg_gen_dir/'prp_class1_swcl'
        FsLocal.copy(prp_class1_swcl_dir/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir)
        FsLocal.copy(prp_class1_swcl_dir/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'Actual')
        FsLocal.copy(dm_flatcfg_gen_dir/'MaxNumOfBusyRespInfinite'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'MaxNumOfBusyRespInfinite')
        FsLocal.copy(dm_flatcfg_gen_dir/'MaxNumOfBusyRespFinite'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'MaxNumOfBusyRespFinite')
        FsLocal.copy(dm_flatcfg_gen_dir/'ResponseOnSecondDeclineRequest'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'ResponseOnSecondDeclineRequest')
        FsLocal.copy(dm_flatcfg_gen_dir/'SecurityAccessDelayTimeOnBoot'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'SecurityAccessDelayTimeOnBoot')
        FsLocal.copy(dm_flatcfg_gen_dir/'ServiceValidationEnabled'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'ServiceValidationEnabled')
        FsLocal.copy(dm_flatcfg_gen_dir/'ConfigurationUpdate'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'ConfigurationUpdate')
        FsLocal.copy(dm_flatcfg_gen_dir/'RoePowerWindowTimeConfigured'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'RoePowerWindowTimeConfigured')
        FsLocal.copy(dm_flatcfg_gen_dir/'ControlDTCSecaLev1'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'ControlDTCSecaLev1')
        FsLocal.copy(dm_flatcfg_gen_dir/'ParallelConversations'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'ParallelConversations')
        FsLocal.copy(dm_flatcfg_gen_dir/'OccurrenceCounterProcessing'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'OccurrenceCounterProcessing')
        udsservicesTestApp_bin_file_name = 'libaradiag_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin'
        comclientUdsservicesTestApp_bin_file_name = 'comclient_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin'
        FsLocal.copy(prp_class1_swcl_dir/udsservicesTestApp_bin_file_name, dm_flatcfg_dest_dir/'Actual')
        FsLocal.copy(prp_class1_swcl_dir/comclientUdsservicesTestApp_bin_file_name, dm_flatcfg_dest_dir/'Actual')
        FsLocal.copy(dm_flatcfg_gen_dir/'ParallelConversations'/'prp_class1_swcl'/udsservicesTestApp_bin_file_name, dm_flatcfg_dest_dir/'ParallelConversations')
        FsLocal.copy(dm_flatcfg_gen_dir/'ParallelConversations'/'prp_class1_swcl'/comclientUdsservicesTestApp_bin_file_name, dm_flatcfg_dest_dir/'ParallelConversations')
        udsservicesTestApp_ucm_bin_file_name = 'libaradiag_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin'
        comclientUdsservicesTestApp_ucm_bin_file_name = 'comclient_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin'
        FsLocal.copy(prp_class1_swcl_dir/udsservicesTestApp_ucm_bin_file_name, dm_flatcfg_dest_dir/'Actual')
        FsLocal.copy(prp_class1_swcl_dir/comclientUdsservicesTestApp_ucm_bin_file_name, dm_flatcfg_dest_dir/'Actual')
        FsLocal.copy(dm_flatcfg_gen_dir/'ParallelConversations'/'prp_class1_swcl'/udsservicesTestApp_ucm_bin_file_name, dm_flatcfg_dest_dir/'ParallelConversations')
        FsLocal.copy(dm_flatcfg_gen_dir/'ParallelConversations'/'prp_class1_swcl'/comclientUdsservicesTestApp_ucm_bin_file_name, dm_flatcfg_dest_dir/'ParallelConversations')
        FsLocal.copy(dm_flatcfg_gen_dir/'VinFromDidDisabled'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'VinFromDidDisabled')
        FsLocal.copy(dm_flatcfg_gen_dir/'OemSpecificResponseBytes'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'OemSpecificResponseBytes')
        FsLocal.copy(dm_flatcfg_gen_dir/'EmptyGid'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'EmptyGid')
        FsLocal.copy(dm_flatcfg_gen_dir/'EmptyEid'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'EmptyEid')
        FsLocal.copy(dm_flatcfg_gen_dir/'VinFromDidDisabledAndStaticVinDisabled'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'VinFromDidDisabledAndStaticVinDisabled')
        FsLocal.copy(dm_flatcfg_gen_dir/'TcpMaxMessageSize'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'TcpMaxMessageSize')

        # Copy rb-dm persistency config
        str_flatcfg_bin_file_name = 'str_rb_dm__prp_class1_SWCL_flatcfg.bin'
        FsLocal.copy(prp_class1_swcl_dir/str_flatcfg_bin_file_name, dm_flatcfg_dest_dir)

        # Copy rb-dm log config
        FsLocal.copy(prp_class1_swcl_dir/'log_rb_dm__prp_class1_SWCL_flatcfg.bin', dm_flatcfg_dest_dir)

        # Copy rb-dm com flatcfg config
        FsLocal.copy(prp_class1_swcl_dir/'comclient_rb_dm__prp_class1_SWCL_flatcfg.bin', dm_flatcfg_dest_dir)
        FsLocal.copy(prp_class1_swcl_dir/'comclient_rb_dm__prp_class1_SWCL_flatcfg.bin', dm_flatcfg_dest_dir/'Actual')
        FsLocal.copy(dm_flatcfg_gen_dir/'ParallelConversations'/'prp_class1_swcl'/'comclient_rb_dm__prp_class1_SWCL_flatcfg.bin', dm_flatcfg_dest_dir/'ParallelConversations')

    def _create_flatcfg(self, config_dir: Path):
        LOGGER.info('Creating config files of other FCs for diagnostic manager')
        flatcfg_gen_dir=config_dir/'flatcfg'

        # Dict of dependency packages and corresponding DSL FC names (needed for fallback)
        dependency_dsl_fc_mapping = {
            'log-ecucfg-adaptor',
            'per-lib',
            'com-communication-manager'
        }

        result = os.system('$VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b {arxml_path} -fp **.arxml --sortElementsDuringSave modelupdate -j {communication_deployment_generator} -o {out_folder}'.format(
            arxml_path = config_dir/'arxml',
            communication_deployment_generator = Path("src/generator/dia/CommunicationDeployment.java").resolve(),
            out_folder = config_dir/'arxml',
        ))
        if 0!= result:
            LOGGER.info(f'VRTEB_FS_PROCESSOR_CLI_HOME returned value: {result}')
            raise RuntimeError('Failed to generate Communication deployment. Please check tool output.')

        dsls = [ f'etc/{self._ara_version}/ARADIAGD.ecucfgdsl', f'etc/{self._ara_version}/LIBARADIAG.ecucfgdsl' ]
        for dependency_package_name in dependency_dsl_fc_mapping:
            dependency_dsls = self._conanbuildinfo[f'USER_{dependency_package_name}'].get('dsls')
            if dependency_dsls is None:
                raise RuntimeError(f'"{dependency_package_name}" did not provide \'dsls\' in its user_info section of the conan package!')
            else:
                dsls.extend(ast.literal_eval(dependency_dsls))

        # Handling for function clusters which already provide their dsl via conan
        dsl_parameters = ''
        for dsl in dsls:
            dsl_parameters += f'-dsl {dsl} '

        if dsl_parameters:
            result = os.system('$VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b {arxml_path} -fp "**.arxml" -ic "TPS_MANI_CONSTR_10062" flatbuffers -flatc flatc {dsl_parameters} -o {out_folder}'.format(
                arxml_path = str(config_dir/'arxml'),
                out_folder = str(flatcfg_gen_dir),
                dsl_parameters = dsl_parameters,
            ))
            if 0!= result:
                LOGGER.info('VRTEB_FS_PROCESSOR_CLI_HOME returned value: {result}')
                raise RuntimeError('Failed to generate flatbuffers config. Please check tool output.')

        self._create_special_dm_flatcfg(config_dir)

    def _assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):

        target_info = self.variant_data.target_info

        # copy script for startup and reset sequences for diagnostic daemon and test apps
        FsLocal.copy(self.paths.binary_test_scripts_path/'startup_test.sh', test_image_fs_extra_directory/'etc')
        FsLocal.copy(self.paths.binary_test_scripts_path/'runtime_manager.sh', test_image_fs_extra_directory/'etc')
        FsLocal.copy(self.paths.binary_test_scripts_path/'runtime_utilities.sh', test_image_fs_extra_directory/'etc')
        LOGGER.info('ara_version is: %s', self._ara_version)

        # copy rb-dm with libs, configurations and test apps to test_image_fs_extra_directory
        source_etc = self.paths.cwd/'etc'
        source_tests = self.paths.cwd/'tests'
        source_bin = self.paths.cwd/'_bin'
        source_bin_DM = source_bin/'dia-diagnostic-manager'
        source_build = self.paths.cwd/'_build'
        source_build_bin = source_build/'bin'
        dest_DM = test_image_fs_extra_directory/'dia-diagnostic-manager'

        # rb-dm
        FsLocal.copy(source_bin_DM/'bin'/'rb-dm', dest_DM/'bin')
        FsLocal.create_directory(dest_DM/'per'/'var')

        # rb-dm libs
        FsLocal.copy(
            source_bin_DM/'lib',
            dest_DM/'lib',
            ['libdia_coreplugin_dem_base.so',
            'libdia_coreplugin_dem_srvhdl.so',
            'libdia_coreplugin_doip.so',
            'libdia_coreplugin_ecureset.so',
            'libdia_coreplugin_engine.so',
            'libdia_coreplugin_props.so',
            'libdia_coreplugin_roe.so',
            'libdia_coreplugin_routines.so',
            'libdia_coreplugin_security.so',
            'libdia_coreplugin_udd.so',
            'libdia_plugin_persistence.so',
            'libdia_ukernel.so',
            'librb-dm-dcm-vrte.so',
            'librb-dm-dem-vrte.so',
            'librb-dm-flatcfg.so',
            'librb-dm-rbdiag-diagnosticservices-vrte.so',
            'librb-dm-rbdiag-eventmanagement-vrte.so',
            'librb-dm-rbdiag-udsservices-vrte.so',
            'librb-dm-service-interfaces-vrte.so',
            'librb-dm-extended-udsservices-vrte.so']
        )

        # Copy the flatbuffers config of rb-dm
        self._copy_dm_flatcfg(dm_flatcfg_gen_dir=self._test_image_config_dir/'flatcfg', dm_flatcfg_dest_dir=dest_DM/'etc'/'ecu-cfg')

        # rb diag lib for test applications
        FsLocal.copy(
            source_bin/'lib'/'librb-diag.so',
            test_image_fs_extra_directory/'lib'
        )

        # test applications with configurations
        prp_class1_swcl_flatcfg_dir = Path(self._test_image_config_dir, 'flatcfg/prp_class1_swcl')

        #
        # RbdiagUdsservicesTestApp
        #
        dest_RbdiagUdsservicesTestApp = test_image_fs_extra_directory/'apps'/'RbdiagUdsservicesTestApp'
        FsLocal.copy(source_build_bin/'RbdiagUdsservicesTestApp', dest_RbdiagUdsservicesTestApp/'bin')
        dest_RbdiagUdsservicesTestApp_etc = dest_RbdiagUdsservicesTestApp/'etc'

        # Configuration for process RbdiagUdsservicesTestApp_Process
        dest_RbdiagUdsservicesTestApp_Process_config = dest_RbdiagUdsservicesTestApp_etc/'RbdiagUdsservicesTestApp_Process'
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'libaradiag_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagUdsservicesTestApp_Process_config)
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'log_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagUdsservicesTestApp_Process_config)
        source_RbdiagUdsservicesTestApp_data = source_tests/'VRTE_BT'/'pytest'/'lib'/'TestAppData.json'
        FsLocal.copy(source_RbdiagUdsservicesTestApp_data, dest_RbdiagUdsservicesTestApp_Process_config)
        # generate flatbuffer bin file from json
        test_app_data_fbs = 'TestAppData.fbs'
        source_RbdiagUdsservicesTestApp_data_fbs = source_tests/'apps'/'rbdiag_udsservices_test_app'/'src'/test_app_data_fbs
        command = f'flatc -o {str(dest_RbdiagUdsservicesTestApp_Process_config)} --binary {str(source_RbdiagUdsservicesTestApp_data_fbs)} {str(source_RbdiagUdsservicesTestApp_data)}'
        if os.system(command) != 0:
            raise RuntimeError(f'"{command}" failed!')
        # copy comclient flatbuffer bin file
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'comclient_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagUdsservicesTestApp_Process_config)

        # Configuration for process ucm_aap_pkgmanager
        dest_ucm_aap_pkgmanager_config = dest_RbdiagUdsservicesTestApp_etc/'ucm_aap_pkgmanager'
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'libaradiag_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin', dest_ucm_aap_pkgmanager_config)
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'log_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin', dest_ucm_aap_pkgmanager_config)
        FsLocal.copy(source_RbdiagUdsservicesTestApp_data, dest_ucm_aap_pkgmanager_config)
        # generate flatbuffer bin file from json
        command = f'flatc -o {str(dest_ucm_aap_pkgmanager_config)} --binary {str(source_RbdiagUdsservicesTestApp_data_fbs)} {str(source_RbdiagUdsservicesTestApp_data)}'
        if os.system(command) != 0:
            raise RuntimeError(f'"{command}" failed!')
        # copy comclient flatbuffer bin file
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'comclient_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin', dest_ucm_aap_pkgmanager_config)

        #
        # RbdiagEventmanagementTestApp
        #
        dest_RbdiagEventmanagementTestApp = test_image_fs_extra_directory/'apps'/'RbdiagEventmanagementTestApp'
        FsLocal.copy(source_build_bin/'RbdiagEventmanagementTestApp', dest_RbdiagEventmanagementTestApp/'bin')
        dest_RbdiagEventmanagementTestApp_etc = dest_RbdiagEventmanagementTestApp/'etc'

        # Configuration for process RbdiagEventmanagementTestApp_Process
        dest_RbdiagEventmanagementTestApp_Process_config = dest_RbdiagEventmanagementTestApp_etc/'RbdiagEventmanagementTestApp_Process'
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'libaradiag_rbdiageventmanagementtestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagEventmanagementTestApp_Process_config)
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'log_rbdiageventmanagementtestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagEventmanagementTestApp_Process_config)
        # generate flatbuffer bin file from json
        source_RbdiagEventmanagementTestApp_data_fbs = source_tests/'apps'/'rbdiag_eventmanagement_test_app'/'src'/'EventTestAppData.fbs'
        source_RbdiagEventmanagementTestApp_Process_data = source_tests/'apps'/'rbdiag_eventmanagement_test_app'/'config'/'EventmanagementTestAppConfig.json'
        FsLocal.copy(source_RbdiagEventmanagementTestApp_Process_data, dest_RbdiagEventmanagementTestApp_Process_config)
        command = f'flatc -o {str(dest_RbdiagEventmanagementTestApp_Process_config)} --binary {str(source_RbdiagEventmanagementTestApp_data_fbs)} {str(source_RbdiagEventmanagementTestApp_Process_data)}'
        if os.system(command) != 0:
            raise RuntimeError(f'"{command}" failed!')
        # copy comclient flatbuffer bin file
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'comclient_rbdiageventmanagementtestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagEventmanagementTestApp_Process_config)

        # Configuration for process RbdiagEventmanagementTestApp_EventInfo_Process
        dest_RbdiagEventmanagementTestApp_EventInfo_Process_config = dest_RbdiagEventmanagementTestApp_etc/'RbdiagEventmanagementTestApp_EventInfo_Process'
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'libaradiag_rbdiageventmanagementtestapp_eventinfo_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagEventmanagementTestApp_EventInfo_Process_config)
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'log_rbdiageventmanagementtestapp_eventinfo_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagEventmanagementTestApp_EventInfo_Process_config)
        # generate flatbuffer bin file from json
        source_RbdiagEventmanagementTestApp_EventInfo_Process_data = source_tests/'apps'/'rbdiag_eventmanagement_test_app'/'config'/'EventmanagementTestAppConfig_EventInfo.json'
        FsLocal.copy(source_RbdiagEventmanagementTestApp_EventInfo_Process_data, dest_RbdiagEventmanagementTestApp_EventInfo_Process_config)
        command = f'flatc -o {str(dest_RbdiagEventmanagementTestApp_EventInfo_Process_config)} --binary {str(source_RbdiagEventmanagementTestApp_data_fbs)} {str(source_RbdiagEventmanagementTestApp_EventInfo_Process_data)}'
        if os.system(command) != 0:
            raise RuntimeError(f'"{command}" failed!')
        # copy comclient flatbuffer bin file
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'comclient_rbdiageventmanagementtestapp_eventinfo_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagEventmanagementTestApp_EventInfo_Process_config)

        # Configuration for process RbdiagEventmanagementTestApp_Conditions_Process
        dest_RbdiagEventmanagementTestApp_Conditions_Process_config = dest_RbdiagEventmanagementTestApp_etc/'RbdiagEventmanagementTestApp_Conditions_Process'
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'libaradiag_rbdiageventmanagementtestapp_conditions_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagEventmanagementTestApp_Conditions_Process_config)
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'log_rbdiageventmanagementtestapp_conditions_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagEventmanagementTestApp_Conditions_Process_config)
        # generate flatbuffer bin file from json
        source_RbdiagEventmanagementTestApp_Conditions_Process_data = source_tests/'apps'/'rbdiag_eventmanagement_test_app'/'config'/'EventmanagementTestAppConfig_Conditions.json'
        FsLocal.copy(source_RbdiagEventmanagementTestApp_Conditions_Process_data, dest_RbdiagEventmanagementTestApp_Conditions_Process_config)
        command = f'flatc -o {str(dest_RbdiagEventmanagementTestApp_Conditions_Process_config)} --binary {str(source_RbdiagEventmanagementTestApp_data_fbs)} {str(source_RbdiagEventmanagementTestApp_Conditions_Process_data)}'
        if os.system(command) != 0:
            raise RuntimeError(f'"{command}" failed!')
        # copy comclient flatbuffer bin file
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'comclient_rbdiageventmanagementtestapp_conditions_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagEventmanagementTestApp_Conditions_Process_config)

        #
        # RbdiagServiceValidationTestApp
        #
        dest_RbdiagServiceValidationTestApp = test_image_fs_extra_directory/'apps'/'RbdiagServiceValidationTestApp'
        FsLocal.copy(source_build_bin/'RbdiagServiceValidationTestApp', dest_RbdiagServiceValidationTestApp/'bin')
        dest_RbdiagServiceValidationTestApp_etc = dest_RbdiagServiceValidationTestApp/'etc'

        # Configuration for process RbdiagServiceValidationTestApp_Process
        dest_RbdiagServiceValidationTestApp_Process_config = dest_RbdiagServiceValidationTestApp_etc/'RbdiagServiceValidationTestApp_Process'
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'libaradiag_rbdiagservicevalidationtestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagServiceValidationTestApp_Process_config)
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'log_rbdiagservicevalidationtestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagServiceValidationTestApp_Process_config)
        # copy comclient flatbuffer bin file
        FsLocal.copy(prp_class1_swcl_flatcfg_dir/'comclient_rbdiagservicevalidationtestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagServiceValidationTestApp_Process_config)

        #
        # RbdiagSafeExecutionTestApp
        #
        if self.variant_data.target_info.operating_system.name == 'Neutrino':
            dest_RbdiagSafeExecutionTestApp = test_image_fs_extra_directory/'apps'/'RbdiagSafeExecutionTestApp'
            FsLocal.copy(source_build_bin/'RbdiagSafeExecutionTestApp', dest_RbdiagSafeExecutionTestApp/'bin')
            dest_RbdiagSafeExecutionTestApp_etc = dest_RbdiagSafeExecutionTestApp/'etc'

            # Configuration for process RbdiagSafeExecutionTestApp_Process
            dest_RbdiagSafeExecutionTestApp_Process_config = dest_RbdiagSafeExecutionTestApp_etc/'RbdiagSafeExecutionTestApp_Process'
            FsLocal.copy(prp_class1_swcl_flatcfg_dir/'libaradiag_rbdiagsafeexecutiontestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagSafeExecutionTestApp_Process_config)
            FsLocal.copy(prp_class1_swcl_flatcfg_dir/'log_rbdiagsafeexecutiontestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagSafeExecutionTestApp_Process_config)

            # copy librcheck
            qnx_target_path = Path (os.environ['QNX_TARGET'])
            LOGGER.info(qnx_target_path)
            LOGGER.info(test_image_fs_extra_directory/'bin')
            arch_dir='x86_64'
            if 'rcarh3' in self.variant_data.variant:
                arch_dir='aarch64le'
            FsLocal.copy(qnx_target_path/arch_dir/'usr'/'lib'/'librcheck.so', test_image_fs_extra_directory/'lib')
            FsLocal.copy(qnx_target_path/arch_dir/'usr'/'lib'/'librcheck.so.1', test_image_fs_extra_directory/'lib')

            # copy libtraceparser
            FsLocal.copy(qnx_target_path/arch_dir/'usr'/'lib'/'libtraceparser.so', test_image_fs_extra_directory/'lib')
            FsLocal.copy(qnx_target_path/arch_dir/'usr'/'lib'/'libtraceparser.so.1', test_image_fs_extra_directory/'lib')

            # copy tracelogger and traceprinter
            FsLocal.copy(qnx_target_path/arch_dir/'usr'/'sbin'/'tracelogger', test_image_fs_extra_directory/'bin')
            FsLocal.copy(qnx_target_path/arch_dir/'usr'/'bin'/'traceprinter', test_image_fs_extra_directory/'bin')

            # copy comclient flatbuffer bin file
            FsLocal.copy(prp_class1_swcl_flatcfg_dir/'comclient_rbdiagsafeexecutiontestapp_process__prp_class1_SWCL_flatcfg.bin', dest_RbdiagSafeExecutionTestApp_Process_config)

        # Create folder to store log files
        FsLocal.create_directory(dest_DM / 'logs')

    def _parallel_bt_setup(self):
        #
        # batches to be executed parallel (up to six batches are currently possible)
        #
        batches = [
            # batch 0
            [
                'Authentication',
                'CommunicationControl',
                'Condition',
                # 'ConfigurationUpdate', # BTs are temporarily removed
                'ControlDtcSetting',
                'Conversation',
                'CustomService',
                'DiagnosticSessionControl',
                'DownloadSequence',
                'DtcInformation',
                'GarageTest',
                'Monitor',
                'OperationCycle',
                'ReadDataByDataElement',
                'RequestDownload',
                'RequestFileTransfer',
                'SnapshotData',
                'TesterPresent',
                'TransferData',
                'TransferExit',
                'TesterPresentFunctional',
            ],
            # batch 1
            [
                'Event',
                'EventMemory',
                'MaxNumberOfBusyResponses_InfiniteCase',
                'NonDefaultSessionHandling',
                'ResponseHandling',
                'ResponseOnEvent',
                'SecurityAccess',
            ],
            # batch 2
            [
                'ClearDtc',
                'MaxNumberOfBusyResponses_FiniteCase',
                'WriteDataByIdentifier',
            ],
            # batch 3
            [
                'EcuReset',
                'ServiceValidation',
                'InitMonitor',
                'MultiClient',
                'ReadDataByIdentifier',
                'RoutineControl',
                'DoipPriorityCheck',
            ],
        ]
        if self.variant_data.target_info.operating_system.name == 'Neutrino':
            batches[0].append("SafeExecution")

        bt_path: Path = self.paths.binary_test_executable_path
        # create folder structure for parallel execution of all BTs
        # create dir "bts0" for first BT batch
        os.system(f'mkdir -p {bt_path}/bts0/pytest/BT')
        # create symlinks to files needed by bt_run.py
        if self.variant_data.target_info.operating_system.name == 'Linux':
            os.system(f'(cd {bt_path}/bts0 && ln -s ../bzImage)')
            os.system(f'(cd {bt_path}/bts0 && ln -s ../yocto-poky-rfs.qcow2)')
        else:
            os.system(f'(cd {bt_path}/bts0 && ln -s ../qnx-x86_64-qemu.elf)')
        os.system(f'(cd {bt_path}/bts0 && ln -s ../execution_error.xml)')
        os.system(f'(cd {bt_path}/bts0 && ln -s ../flatc)')
        os.system(f'(cd {bt_path}/bts0 && ln -s ../qemu-disk.qcow2)')
        os.system(f'(cd {bt_path}/bts0 && ln -s ../TestAppData.fbs)')
        os.system(f'(cd {bt_path}/bts0 && ln -s ../client_key.pem)')
        os.system(f'(cd {bt_path}/bts0 && ln -s ../client_cert.pem)')
        os.system(f'(cd {bt_path}/bts0 && ln -s ../server_cert.pem)')
        os.system(f'(cd {bt_path}/bts0 && ln -s ../variant-store.tar.gz)')
        # move over bt_run.py
        os.system(f'(cd {bt_path} && mv bt_run.py bts0)')
        # move over configuration and common test scripts for 'bts0'
        os.system(f'(cd {bt_path} && mv qemu-config.json bts0)')
        os.system(f'(cd {bt_path}/pytest && mv pytest.ini ../bts0/pytest)')
        os.system(f'(cd {bt_path}/pytest && mv netconfig.py ../bts0/pytest)')
        os.system(f'(cd {bt_path}/pytest && mv lib ../bts0/pytest)')

        # create dirs for further BT batches from "bts0"
        for i in range(1, len(batches)):
            # create dir for next BT batch as deep copy of bts0
            os.system(f'(cd {bt_path} && cp -a bts0 bts{i})')
            # copy configuration for next BT batch
            os.system(f'cp -f tests/VRTE_BT/scripts/qemu-config_{i}.json _bt/bts{i}/qemu-config.json')
            os.system(f'cp -f tests/VRTE_BT/scripts/netconfig_{i}.py _bt/bts{i}/pytest/netconfig.py')

        # distribute all BTs to batches
        for i in range(len(batches)):
            for dir in batches[i]:
                os.system(f'(cd {bt_path}/pytest/BT && mv {dir} ../../bts{i}/pytest/BT)')

        # check if all BTs have been distributed to batches
        subdirs = [subdir for subdir in (bt_path/'pytest'/'BT').iterdir() if subdir.is_dir()]
        if subdirs:
            raise RuntimeError(f"ERROR: The following BTs have not been distributed to batches: {', '.join(str(subdir) for subdir in subdirs)}\n" +
                                "              If you added a new BT dir, then please assign it to a batch.")

        # copy parallel BT run script
        FsLocal.copy(self.paths.binary_test_scripts_path/'bt_run_parallel.py', bt_path)
        os.system(f'(cd {bt_path} && mv bt_run_parallel.py bt_run.py)')

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('a', 'ara_version', help='autosar version', default='ar-21-11')
        self.arguments.add_argument('S', 'sequential', action='store_true', help='Execute tests sequentially.')

    def execute(self):
        """ Setup method. """
        LOGGER.info('Setting up DIA binary tests.')

        # set emulated_target
        if 'qemu' in self.variant_data.variant:
            self._emulated_target = True

        self._ara_version = self.arguments.get_argument('ara_version')
        LOGGER.info('autosar version is: %s', self._ara_version)

        # Check if the conan environment is sourced
        try:
            vrteb_fs_processor_cli_home = os.environ['VRTEB_FS_PROCESSOR_CLI_HOME']
            LOGGER.info('vrteb_fs_processor_cli_home => %s', vrteb_fs_processor_cli_home)
        except KeyError as ex:
            raise RuntimeError('Conan environment not sourced. Please execute ". activate.sh" on shell and try again.') from ex

        # Parse conan information
        self._conanbuildinfo = configparser.ConfigParser(allow_no_value=True)
        if not self._conanbuildinfo.read('conanbuildinfo.txt'):
            raise RuntimeError('Could not load conanbuildinfo.txt!')

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = self.paths.cwd/'_bt_fs_extra'
        FsLocal.create_directory(test_image_fs_extra_directory)

        # Folder to store the generated configuration artifacts
        self._test_image_config_dir = self.paths.cwd/'_bt_configs'

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd/'_bt_image',
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=self.paths.cwd/'_bt_tools'
        )

        if self.arguments.get_argument('command') in ['all', 'install']:
            FsLocal.create_directory(self._test_image_config_dir)
            # Copy the arxml files from arxml and etc folder to test_image_config_dir.
            FsLocal.copy(self.paths.cwd/'arxml'/self._ara_version, self._test_image_config_dir/'arxml')
            FsLocal.copy(self.paths.cwd/'etc'/self._ara_version, self._test_image_config_dir/'arxml')

            # Create OS/target configuration variants
            if ((self.variant_data.target_info.operating_system.name == 'Linux') or ('rcarh3' in self.variant_data.variant )):
                self._create_OS_target_config_variants( self._test_image_config_dir/'arxml'/self._ara_version, 'swcluster.arxml')

            # Create all DIA flatbuffers config.
            self._create_flatcfg(config_dir=self._test_image_config_dir)

            # install tooling
            LOGGER.info('install tooling')
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info('build target test image')
            self._assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in self.paths.binary_test_executable_path folder.
            # The self.paths.binary_test_executable_path folder can be mounted in the bt docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')

            # copy BT test execution entry point script
            FsLocal.copy(self.paths.binary_test_scripts_path/'bt_run.py',
                         self.paths.binary_test_executable_path)
            FsLocal.copy(self.paths.binary_test_scripts_path/'default_netconfig.py',
                         self.paths.binary_test_executable_path/'pytest')
            Path(self.paths.binary_test_executable_path/'pytest'/'default_netconfig.py') \
                .rename(self.paths.binary_test_executable_path/'pytest'/'netconfig.py')

            # copy target image files and qemu_config.json for QEMU
            if self._emulated_target:
                # extract the images produced by JSPL to self.paths.binary_test_executable_path
                target_image_builder.copy_target_image_files(self.paths.binary_test_executable_path)

                qemu_config_json_source = self.paths.binary_test_scripts_path/'qemu-config.json'
                FsLocal.copy(qemu_config_json_source, self.paths.binary_test_executable_path)

            # pytest test files
            FsLocal.copy(self.paths.cwd/'tests'/'VRTE_BT'/'pytest', self.paths.binary_test_executable_path)
            source_path = self.paths.cwd/'_bt'/'pytest'/'BT'/'SafeExecution'
            if(self.variant_data.target_info.operating_system.name != 'Neutrino'):
                if source_path.is_dir():
                    LOGGER.info('Removing Directory %s ', source_path)
                    shutil.rmtree(source_path)
                else:
                    # Source is an alien?
                    LOGGER.error('Source path is not a directory: %s', source_path)
                    raise ValueError('Invalid source path.')

            FsLocal.copy(self.paths.binary_test_scripts_path/'execution_error.xml', self.paths.binary_test_executable_path)

            # copy json files for dtc-related tests
            FsLocal.copy (self.paths.cwd/'_bt_configs/flatcfg/prp_class1_swcl/aradiagd__prp_class1_SWCL_flatcfg.json', self.paths.binary_test_executable_path/'pytest/lib/')
            FsLocal.copy (self.paths.cwd/'tests/apps/rbdiag_eventmanagement_test_app/config/EventmanagementTestAppConfig.json', self.paths.binary_test_executable_path/'pytest/lib/')

            # copy flatc and test app data schema file
            command = f'cp $(which flatc) {str(self.paths.binary_test_executable_path)}'
            if os.system(command) != 0:
                raise RuntimeError(f'"{command}" failed!')

            test_app_data_fbs = 'TestAppData.fbs'
            source_RbdiagUdsservicesTestApp_data_fbs = self.paths.cwd/'tests'/'apps'/'rbdiag_udsservices_test_app'/'src'/test_app_data_fbs
            FsLocal.copy(source_RbdiagUdsservicesTestApp_data_fbs, self.paths.binary_test_executable_path)

            client_key_pem = 'client_key.pem'
            source_client_key_pem = self.paths.cwd/'tests'/'VRTE_BT'/'certificates'/client_key_pem
            FsLocal.copy(source_client_key_pem, self.paths.binary_test_executable_path)

            client_cert_pem = 'client_cert.pem'
            source_client_cert_pem = self.paths.cwd/'tests'/'VRTE_BT'/'certificates'/client_cert_pem
            FsLocal.copy(source_client_cert_pem, self.paths.binary_test_executable_path)

            server_cert_pem = 'server_cert.pem'
            source_server_cert_pem = self.paths.cwd/'tests'/'VRTE_BT'/'certificates'/server_cert_pem
            FsLocal.copy(source_server_cert_pem, self.paths.binary_test_executable_path)

            # parallel BTs
            if not self.arguments.get_argument('sequential'):
                self._parallel_bt_setup()


if __name__ == '__main__':
    DiaSetupBinaryTests().ara_dev_execute()
