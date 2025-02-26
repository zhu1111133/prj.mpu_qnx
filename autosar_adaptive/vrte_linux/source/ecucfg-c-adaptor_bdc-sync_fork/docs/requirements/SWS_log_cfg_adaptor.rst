################################
Specification of log-cfg-adaptor
################################

   ========================== ================================
   Document Title             Specification of log-cfg-adaptor
   Document Owner
   Document Responsibility
   Document Identification
   Document Classifications
   Document status
   Part of AUTOSAR Standard   NO
   Part of Standard Release
   ========================== ================================


.. sw_req:: log-cfg-adaptor shall provide access to the LOG backend configuration.
   :id: SWS_LOG_CFG_ADAPTOR_0001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_FLATCFG_ADAPTER_R21-11, SB_LOG-CFG-ADAPTOR

   log-cfg-adaptor shall provide access to the LOG backend configuration

   .. verify:: LOG backend configuration should be accessible
      :id: VC_SWS_LOG_CFG_ADAPTOR_0001

      LOG backend configuration should be accessible.


.. sw_req:: log-cfg-adaptor shall provide C-style wrapper interfaces around flatcfg interfaces needed by the LOG backend.
   :id: SWS_LOG_CFG_ADAPTOR_0002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_FLATCFG_ADAPTER_R21-11, SB_LOG-CFG-ADAPTOR

   log-cfg-adaptor shall provide C-style wrapper interfaces around flatcfg.

   .. verify:: should use C-style wrapper interfaces
      :id: VC_SWS_LOG_CFG_ADAPTOR_0002


.. sw_req:: log-cfg-adaptor shall return same default configuration values if the actual configuration cannot be read.
   :id: SWS_LOG_CFG_ADAPTOR_0003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_FLATCFG_ADAPTER_R21-11, SB_LOG-CFG-ADAPTOR

   log-cfg-adaptor shall return default configuration values if the actual configuration cannot be read.

   .. verify::  Verify with default configuration.
      :id: VC_SWS_LOG_CFG_ADAPTOR_0003

      default configuration values should be available.


.. sw_req:: Access restriction
   :id: SWS_LOG_CFG_ADAPTOR_0004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_FLATCFG_ADAPTER_R21-11, SB_LOG-CFG-ADAPTOR

   log-cfg-adaptor shall only provide access to the configuration data which is associated to the LOG function cluster.

   .. verify::  Verify that non-LOG configuration files are not accessible.
      :id: VC_SWS_LOG_CFG_ADAPTOR_0004

      Deploy configuration file which is not associated to the LOG function and verify that the configuration is not accessible.
