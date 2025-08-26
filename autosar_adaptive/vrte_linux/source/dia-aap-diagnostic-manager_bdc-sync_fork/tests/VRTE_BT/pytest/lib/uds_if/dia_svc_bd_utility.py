########################################################################################################################
# \file
#
# \brief  Class for accessing internal Service 0xBD - Utility
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_BD_Utility(uds_svc_base):
    """
    Class for accessing internal Service 0xBD - Utility
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0xBD_ContextUpdateTrigger(self):
       return self.transmitMessage('BD 01', f_LogString='Context Update Trigger').outcome.ok
    