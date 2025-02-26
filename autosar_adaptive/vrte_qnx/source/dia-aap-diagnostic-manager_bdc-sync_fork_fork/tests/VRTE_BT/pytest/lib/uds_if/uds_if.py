########################################################################################################################
# \file
#
# \brief  HighLevel Interface for accessing the DiagnosticManager (DM) via UDS protocol.
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_10_diagnostic_session_control import SVC_10_DiagnosticSessionControl
from lib.uds_if.dia_svc_11_ecu_reset import SVC_11_EcuReset
from lib.uds_if.dia_svc_14_clear_dtc import SVC_14_ClearDTC
from lib.uds_if.dia_svc_19_read_dtc import SVC_19_ReadDTC
from lib.uds_if.dia_svc_22_read_data_by_identifier import SVC_22_ReadDataByIdentifier
from lib.uds_if.dia_svc_2e_write_data_by_identifier import SVC_2E_WriteDataByIdentifier
from lib.uds_if.dia_svc_27_security_access import SVC_27_SecurityAccess
from lib.uds_if.dia_svc_28_communication_control import SVC_28_CommunicationControl
from lib.uds_if.dia_svc_29_authentication import SVC_29_Authentication
from lib.uds_if.dia_svc_31_routine_control import SVC_31_RoutineControl
from lib.uds_if.dia_svc_34_request_download import SVC_34_RequestDownload
from lib.uds_if.dia_svc_36_transfer_data import SVC_36_TransferData
from lib.uds_if.dia_svc_37_transfer_exit import SVC_37_TransferExit
from lib.uds_if.dia_svc_3e_tester_present import SVC_3E_TesterPresent
from lib.uds_if.dia_svc_85_control_dtc import SVC_85_ControlDTCSetting
from lib.uds_if.dia_svc_ba_set_trace_context import SVC_BA_SetTraceContext
from lib.uds_if.dia_svc_custom_service import SVC_CustomService
from lib.uds_if.dia_svc_38_request_file_transfer import SVC_38_RequestFileTransfer
from lib.uds_if.dia_svc_bb_utility import SVC_BB_Utility
from lib.uds_if.dia_svc_bd_utility import SVC_BD_Utility

class UdsIf:
    """
    HighLevel Interface for accessing the DiagnosticManager (DM) via UDS protocol.
    """
    # member variables
    SVC_10_DiagnosticSessionControl = None
    SVC_11_EcuReset = None
    SVC_14_ClearDTC = None
    SVC_19_ReadDTC = None
    SVC_22_ReadDataByIdentifier = None
    SVC_27_SecurityAccess = None
    SVC_28_CommunicationControl = None
    SVC_29_Authentication = None
    SVC_2E_WriteDataByIdentifier = None
    SVC_31_RoutineControl = None
    SVC_34_RequestDownload = None
    SVC_36_TransferData = None
    SVC_37_TransferExit = None
    SVC_38_RequestFileTransfer = None
    SVC_3E_TesterPresent = None
    SVC_85_ControlDTCSetting = None
    SVC_CustomService = None
    SVC_BA_SetTraceContext = None
    SVC_BB_Utility = None
    SVC_BD_Utility = None
    
    # constructor
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        self.SVC_10_DiagnosticSessionControl = SVC_10_DiagnosticSessionControl(f_doip_client)
        self.SVC_11_EcuReset = SVC_11_EcuReset(f_doip_client)
        self.SVC_14_ClearDTC = SVC_14_ClearDTC(f_doip_client)
        self.SVC_19_ReadDTC = SVC_19_ReadDTC(f_doip_client)
        self.SVC_22_ReadDataByIdentifier = SVC_22_ReadDataByIdentifier(f_doip_client)
        self.SVC_27_SecurityAccess = SVC_27_SecurityAccess(f_doip_client)
        self.SVC_28_CommunicationControl = SVC_28_CommunicationControl(f_doip_client)
        self.SVC_29_Authentication = SVC_29_Authentication(f_doip_client)
        self.SVC_2E_WriteDataByIdentifier = SVC_2E_WriteDataByIdentifier(f_doip_client)
        self.SVC_31_RoutineControl = SVC_31_RoutineControl(f_doip_client)
        self.SVC_34_RequestDownload = SVC_34_RequestDownload(f_doip_client)
        self.SVC_36_TransferData = SVC_36_TransferData(f_doip_client)
        self.SVC_37_TransferExit = SVC_37_TransferExit(f_doip_client)
        self.SVC_38_RequestFileTransfer = SVC_38_RequestFileTransfer(f_doip_client)
        self.SVC_3E_TesterPresent = SVC_3E_TesterPresent(f_doip_client)
        self.SVC_85_ControlDTCSetting = SVC_85_ControlDTCSetting(f_doip_client)
        self.SVC_CustomService = SVC_CustomService(f_doip_client)
        self.SVC_BA_SetTraceContext = SVC_BA_SetTraceContext(f_doip_client)
        self.SVC_BB_Utility = SVC_BB_Utility(f_doip_client)
        self.SVC_BD_Utility = SVC_BD_Utility(f_doip_client)
